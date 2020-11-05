#!/bin/bash

set -e

BASE_DIR=__BASE_DIR__
OUTP_DIR=__OUTP_DIR__

GEN_FRAGMENT_FILE=__GEN_FRAGMENT_FILE__

NUM_THREADS=__NUM_THREADS__
NUM_EVENTS=__NUM_EVENTS__
NUM_LUMIBLOCK=__NUM_LUMIBLOCK__
NUM_SEED=__NUM_SEED__

# enable CMSSW utilities (e.g. scram)
source /cvmfs/cms.cern.ch/cmsset_default.sh

###
### step: GEN
### ref: https://cms-pdmv.cern.ch/mcm/public/restapi/requests/get_setup/HIG-RunIISummer19UL18wmLHEGEN-00353
###
export SCRAM_ARCH=slc7_amd64_gcc700
cd ${BASE_DIR}/CMSSW_10_6_9/src
eval `scram runtime -sh`
cd ${OUTP_DIR}
cmsDriver.py ${GEN_FRAGMENT_FILE} --fileout file:GEN.root --mc --eventcontent RAWSIM,LHE --datatier GEN,LHE --conditions 106X_upgrade2018_realistic_v4 --beamspot Realistic25ns13TeVEarly2018Collision --step LHE,GEN --geometry DB:Extended --era Run2_2018 --python_filename GEN_cfg.py --customise Configuration/DataProcessing/Utils.addMonitoring --customise_commands "process.RandomNumberGeneratorService.externalLHEProducer.initialSeed = ${NUM_SEED}\nprocess.source.numberEventsInLuminosityBlock = cms.untracked.uint32(${NUM_EVENTS})\nprocess.source.firstLuminosityBlock = cms.untracked.uint32(${NUM_LUMIBLOCK})\nprocess.source.firstEvent = cms.untracked.uint32(1 + (${NUM_LUMIBLOCK} - 1) * ${NUM_EVENTS})\n" -n ${NUM_EVENTS}

###
### step: SIM
### ref: https://cms-pdmv.cern.ch/mcm/public/restapi/requests/get_setup/HIG-RunIISummer19UL18SIM-00282
###
export SCRAM_ARCH=slc7_amd64_gcc700
cd ${BASE_DIR}/CMSSW_10_6_4_patch1/src
eval `scram runtime -sh`
cd ${OUTP_DIR}
cmsDriver.py step1 --filein file:GEN.root --fileout file:SIM.root --mc --eventcontent RAWSIM --runUnscheduled --datatier GEN-SIM --conditions 106X_upgrade2018_realistic_v11_L1v1 --beamspot Realistic25ns13TeVEarly2018Collision --step SIM --nThreads ${NUM_THREADS} --geometry DB:Extended --era Run2_2018 --python_filename SIM_cfg.py --customise Configuration/DataProcessing/Utils.addMonitoring -n ${NUM_EVENTS}
rm -f GEN.root GEN_inLHE.root

###
### step: DIGI
### ref: https://cms-pdmv.cern.ch/mcm/public/restapi/requests/get_setup/HIG-RunIISummer19UL18DIGIPremix-00281
###
export SCRAM_ARCH=slc7_amd64_gcc700
cd ${BASE_DIR}/CMSSW_10_6_4_patch1/src
eval `scram runtime -sh`
cd ${OUTP_DIR}
cmsDriver.py step1 --filein file:SIM.root --fileout file:DIGI.root --pileup_input "dbs:/Neutrino_E-10_gun/RunIISummer19ULPrePremix-UL18_106X_upgrade2018_realistic_v11_L1v1-v2/PREMIX" --mc --eventcontent PREMIXRAW --runUnscheduled --datatier GEN-SIM-DIGI --conditions 106X_upgrade2018_realistic_v11_L1v1 --step DIGI,DATAMIX,L1,DIGI2RAW --procModifiers premix_stage2 --nThreads ${NUM_THREADS} --geometry DB:Extended --datamix PreMix --era Run2_2018 --python_filename DIGI_cfg.py --customise Configuration/DataProcessing/Utils.addMonitoring -n ${NUM_EVENTS}
rm -f SIM.root

