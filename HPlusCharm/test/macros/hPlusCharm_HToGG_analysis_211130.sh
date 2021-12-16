#!/bin/bash -ex

### paths to input files
declare -A samplesMap
samplesMap["HPlusCharmGENVal_3FS_MuRFScaleDynX0p25_PSScaleDynX0p25"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test2/phys/xpluscharm/prod/211130/output_HPlusCharmGENVal_3FS_MuRFScaleDynX0p25_PSScaleDynX0p25_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["HPlusCharmGENVal_3FS_MuRFScaleDynX0p50_PSScaleDynX0p50"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test2/phys/xpluscharm/prod/211130/output_HPlusCharmGENVal_3FS_MuRFScaleDynX0p50_PSScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["HPlusCharmGENVal_3FS_MuRFScaleDynX0p50_PSScaleDynX1p00"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test2/phys/xpluscharm/prod/211130/output_HPlusCharmGENVal_3FS_MuRFScaleDynX0p50_PSScaleDynX1p00_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["HPlusCharmGENVal_3FS_MuRFScaleDynX1p00_PSScaleDynX1p00"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test2/phys/xpluscharm/prod/211130/output_HPlusCharmGENVal_3FS_MuRFScaleDynX1p00_PSScaleDynX1p00_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["HPlusCharmGENVal_3FS_MuRFScaleDynX1p50_PSScaleDynX1p50"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test2/phys/xpluscharm/prod/211130/output_HPlusCharmGENVal_3FS_MuRFScaleDynX1p50_PSScaleDynX1p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["HPlusCharmGENVal_3FS_MuRFScaleDynX2p00_PSScaleDynX2p00"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test2/phys/xpluscharm/prod/211130/output_HPlusCharmGENVal_3FS_MuRFScaleDynX2p00_PSScaleDynX2p00_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["HPlusCharmGENVal_3FS_MuRFScaleFixedV01_PSScaleDynX0p50"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test2/phys/xpluscharm/prod/211130/output_HPlusCharmGENVal_3FS_MuRFScaleFixedV01_PSScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["HPlusCharmGENVal_3FS_MuRFScaleFixedV01_PSScaleDynX1p00"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test2/phys/xpluscharm/prod/211130/output_HPlusCharmGENVal_3FS_MuRFScaleFixedV01_PSScaleDynX1p00_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["HPlusCharmGENVal_4FS_MuRFScaleDynX0p25_PSScaleDynX0p25"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test2/phys/xpluscharm/prod/211130/output_HPlusCharmGENVal_4FS_MuRFScaleDynX0p25_PSScaleDynX0p25_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["HPlusCharmGENVal_4FS_MuRFScaleDynX0p50_PSScaleDynX0p50"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test2/phys/xpluscharm/prod/211130/output_HPlusCharmGENVal_4FS_MuRFScaleDynX0p50_PSScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["HPlusCharmGENVal_4FS_MuRFScaleDynX0p50_PSScaleDynX1p00"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test2/phys/xpluscharm/prod/211130/output_HPlusCharmGENVal_4FS_MuRFScaleDynX0p50_PSScaleDynX1p00_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["HPlusCharmGENVal_4FS_MuRFScaleDynX1p00_PSScaleDynX1p00"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test2/phys/xpluscharm/prod/211130/output_HPlusCharmGENVal_4FS_MuRFScaleDynX1p00_PSScaleDynX1p00_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["HPlusCharmGENVal_4FS_MuRFScaleDynX1p50_PSScaleDynX1p50"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test2/phys/xpluscharm/prod/211130/output_HPlusCharmGENVal_4FS_MuRFScaleDynX1p50_PSScaleDynX1p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["HPlusCharmGENVal_4FS_MuRFScaleDynX2p00_PSScaleDynX2p00"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test2/phys/xpluscharm/prod/211130/output_HPlusCharmGENVal_4FS_MuRFScaleDynX2p00_PSScaleDynX2p00_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["HPlusCharmGENVal_4FS_MuRFScaleFixedV01_PSScaleDynX0p50"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test2/phys/xpluscharm/prod/211130/output_HPlusCharmGENVal_4FS_MuRFScaleFixedV01_PSScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["HPlusCharmGENVal_4FS_MuRFScaleFixedV01_PSScaleDynX1p00"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test2/phys/xpluscharm/prod/211130/output_HPlusCharmGENVal_4FS_MuRFScaleFixedV01_PSScaleDynX1p00_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"

### main

if [ "$#" -ne 1 ]; then
  printf "\n%s\n" " >>> ERROR -- invalid command-line arguments:"
  printf "%s\n\n" "           [1] path to output directory"
  exit 1
fi

OUTPUTDIR="${1}"

if [ -d "${OUTPUTDIR}" ]; then
  printf "\n%s\n" " >>> ERROR -- target output directory already exists: ${OUTPUTDIR}"
  exit 1
fi

runJob(){
  [ $# -eq 2 ] || (return 1)
  cd "${OUTPUTDIR}"
  cmsRun "${CMSSW_BASE}"/src/XPlusCharmAnalysis/HPlusCharm/test/macros/genXSecAnalyser_cfg.py inputFiles="file:${2}/job_*/GEN.root" &> "${1}"_genXSecAn.txt
  rm -f "${1}"_hggPlusCharmGENLevelV2.root
  xpcRun -i "${2}/job_*/NANOGEN.root" -o "${1}"_hggPlusCharmGENLevelV2.root -p AnalysisDriverHggPlusCharmGENLevelV2
}

mkdir -p "${OUTPUTDIR}"

NUM_PROC=$(nproc)
for sampleKey in ${!samplesMap[@]}; do
  while [ $(jobs -p | wc -l) -ge "${NUM_PROC}" ]; do sleep 2; done
  sampleDir=${samplesMap[${sampleKey}]}
  if [ -d "${sampleDir}" ]; then
    (runJob "${sampleKey}" "${sampleDir}") || true &
  else
    printf "\n%s\n" " >>> ERROR -- target input directory does not exist: ${sampleDir}"
    exit 1
  fi
  unset sampleDir
done
unset sampleKey
unset runJob

jobs
wait || true

unset OUTPUTDIR
