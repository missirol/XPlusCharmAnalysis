#!/bin/bash

# prerequisite: HC_NLO_X0_UFO_yb_yc.tar.gz

# output directory
OUT_DIR=${PWD}/output_test01

# directory containing local MG5_aMC installation
MG5_DIR=${PWD}/MG5_aMC_v2_6_7

# name of output directories for different simulated processes
OUTPRC_SUM=HPlusCharm_M125_TuneCP5_13TeV_madgraphMLM_pythia8

if [ -d ${OUT_DIR} ]; then
  printf "%s\n" ">> target output directory already exists: ${OUT_DIR}"
  exit 1
fi

if [ ! -d ${MG5_DIR} ]; then
  if [ ! -f HC_NLO_X0_UFO_yb_yc.tar.gz ];  then
    printf "%s\n" ">> missing UFO file: SM_Hgg_HC_UFO.tar.xz"
    exit 1
  fi

  printf "%s\n" ">> setting up MadGraph: ${MG5_DIR}"
  [ -f MG5_aMC_v2.6.7.tar.gz ] || (wget https://launchpad.net/mg5amcnlo/2.0/2.6.x/+download/MG5_aMC_v2.6.7.tar.gz)
  tar xzf MG5_aMC_v2.6.7.tar.gz
fi

echo "text_editor = emacs -nw" >> ${MG5_DIR}/input/mg5_configuration.txt

if [ ! -d ${MG5_DIR}/models/HC_NLO_X0_UFO_yb_yc ]; then
  if [ ! -d HC_NLO_X0_UFO_yb_yc ]; then
    if [ -f HC_NLO_X0_UFO_yb_yc.tar.gz ];  then
      tar xf HC_NLO_X0_UFO_yb_yc.tar.gz
    else
      printf "%s\n" ">> missing UFO file: HC_NLO_X0_UFO_yb_yc.tar.gz"
      exit 1
    fi
  fi
  mv SM_Hgg_HC_UFO ${MG5_DIR}/models
fi

mkdir -p ${OUT_DIR}

cat <<@EOF > ${OUT_DIR}/HPlusCharm_generateProcesses.txt
import model HC_NLO_X0_UFO_yb_yc-heft_yb_yc

generate p p > x0 c / t
add process p p > x0 c~ / t
output ${OUTPRC_SUM}

exit
@EOF

pushd ${OUT_DIR}
${MG5_DIR}/bin/mg5_aMC HPlusCharm_generateProcesses.txt
popd

unset OUT_DIR MG5_DIR OUTPRC_SUM OUTPRC_YC0 OUTPRC_YC1 OUTPRC_YC2
