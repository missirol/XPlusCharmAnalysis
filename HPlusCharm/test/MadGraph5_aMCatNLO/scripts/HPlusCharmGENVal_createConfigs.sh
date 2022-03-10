#!/bin/bash -ex

cd "${CMSSW_BASE}"/src/XPlusCharmAnalysis/HPlusCharm/test/MadGraph5_aMCatNLO/prod

FSNAME=4FS

reftag=HPlusCharmGENVal_"${FSNAME}"_MuRFScaleDynX0p50_PSScaleDynX0p50_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8

newtags=(
  HPlusCharmGENVal_"${FSNAME}"_MuRFScaleDynX0p12_PSScaleDynX0p12_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusCharmGENVal_"${FSNAME}"_MuRFScaleDynX0p25_PSScaleDynX0p25_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusCharmGENVal_"${FSNAME}"_MuRFScaleDynX0p50_PSScaleDynX0p50_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusCharmGENVal_"${FSNAME}"_MuRFScaleDynX0p50_PSScaleDynX1p00_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusCharmGENVal_"${FSNAME}"_MuRFScaleDynX1p00_PSScaleDynX1p00_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusCharmGENVal_"${FSNAME}"_MuRFScaleDynX1p50_PSScaleDynX1p50_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusCharmGENVal_"${FSNAME}"_MuRFScaleDynX2p00_PSScaleDynX2p00_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusCharmGENVal_"${FSNAME}"_MuRFScaleFixedV01_PSScaleDynX0p50_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusCharmGENVal_"${FSNAME}"_MuRFScaleFixedV01_PSScaleDynX1p00_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
)

for newtag in "${newtags[@]}"; do
  if [ "${reftag}" = "${newtag}" ]; then
    continue
  fi

  rm -rf cards/"${newtag}"
  cp -r cards/"${reftag}" cards/"${newtag}"

  for fpostfix in extramodels.dat mg5amc.patch param_card.dat proc_card.dat run_card.dat; do
    mv cards/"${newtag}"/"${reftag}"_"${fpostfix}" cards/"${newtag}"/"${newtag}"_"${fpostfix}"
  done

  sed -i "s|${reftag}|${newtag}|g" cards/"${newtag}"/"${newtag}"_proc_card.dat
  cp fragments/"${reftag/_M125_/_HToGG_M125_}".py fragments/"${newtag/_M125_/_HToGG_M125_}".py
  cp wfs/"${reftag/_M125_/_HToGG_M125_}"_workflows_UL18_GENOnly.json wfs/"${newtag/_M125_/_HToGG_M125_}"_workflows_UL18_GENOnly.json
done
