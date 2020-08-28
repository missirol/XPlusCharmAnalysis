#!/bin/bash

# prerequisite: SM_Hgg_HC_UFO.tar.xz

# output directory
OUT_DIR=${PWD}/output_test01

# directory containing local MG5_aMC installation
MG5_DIR=${PWD}/MG5_aMC_v2_6_7

# name of output directories for different simulated processes
OUTPRC_SUM=HPlusCharm_M125_TuneCP5_13TeV_madgraphMLM_pythia8
OUTPRC_YC0=HPlusCharmYC0_M125_TuneCP5_13TeV_madgraphMLM_pythia8
OUTPRC_YC1=HPlusCharmYC1_M125_TuneCP5_13TeV_madgraphMLM_pythia8
OUTPRC_YC2=HPlusCharmYC2_M125_TuneCP5_13TeV_madgraphMLM_pythia8

if [ -d ${OUT_DIR} ]; then
  printf "%s\n" ">> target output directory already exists: ${OUT_DIR}"
  exit 1
fi

if [ ! -d ${MG5_DIR} ]; then
  if [ ! -f SM_Hgg_HC_UFO.tar.xz ];  then
    printf "%s\n" ">> missing UFO file: SM_Hgg_HC_UFO.tar.xz"
    exit 1
  fi

  printf "%s\n" ">> setting up MadGraph: ${MG5_DIR}"
  [ -f MG5_aMC_v2.6.7.tar.gz ] || (wget https://launchpad.net/mg5amcnlo/2.0/2.6.x/+download/MG5_aMC_v2.6.7.tar.gz)
  tar xzf MG5_aMC_v2.6.7.tar.gz
fi

echo "text_editor = emacs -nw" >> ${MG5_DIR}/input/mg5_configuration.txt

if [ ! -d ${MG5_DIR}/models/SM_Hgg_HC_UFO ]; then
  if [ ! -d SM_Hgg_HC_UFO ]; then
    if [ -f SM_Hgg_HC_UFO.tar.xz ];  then
      tar xf SM_Hgg_HC_UFO.tar.xz
    else
      printf "%s\n" ">> missing UFO file: SM_Hgg_HC_UFO.tar.xz"
      exit 1
    fi
  fi
  mv SM_Hgg_HC_UFO ${MG5_DIR}/models
fi

mkdir -p ${OUT_DIR}

cat <<EOF > ${OUT_DIR}/HPlusCharm_generateProcesses.txt
import model SM_Hgg_HC_UFO

generate p p > h c SMHLOOP=1
add process p p > h c~ SMHLOOP=1
output ${OUTPRC_SUM}

generate p p > h c SMHLOOP==1
add process p p > h c~ SMHLOOP==1
output ${OUTPRC_YC0}

generate p p > h c SMHLOOP=1 SMHLOOP^2==1
add process p p > h c~ SMHLOOP=1 SMHLOOP^2==1
output ${OUTPRC_YC1}

generate p p > h c SMHLOOP=0
add process p p > h c~ SMHLOOP=0
output ${OUTPRC_YC2}

exit
EOF

pushd ${OUT_DIR}
${MG5_DIR}/bin/mg5_aMC HPlusCharm_generateProcesses.txt
popd

unset OUT_DIR MG5_DIR OUTPRC_SUM OUTPRC_YC0 OUTPRC_YC1 OUTPRC_YC2
