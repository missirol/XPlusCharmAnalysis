#!/bin/bash -e

sampleNames=(
  HPlusCharm_3FS_MuRFScaleDynX0p50_M125_TuneCP5_13TeV_amcatnlo_pythia8
  HPlusCharm_4FS_MuRFScaleDynX0p50_M125_TuneCP5_13TeV_amcatnlo_pythia8
  HPlusCharm_4FS_MuRFScaleDynX0p50_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusBottom_4FS_MuRFScaleDynX0p50_M125_TuneCP5_13TeV_amcatnlo_pythia8
  HPlusBottom_5FS_MuRFScaleDynX0p50_M125_TuneCP5_13TeV_amcatnlo_pythia8
  HPlusBottom_5FS_MuRFScaleDynX0p50_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
)

inputDir="${PWD}"/cards
outptDir="${PWD}"/cards

createNewConfigs(){
  [ $# -eq 2 ] || return
  mkdir "${outptDir}"/"${2}"
  for filePosx in extramodels.dat mg5amc.patch param_card.dat proc_card.dat run_card.dat ; do
    cp -p "${inputDir}"/"${1}"/"${1}"_"${filePosx}" "${outptDir}"/"${2}"/"${2}"_"${filePosx}"
  done
  unset filePosx
  sed -i "s|${1}|${2}|g" "${outptDir}"/"${2}"/"${2}"_proc_card.dat
}

mkdir -p "${outptDir}"
for sampleNameOld in "${sampleNames[@]}"; do

  sampleNameNew1=${sampleNameOld//_M125_/_HToGG_M125_}
  createNewConfigs "${sampleNameOld}" "${sampleNameNew1}"

  sampleNameNew2=${sampleNameOld//_M125_/_HToZZTo4L_M125_}
  sampleNameNew2=${sampleNameNew2//_amcatnlo_/_amcatnlo_JHUGenV7011_}
  sampleNameNew2=${sampleNameNew2//_amcatnloFXFX_/_amcatnloFXFX_JHUGenV7011_}
  createNewConfigs "${sampleNameOld}" "${sampleNameNew2}"
done
unset sampleNameOld
unset sampleNames inputDir outptDir
