#!/bin/bash

# prerequisite: HC_NLO_X0_UFO_yb_yc.tar.gz

# output directory
OUT_DIR=${PWD}/output_test01

# name of output sub-directory with MG5 outputs
OUT_PRC=HPlusCharm_4FS_M125_TuneCP5_13TeV-amcatnlo-pythia8

# directory containing local MG5_aMC installation
MG5_DIR=${PWD}/MG5_aMC_v2_6_7

if [ -d ${OUT_DIR} ]; then
  printf "%s\n" ">> target output directory already exists: ${OUT_DIR}"
  exit 1
fi

if [ ! -d ${MG5_DIR} ]; then
  if [ ! -f HC_NLO_X0_UFO_yb_yc.tar.gz ];  then
    printf "%s\n" ">> missing UFO file: HC_NLO_X0_UFO_yb_yc.tar.xz"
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
  mv HC_NLO_X0_UFO_yb_yc ${MG5_DIR}/models
fi

mkdir -p ${OUT_DIR}

cat <<@EOF > ${OUT_DIR}/HPlusCharm_generateProcesses.txt
import model HC_NLO_X0_UFO_yb_yc-heft

generate p p > x0 c / t
add process p p > x0 c~ / t
output ${OUT_PRC}

exit
@EOF

pushd ${OUT_DIR}
${MG5_DIR}/bin/mg5_aMC HPlusCharm_generateProcesses.txt
popd

unset OUT_DIR OUT_PRC MG5_DIR
