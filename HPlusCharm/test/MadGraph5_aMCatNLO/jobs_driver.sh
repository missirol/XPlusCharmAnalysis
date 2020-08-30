#!/bin/bash

set -e

# relative path to output directories without job index
output_dir=output_hc

if [ -d ${output_dir} ]; then
  printf "%s\n" ">> target output directory already exists: ${output_dir}"
  exit 1
fi

# set up all the necessary CMSSW releases
# for the different steps of the simulation+reconstruction chain
cmssw_releases=(
  CMSSW_10_2_16_UL
  CMSSW_10_6_4_patch1
  CMSSW_10_6_5
  CMSSW_10_6_9
)

export SCRAM_ARCH=slc7_amd64_gcc700
for cmssw_rel in "${cmssw_releases[@]}"; do
  [ -d ${cmssw_rel} ] || scram p CMSSW ${cmssw_rel}
done
unset cmssw_rel cmssw_releases

# configure fragment for GEN step
# (done in the CMSSW release used for the GEN step)
pushd CMSSW_10_6_9/src &> /dev/null
eval `scram runtime -sh`
mkdir -p Configuration/GenProductions/python
sed "s|__GRIDPACK__|${PWD}/../../genproductions/bin/MadGraph5_aMCatNLO/HPlusCharm_M125_TuneCP5_13TeV_madgraphMLM_pythia8_slc7_amd64_gcc630_CMSSW_9_3_16_tarball.tar.xz|g" \
 ../../HPlusCharm_HToGG_M125_GEN_fragment.py > Configuration/GenProductions/python/HPlusCharm_HToGG_M125_GEN_fragment.py
scram b &> /dev/null
popd &> /dev/null

for out_idx in {1..2}; do
  outdir_i=${output_dir}/job_${out_idx}
  mkdir -p ${outdir_i}

  sed \
   -e "s|__BASE_DIR__|${PWD}|g" \
   -e "s|__OUTP_DIR__|${PWD}/${outdir_i}|g" \
   -e "s|__GEN_FRAGMENT_FILE__|Configuration/GenProductions/python/HPlusCharm_HToGG_M125_GEN_fragment.py|g" \
   -e "s|__NUM_THREADS__|4|g" \
   -e "s|__NUM_EVENTS__|4|g" \
   -e "s|__NUM_LUMIBLOCK__|${out_idx}|g" \
   -e "s|__NUM_SEED__|${out_idx}|g" \
   cmsRun_UL18.templ.sh > ${outdir_i}/run.sh

  chmod u+x ${outdir_i}/run.sh
  echo ${outdir_i}/run.sh
  unset outdir_i
done
unset out_idx
unset output_dir
