#!/bin/bash -e

sampleNames=(
  HPlusCharm_3FS_MuRFScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8
  HPlusCharm_4FS_MuRFScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8
  HPlusCharm_4FS_MuRFScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusBottom_4FS_MuRFScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8
  HPlusBottom_5FS_MuRFScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8
  HPlusBottom_5FS_MuRFScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
)

inputDir="${CMSSW_BASE}"/src/XPlusCharmAnalysis/HPlusCharm/test/MadGraph5_aMCatNLO/prod/cards
outptDir="${PWD}"/cards

mkdir -p "${outptDir}"
for sampleNameOld in "${sampleNames[@]}"; do
  sampleNameNew=${sampleNameOld//_HToGG/}
  mkdir "${outptDir}"/"${sampleNameNew}"
  for filePosx in extramodels.dat mg5amc.patch param_card.dat proc_card.dat run_card.dat ; do
    cp -p "${inputDir}"/"${sampleNameOld}"/"${sampleNameOld}"_"${filePosx}" \
          "${outptDir}"/"${sampleNameNew}"/"${sampleNameNew}"_"${filePosx}"
  done
  unset filePosx
  sed -i "s|${sampleNameOld}|${sampleNameNew}|g" \
    "${outptDir}"/"${sampleNameNew}"/"${sampleNameNew}"_proc_card.dat
done
unset sampleNameOld
unset sampleNames
