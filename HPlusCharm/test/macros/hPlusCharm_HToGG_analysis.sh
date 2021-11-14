#!/bin/bash -ex

### paths to input files

declare -A samplesMap
samplesMap["hc_3FS_ScaleDynam"]="/pnfs/psi.ch/cms/trivcat/store/user/bevila_t/test2/phys/xpluscharm/prod/210924/output_HPlusCharm_3FS_DynScaleEtOver4_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["hc_3FS_ScaleFixed"]="/pnfs/psi.ch/cms/trivcat/store/user/bevila_t/test2/phys/xpluscharm/prod/210924/output_HPlusCharm_3FS_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["hc_4FS_ScaleDynam"]="/pnfs/psi.ch/cms/trivcat/store/user/bevila_t/test2/phys/xpluscharm/prod/210924/output_HPlusCharm_4FS_DynScaleEtOver4_NoGenCuts_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["hc_4FS_ScaleFixed"]="/pnfs/psi.ch/cms/trivcat/store/user/bevila_t/test2/phys/xpluscharm/prod/210924/output_HPlusCharm_4FS_NoGenCuts_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["hc_4FS_ScaleFixed_FXFX"]="/pnfs/psi.ch/cms/trivcat/store/user/bevila_t/test2/phys/xpluscharm/prod/211001/output_HPlusCharm_4FS_NoGenCuts_FXFX_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["hc_4FS_ScaleDynam_FXFX"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test/phys/xpluscharm/prod/211028/output_HPlusCharm_4FS_DynScaleEtOver4_HToGG_M125_13TeV_amcatnloFXFX_pythia8"

samplesMap["hc_3FS_ScaleDynam_PSScale0p25"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test/phys/xpluscharm/prod/211102/output_HPlusCharm_3FS_DynScaleEtOver4_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["hc_4FS_ScaleDynam_FXFX_PSScale0p25"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test/phys/xpluscharm/prod/211102/output_HPlusCharm_4FS_DynScaleEtOver4_HToGG_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8"

samplesMap["hc_3FS_ScaleDynam_PSScale0p50"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test/phys/xpluscharm/prod/211103/output_HPlusCharm_3FS_DynScaleEtOver4_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["hc_4FS_ScaleDynam_FXFX_PSScale0p50"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test/phys/xpluscharm/prod/211103/output_HPlusCharm_4FS_DynScaleEtOver4_HToGG_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8"

samplesMap["hc_3FS_ScaleFixed_PSScaleFixed"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test/phys/xpluscharm/prod/211105/output_HPlusCharm_3FS_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["hc_4FS_ScaleFixed_FXFX_PSScaleFixed"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test/phys/xpluscharm/prod/211105/output_HPlusCharm_4FS_HToGG_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8"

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
  (runJob "${sampleKey}" "${sampleDir}") || true &
  unset sampleDir
done
unset sampleKey
unset runJob

jobs
wait || true

unset OUTPUTDIR
