#!/bin/bash -e

# current requirements for running this script:
# - run the script from the directory that contains it

INI_DIR=${PWD}

UFO_FILEPATH=${INI_DIR}/loop_sm_MSbar_yb_yc.tar.gz

if ! [ -z ${UFO_FILEPATH} ]; then
  if [ ! -f ${UFO_FILEPATH} ]; then
    printf "%s\n" ">> missing UFO file: ${UFO_FILEPATH}"
    scp ${USER_CERN}@lxplus.cern.ch:/afs/cern.ch/work/m/missirol/public/for_psiuzh/phys/loop_sm_MSbar_yb_yc.tar.gz ${UFO_FILEPATH}
  fi
fi

if [ ! -d genproductions ]; then
  date
  git clone https://github.com/cms-sw/genproductions.git -o cms-sw -b master #-n genproductions
  cd genproductions
  git checkout -b hpluscharm bc614d15 # older: 271dea53f
  cd ${OLDPWD}
fi

samples=(
  HPlusCharm_3FS_M125_13TeV_amcatnlo_pythia8
  HPlusCharm_4FS_M125_13TeV_amcatnlo_pythia8
)

for sample_i in "${samples[@]}"; do
  date

  if [ ! -d genproductions/bin/MadGraph5_aMCatNLO/cards/production/2017/13TeV/${sample_i} ]; then
    if [ -d cards/${sample_i} ]; then
      cp -r cards/${sample_i} genproductions/bin/MadGraph5_aMCatNLO/cards/production/2017/13TeV
    else
      printf "%s\n" ">> missing directory: cards/${sample_i}"
      exit 1
    fi
  fi

  if ! [ -z ${UFO_FILEPATH} ]; then
    sed -i "s|wget --no-check-certificate https://cms-project-generators.web.cern.ch/cms-project-generators/|cp ${INI_DIR}/\$\{model\} |g" \
      ${INI_DIR}/genproductions/bin/MadGraph5_aMCatNLO/gridpack_generation.sh
  fi

  cd ${INI_DIR}/genproductions/bin/MadGraph5_aMCatNLO
  ./gridpack_generation.sh ${sample_i} cards/production/2017/13TeV/${sample_i} "local" "ALL" slc7_amd64_gcc820
  cd ${INI_DIR}
done
unset sample_i

date

unset INI_DIR UFO_FILEPATH samples
