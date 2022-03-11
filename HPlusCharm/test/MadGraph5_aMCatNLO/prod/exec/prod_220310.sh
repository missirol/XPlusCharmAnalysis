#!/bin/bash -ex

if [ $# -ne 1 ]; then
  printf "%s\n" ">> ERROR -- specify 1 cmd-line arg: path to output directory"
  exit 1
fi

BASE_DIR="${CMSSW_BASE}"/src/XPlusCharmAnalysis/HPlusCharm/test/MadGraph5_aMCatNLO
OUT_DIR="${1}"

if [ -d "${OUT_DIR}" ]; then
  printf "%s\n" ">> ERROR -- target output directory already exists: ${OUT_DIR}"
  exit 1
fi

# # list of MinBias SIM files for PU mixing:
# # - DAS sample needs to match MC scenario used in wf config (see -w below)
# # - restricted to files available at a T2
# dasgoclient -query "file dataset=/MinBias_TuneCP5_13TeV-pythia8/RunIISummer19UL18SIM-106X_upgrade2018_realistic_v4-v1/SIM site=T2_TR_METU" \
#   > "${BASE_DIR}"/.MinBias_RunIISummer19UL18SIM_SIM.txt

# loop over MC samples to be produced
SAMPLE_TAGS=(
  HPlusCharm_3FS_MuRFScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8
  HPlusCharm_3FS_MuRFScaleDynX0p50_HToZZTo4L_M125_TuneCP5_13TeV_amcatnlo_JHUGenV7011_pythia8
  HPlusCharm_4FS_MuRFScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8
  HPlusCharm_4FS_MuRFScaleDynX0p50_HToZZTo4L_M125_TuneCP5_13TeV_amcatnlo_JHUGenV7011_pythia8
  HPlusCharm_4FS_MuRFScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusCharm_4FS_MuRFScaleDynX0p50_HToZZTo4L_M125_TuneCP5_13TeV_amcatnloFXFX_JHUGenV7011_pythia8

  HPlusBottom_4FS_MuRFScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8
  HPlusBottom_4FS_MuRFScaleDynX0p50_HToZZTo4L_M125_TuneCP5_13TeV_amcatnlo_JHUGenV7011_pythia8
  HPlusBottom_5FS_MuRFScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8
  HPlusBottom_5FS_MuRFScaleDynX0p50_HToZZTo4L_M125_TuneCP5_13TeV_amcatnlo_JHUGenV7011_pythia8
  HPlusBottom_5FS_MuRFScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusBottom_5FS_MuRFScaleDynX0p50_HToZZTo4L_M125_TuneCP5_13TeV_amcatnloFXFX_JHUGenV7011_pythia8
)

for sampleTag_i in "${SAMPLE_TAGS[@]}"; do

  wget https://missirol.web.cern.ch/missirol/phys/higgsPlusCharm/220310/gridpacks/"${sampleTag_i}"_slc7_amd64_gcc820_CMSSW_10_6_19_tarball.tar.xz

  bdriver_mg5naod \
   -d "${BASE_DIR}"/../../../../../../cmssw_areas \
   -w "${BASE_DIR}"/prod/wfs/"${sampleTag_i}"_workflows_UL18.json \
   -g "${sampleTag_i}"_slc7_amd64_gcc820_CMSSW_10_6_19_tarball.tar.xz \
   -f "${BASE_DIR}"/prod/fragments/"${sampleTag_i}".py \
   -p filelist:"${BASE_DIR}"/prod/data/MinBias_RunIISummer19UL18SIM_SIM.txt \
   -o "${OUT_DIR}"/output_"${sampleTag_i}" \
   -l 1 -j 1 -n 10 --cpus 1 --mem 1000 --time 08:00:00

  rm -f "${sampleTag_i}"_slc7_amd64_gcc820_CMSSW_10_6_19_tarball.tar.xz
done
