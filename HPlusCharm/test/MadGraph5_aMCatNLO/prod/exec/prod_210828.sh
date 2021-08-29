#!/bin/bash -ex

[ $# -eq 1 ] || exit 1

BASEDIR="${CMSSW_BASE}"/src/XPlusCharmAnalysis/HPlusCharm/test/MadGraph5_aMCatNLO
OUTDIR="${1}"

SAMPLE_TAGS=(
  HPlusCharm_3FS
  HPlusCharm_4FS
  HPlusBottom_4FS
  HPlusBottom_5FS
)

for sampleTag_i in "${SAMPLE_TAGS[@]}"; do

  bdriver_mg5naod \
  -d "${BASEDIR}"/../../../../../../cmssw_areas \
  -w "${BASEDIR}"/prod/wfs/"${sampleTag_i}"_HToGG_M125_workflows_UL18.json \
  -g "${BASEDIR}"/genproductions/bin/MadGraph5_aMCatNLO/"${sampleTag_i}"_M125_13TeV_amcatnlo_pythia8_slc7_amd64_gcc820_CMSSW_10_6_19_tarball.tar.xz \
  -f "${BASEDIR}"/prod/fragments/"${sampleTag_i}"_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8.py \
  -p filelist:"${BASEDIR}"/prod/data/MinBias_RunIISummer19UL18SIM_SIM.txt \
  -o "${OUTDIR}"/output_"${sampleTag_i}"_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8 \
  -l 1 -j 500 -n 200 --cpus 4 --mem 4000 --time 08:00:00
done
unset sampleTag_i

unset BASEDIR OUTDIR SAMPLE_TAGS