###
### step: HLT
### ref: https://cms-pdmv.cern.ch/mcm/public/restapi/requests/get_setup/HIG-RunIISummer19UL18HLT-00281
###
export SCRAM_ARCH=slc7_amd64_gcc700
cd ${BASE_DIR}/CMSSW_10_2_16_UL/src
eval `scram runtime -sh`
cd ${OUTP_DIR}
cmsDriver.py step1 --filein file:DIGI.root --fileout file:HLT.root --mc --eventcontent RAWSIM --datatier GEN-SIM-RAW --conditions 102X_upgrade2018_realistic_v15 --customise_commands 'process.source.bypassVersionCheck = cms.untracked.bool(True)\n' --step HLT:2018v32 --nThreads ${NUM_THREADS} --geometry DB:Extended --era Run2_2018 --python_filename HLT_cfg.py --customise Configuration/DataProcessing/Utils.addMonitoring -n ${NUM_EVENTS}
rm -f DIGI.root

###
### step: RECO
### ref: https://cms-pdmv.cern.ch/mcm/public/restapi/requests/get_setup/HIG-RunIISummer19UL18RECO-00281
###
export SCRAM_ARCH=slc7_amd64_gcc700
cd ${BASE_DIR}/CMSSW_10_6_4_patch1/src
eval `scram runtime -sh`
cd ${OUTP_DIR}
cmsDriver.py step1 --filein file:HLT.root --fileout file:RECO.root --mc --eventcontent AODSIM --runUnscheduled --datatier AODSIM --conditions 106X_upgrade2018_realistic_v11_L1v1 --step RAW2DIGI,L1Reco,RECO,RECOSIM,EI --nThreads ${NUM_THREADS} --geometry DB:Extended --era Run2_2018 --python_filename RECO_cfg.py --customise Configuration/DataProcessing/Utils.addMonitoring -n ${NUM_EVENTS}
rm -f HLT.root

###
### step: MINIAOD
### ref: https://cms-pdmv.cern.ch/mcm/public/restapi/requests/get_setup/HIG-RunIISummer19UL18MiniAOD-00281
###
export SCRAM_ARCH=slc7_amd64_gcc700
cd ${BASE_DIR}/CMSSW_10_6_4_patch1/src
eval `scram runtime -sh`
cd ${OUTP_DIR}
cmsDriver.py step1 --filein file:RECO.root --fileout file:MINIAOD.root --mc --eventcontent MINIAODSIM --runUnscheduled --datatier MINIAODSIM --conditions 106X_upgrade2018_realistic_v11_L1v1 --step PAT --nThreads ${NUM_THREADS} --geometry DB:Extended --era Run2_2018 --python_filename MINIAOD_cfg.py --customise Configuration/DataProcessing/Utils.addMonitoring -n ${NUM_EVENTS}
#rm -f RECO.root

###
### step: NANOAOD
### ref: https://cms-pdmv.cern.ch/mcm/public/restapi/requests/get_setup/HIG-RunIISummer19UL18NanoAOD-00292
###
export SCRAM_ARCH=slc7_amd64_gcc700
cd ${BASE_DIR}/CMSSW_10_6_18/src
#git cms-merge-topic missirol/devel_nAODGenWgts_mg26new
##git cms-addpkg PhysicsTools/NanoAOD
##git remote add kdlong https://github.com/kdlong/cmssw.git
##git fetch kdlong
##git checkout 9dc67039c06b6779193013782e90275b7f081d7b PhysicsTools/NanoAOD/plugins/GenWeightsTableProducer.cc
eval `scram runtime -sh`
cd ${OUTP_DIR}
cmsDriver.py step1 --filein file:MINIAOD.root --fileout file:NANOAOD.root --mc --eventcontent NANOAODSIM --datatier NANOAODSIM --conditions 106X_upgrade2018_realistic_v11_L1v1 --step NANO --nThreads ${NUM_THREADS} --era Run2_2018 --python_filename NANOAOD_cfg.py --customise Configuration/DataProcessing/Utils.addMonitoring --customise_commands "process.add_(cms.Service('InitRootHandlers', EnableIMT = cms.untracked.bool(False)))\n" -n ${NUM_EVENTS}
rm -f MINIAOD.root
