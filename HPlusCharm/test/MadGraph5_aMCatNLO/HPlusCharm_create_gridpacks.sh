#!/bin/bash -e

INI_DIR=$(dirname $(readlink -e "${BASH_SOURCE[0]}"))

UFO_FILEPATH="${INI_DIR}"/loop_sm_MSbar_yb_yc.tar.gz

GENPROD_FORK=missirol
GENPROD_BRANCH=devel_3FS # devel_3FS_GENVal

RUN_SAMPLES_IN_PARALLEL=true

SAMPLENAMES=(
#  HPlusCharmGENVal_3FS_MuRFScaleDynX0p25_PSScaleDynX0p25_M125_TuneCP5_13TeV_amcatnlo_pythia8
#  HPlusCharmGENVal_3FS_MuRFScaleDynX0p50_PSScaleDynX0p50_M125_TuneCP5_13TeV_amcatnlo_pythia8
#  HPlusCharmGENVal_3FS_MuRFScaleDynX0p50_PSScaleDynX1p00_M125_TuneCP5_13TeV_amcatnlo_pythia8
#  HPlusCharmGENVal_3FS_MuRFScaleDynX1p00_PSScaleDynX1p00_M125_TuneCP5_13TeV_amcatnlo_pythia8
#  HPlusCharmGENVal_3FS_MuRFScaleDynX1p50_PSScaleDynX1p50_M125_TuneCP5_13TeV_amcatnlo_pythia8
#  HPlusCharmGENVal_3FS_MuRFScaleDynX2p00_PSScaleDynX2p00_M125_TuneCP5_13TeV_amcatnlo_pythia8
#  HPlusCharmGENVal_3FS_MuRFScaleFixedV01_PSScaleDynX0p50_M125_TuneCP5_13TeV_amcatnlo_pythia8
#  HPlusCharmGENVal_3FS_MuRFScaleFixedV01_PSScaleDynX1p00_M125_TuneCP5_13TeV_amcatnlo_pythia8
#
#  HPlusCharmGENVal_4FS_MuRFScaleDynX0p25_PSScaleDynX0p25_M125_TuneCP5_13TeV_amcatnlo_pythia8
#  HPlusCharmGENVal_4FS_MuRFScaleDynX0p50_PSScaleDynX0p50_M125_TuneCP5_13TeV_amcatnlo_pythia8
#  HPlusCharmGENVal_4FS_MuRFScaleDynX0p50_PSScaleDynX1p00_M125_TuneCP5_13TeV_amcatnlo_pythia8
#  HPlusCharmGENVal_4FS_MuRFScaleDynX1p00_PSScaleDynX1p00_M125_TuneCP5_13TeV_amcatnlo_pythia8
#  HPlusCharmGENVal_4FS_MuRFScaleDynX1p50_PSScaleDynX1p50_M125_TuneCP5_13TeV_amcatnlo_pythia8
#  HPlusCharmGENVal_4FS_MuRFScaleDynX2p00_PSScaleDynX2p00_M125_TuneCP5_13TeV_amcatnlo_pythia8
#  HPlusCharmGENVal_4FS_MuRFScaleFixedV01_PSScaleDynX0p50_M125_TuneCP5_13TeV_amcatnlo_pythia8
#  HPlusCharmGENVal_4FS_MuRFScaleFixedV01_PSScaleDynX1p00_M125_TuneCP5_13TeV_amcatnlo_pythia8

#  HPlusCharmGENVal_4FS_MuRFScaleDynX0p12_PSScaleDynX0p12_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
#  HPlusCharmGENVal_4FS_MuRFScaleDynX0p25_PSScaleDynX0p25_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusCharmGENVal_4FS_MuRFScaleDynX0p50_PSScaleDynX0p50_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusCharmGENVal_4FS_MuRFScaleDynX0p50_PSScaleDynX1p00_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusCharmGENVal_4FS_MuRFScaleDynX1p00_PSScaleDynX1p00_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusCharmGENVal_4FS_MuRFScaleDynX1p50_PSScaleDynX1p50_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusCharmGENVal_4FS_MuRFScaleDynX2p00_PSScaleDynX2p00_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusCharmGENVal_4FS_MuRFScaleFixedV01_PSScaleDynX0p50_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusCharmGENVal_4FS_MuRFScaleFixedV01_PSScaleDynX1p00_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
)

