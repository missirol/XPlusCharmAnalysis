#!/bin/bash

# current requirements for running this script:
# - make sure the UFO is in the same directory as this script
# - run the script from the directory that contains it

INI_DIR=${PWD}

if [ ! -f ${INI_DIR}/SM_Hgg_HC_UFO.tar.xz ]; then
  printf "%s\n" ">> missing UFO file: SM_Hgg_HC_UFO.tar.xz"
  exit 1
fi

if [ ! -d genproductions ]; then
  git clone --depth 1 https://github.com/cms-sw/genproductions.git -o cms-sw -b master
fi

samples=(
  HPlusCharm_M125_TuneCP5_13TeV_madgraphMLM_pythia8
  HPlusCharmYC0_M125_TuneCP5_13TeV_madgraphMLM_pythia8
  HPlusCharmYC1_M125_TuneCP5_13TeV_madgraphMLM_pythia8
  HPlusCharmYC2_M125_TuneCP5_13TeV_madgraphMLM_pythia8
)

for sample_i in "${samples[@]}"; do

  if [ ! -d genproductions/bin/MadGraph5_aMCatNLO/cards/production/2017/13TeV/${sample_i} ]; then
    if [ -d cards/${sample_i} ]; then
      cp -r cards/${sample_i} genproductions/bin/MadGraph5_aMCatNLO/cards/production/2017/13TeV
    else
      printf "%s\n" ">> missing directory: cards/${sample_i}"
      exit 1
    fi
  fi

  sed -i "s|wget --no-check-certificate https://cms-project-generators.web.cern.ch/cms-project-generators/|cp ${INI_DIR}/\$\{model\} |g" ${INI_DIR}/genproductions/bin/MadGraph5_aMCatNLO/gridpack_generation.sh

  cd ${INI_DIR}/genproductions/bin/MadGraph5_aMCatNLO

  ./gridpack_generation.sh ${sample_i} cards/production/2017/13TeV/${sample_i} "local" "ALL" slc7_amd64_gcc630

  cd ${INI_DIR}

done
unset sample_i

unset LHE_SCRAM_ARCH LHE_CMSSW_RELEASE INI_DIR samples
