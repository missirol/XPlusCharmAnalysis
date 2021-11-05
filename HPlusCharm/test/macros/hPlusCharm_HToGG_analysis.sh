#!/bin/bash -e

declare -A samplesMap
samplesMap["hc_3FS_ScaleDynam"]="/pnfs/psi.ch/cms/trivcat/store/user/bevila_t/test2/phys/xpluscharm/prod/210924/output_HPlusCharm_3FS_DynScaleEtOver4_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["hc_3FS_ScaleFixed"]="/pnfs/psi.ch/cms/trivcat/store/user/bevila_t/test2/phys/xpluscharm/prod/210924/output_HPlusCharm_3FS_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["hc_4FS_ScaleDynam"]="/pnfs/psi.ch/cms/trivcat/store/user/bevila_t/test2/phys/xpluscharm/prod/210924/output_HPlusCharm_4FS_DynScaleEtOver4_NoGenCuts_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["hc_4FS_ScaleFixed"]="/pnfs/psi.ch/cms/trivcat/store/user/bevila_t/test2/phys/xpluscharm/prod/210924/output_HPlusCharm_4FS_NoGenCuts_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["hc_4FS_ScaleFixed_FXFX"]="/pnfs/psi.ch/cms/trivcat/store/user/bevila_t/test2/phys/xpluscharm/prod/211001/output_HPlusCharm_4FS_NoGenCuts_FXFX_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
samplesMap["hc_4FS_ScaleDynam_FXFX"]="/pnfs/psi.ch/cms/trivcat/store/user/bevila_t/test2/phys/xpluscharm/prod/211006/output_HPlusCharm_4FS_DynScaleEtOver4_M125_13TeV_amcatnloFXFX_pythia8"
samplesMap["hc_4FS_ScaleDynam_FXFX_v2"]="/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test/phys/xpluscharm/prod/211028/output_HPlusCharm_4FS_DynScaleEtOver4_HToGG_M125_13TeV_amcatnloFXFX_pythia8"

for sampleKey in ${!samplesMap[@]}; do
  sampleDir=${samplesMap[${sampleKey}]}

  cmsRun macros/genXSecAnalyser_cfg.py inputFiles=file:${sampleDir}/job_*/GEN.root &> ${sampleKey}_genXSecAn.txt
  rm -f ${sampleKey}_hggPlusCharmGENLevel.root
  xpcRun -i ${sampleDir}/job_*/NANOGEN.root -o ${sampleKey}_hggPlusCharmGENLevel.root -p AnalysisDriverHggPlusCharmGENLevel

  unset sampleDir
done
unset sampleKey