if [ ! -z "${CMSSW_BASE}" ]; then
  printf "%s\n" "Environment variable CMSSW_BASE already defined, will run \"eval \`scram unsetenv -sh\`\" (as required to use genproductions)"
  eval `scram unsetenv -sh`
fi

if [ -z "${CMS_PATH}" ]; then
  printf "%s\n" "Environment variable CMS_PATH not defined, will source cmsset_default.sh"
  printf "%s\n" "> source ${VO_CMS_SW_DIR}/cmsset_default.sh"
  export VO_CMS_SW_DIR=/cvmfs/cms.cern.ch/
  source "${VO_CMS_SW_DIR}"/cmsset_default.sh
fi

if ! [ -z "${UFO_FILEPATH}" ]; then
  if [ ! -f "${UFO_FILEPATH}" ]; then
    printf "%s\n" ">> missing UFO file: ${UFO_FILEPATH}"
    scp "${USER_CERN}"@lxplus.cern.ch:/afs/cern.ch/work/m/missirol/public/for_psiuzh/phys/loop_sm_MSbar_yb_yc.tar.gz "${UFO_FILEPATH}"
  fi
fi

createGridpack(){
  date

  if [ $# -ne 1 ]; then
    printf "%s\n" "ERROR: invalid list of command-line arguments (must be 1, the sample's name): $*"
    exit 1
  fi

  SAMPLE_NAME="${1}"

  GENPROD_DIR="${INI_DIR}"/genproductions_"${SAMPLE_NAME}"

  if [ -d "${GENPROD_DIR}" ]; then
    printf "%s\n" "ERROR: target directory for genproductions already exists: ${GENPROD_DIR}"
    exit 1
  fi

  git clone https://github.com/missirol/genproductions.git -o "${GENPROD_FORK}" -b "${GENPROD_BRANCH}" $(basename "${GENPROD_DIR}")

  if [ ! -d "${GENPROD_DIR}"/bin/MadGraph5_aMCatNLO/cards/production/2017/13TeV/${SAMPLE_NAME} ]; then
    if [ -d "${INI_DIR}"/prod/cards/"${SAMPLE_NAME}" ]; then
      cp -r "${INI_DIR}"/prod/cards/"${SAMPLE_NAME}" "${GENPROD_DIR}"/bin/MadGraph5_aMCatNLO/cards/production/2017/13TeV
    else
      printf "%s\n" ">> missing directory: ${INI_DIR}/prod/cards/${SAMPLE_NAME}"
      exit 1
    fi
  fi

  if ! [ -z "${UFO_FILEPATH}" ]; then
    sed -i "s|wget --no-check-certificate https://cms-project-generators.web.cern.ch/cms-project-generators/|cp ${INI_DIR}/\$\{model\} |g" \
      "${GENPROD_DIR}"/bin/MadGraph5_aMCatNLO/gridpack_generation.sh
  fi

  cd "${GENPROD_DIR}"/bin/MadGraph5_aMCatNLO
  ./gridpack_generation.sh "${SAMPLE_NAME}" cards/production/2017/13TeV/"${SAMPLE_NAME}" "local" "ALL" slc7_amd64_gcc820
  cd "${INI_DIR}"

  unset SAMPLE_NAME GENPROD_DIR
  date
}

for sample_i in "${SAMPLENAMES[@]}"; do

  if [ "X${RUN_SAMPLES_IN_PARALLEL}" = "Xtrue" ]; then
    createGridpack "${sample_i}" &> gridpack_"${sample_i}".log &
    sleep 1
  else
    createGridpack "${sample_i}"
  fi
done
unset sample_i

unset INI_DIR UFO_FILEPATH GENPROD_FORK GENPROD_BRANCH RUN_SAMPLES_IN_PARALLEL SAMPLENAMES
