#!/bin/bash

if [ $# -ne 2 ]; then
  printf "%s\n" ">> missing command-line argument: (1) path to gridpack and (2) number of events"
  exit 1
fi

if [ ! -f ${1} ]; then
  printf "%s\n" ">> invalid path to gridpack: ${1}"
  exit 1
fi

#REQUEST=HPlusCharm-GEN
#wget --quiet -O request_fragment_check.py https://raw.githubusercontent.com/cms-sw/genproductions/master/bin/utils/request_fragment_check.py
#wget --quiet -O rest.py https://raw.githubusercontent.com/cms-PdmV/mcm_scripts/master/rest.py
#python request_fragment_check.py --bypass_status --prepid $REQUEST
#ERRORS=$?
#if [ $ERRORS -ne 0 ]; then
#    echo "GEN Request Checking Script returned exit code $ERRORS which means there are $ERRORS errors"
#    echo "Validation WILL NOT RUN"
#    echo "Please correct errors in the request and run validation again"
#    exit $ERRORS
#fi
#echo "Running VALIDATION. GEN Request Checking Script returned no errors"

export SCRAM_ARCH=slc7_amd64_gcc700
source /cvmfs/cms.cern.ch/cmsset_default.sh
if [ -r CMSSW_10_6_5/src ] ; then 
 echo release CMSSW_10_6_5 already exists
else
scram p CMSSW CMSSW_10_6_5
fi
cd CMSSW_10_6_5/src
eval `scram runtime -sh`

#curl -s --insecure https://cms-pdmv.cern.ch/mcm/public/restapi/requests/get_fragment/HPlusCharm-GEN --retry 2 --create-dirs -o Configuration/GenProduction/python/HPlusCharm-GEN-fragment.py 
#[ -s HPlusCharm-GEN-fragment.py ] || exit $?;
#
#if grep -q "gridpacks" HPlusCharm-GEN-fragment.py; then
#  if ! grep -q "/cvmfs/cms.cern.ch/phys_generator/gridpacks" HPlusCharm-GEN-fragment.py; then
#     echo "Gridpack inside fragment is not in cvmfs."
#    exit -1
#  fi
#fi

mkdir -p Configuration/GenProduction/python
cp ../../HPlusCharm-GEN-fragment.py Configuration/GenProduction/python
sed -i "s|__GRIDPACK__|${1}|g" Configuration/GenProduction/python/HPlusCharm-GEN-fragment.py

scram b
cd ../../
cmsDriver.py Configuration/GenProduction/python/HPlusCharm-GEN-fragment.py --fileout file:HPlusCharm-GEN.root --mc --eventcontent RAWSIM,LHE --datatier GEN,LHE --conditions 106X_upgrade2018_realistic_v4 --beamspot Realistic25ns13TeVEarly2018Collision --step LHE,GEN --geometry DB:Extended --era Run2_2018 --python_filename HPlusCharm-GEN_1_cfg.py --no_exec --customise Configuration/DataProcessing/Utils.addMonitoring --customise_commands process.source.numberEventsInLuminosityBlock="cms.untracked.uint32(100)" -n ${2} || exit $? ; 
cmsRun -e -j HPlusCharm-GEN_rt.xml HPlusCharm-GEN_1_cfg.py || exit $? ; 
echo ${2} events were ran

# Parse values from HPlusCharm-GEN_rt.xml report
totalEvents=$(grep -Po "(?<=<TotalEvents>)(\d*)(?=</TotalEvents>)" HPlusCharm-GEN_rt.xml | tail -n 1)
threads=$(grep -Po "(?<=<Metric Name=\"NumberOfThreads\" Value=\")(.*)(?=\"/>)" HPlusCharm-GEN_rt.xml | tail -n 1)
peakValueRss=$(grep -Po "(?<=<Metric Name=\"PeakValueRss\" Value=\")(.*)(?=\"/>)" HPlusCharm-GEN_rt.xml | tail -n 1)
totalSize=$(grep -Po "(?<=<Metric Name=\"Timing-tstoragefile-write-totalMegabytes\" Value=\")(.*)(?=\"/>)" HPlusCharm-GEN_rt.xml | tail -n 1)
totalJobTime=$(grep -Po "(?<=<Metric Name=\"TotalJobTime\" Value=\")(.*)(?=\"/>)" HPlusCharm-GEN_rt.xml | tail -n 1)
totalJobCPU=$(grep -Po "(?<=<Metric Name=\"TotalJobCPU\" Value=\")(.*)(?=\"/>)" HPlusCharm-GEN_rt.xml | tail -n 1)
eventThroughput=$(grep -Po "(?<=<Metric Name=\"EventThroughput\" Value=\")(.*)(?=\"/>)" HPlusCharm-GEN_rt.xml | tail -n 1)
avgEventTime=$(grep -Po "(?<=<Metric Name=\"AvgEventTime\" Value=\")(.*)(?=\"/>)" HPlusCharm-GEN_rt.xml | tail -n 1)
if [ -z "$eventThroughput" ]; then
  eventThroughput=$(bc -l <<< "scale=4; 1 / ($avgEventTime / $threads)")
fi
echo "Validation report of HPlusCharm-GEN sequence 1"
echo "Total events: $totalEvents"
echo "Threads: $threads"
echo "Peak value RSS: $peakValueRss MB"
echo "Total size: $totalSize MB"
echo "Total job time: $totalJobTime s"
echo "Total CPU time: $totalJobCPU s"
echo "Event throughput: $eventThroughput"
echo "CPU efficiency: "$(bc -l <<< "scale=2; ($totalJobCPU * $threads) / $totalJobTime * 100")" %"
echo "Size per event: "$(bc -l <<< "scale=4; ($totalSize * 1024 / $totalEvents)")" kB"
echo "Time per event: "$(bc -l <<< "scale=4; (1 / $eventThroughput)")" s"
