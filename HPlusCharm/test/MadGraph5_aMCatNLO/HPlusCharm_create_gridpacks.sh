#!/bin/bash -e

INI_DIR=$(dirname $(readlink -e "${BASH_SOURCE[0]}"))

UFO_FILEPATH="${INI_DIR}"/loop_sm_MSbar_yb_yc.tar.gz

GENPROD_DIR="${INI_DIR}"/genproductions

SAMPLENAMES=(
#  HPlusCharm_3FS_M125_13TeV_amcatnlo_pythia8
#  HPlusCharm_4FS_M125_13TeV_amcatnlo_pythia8
#
#  HPlusBottom_4FS_M125_13TeV_amcatnlo_pythia8
#  HPlusBottom_5FS_M125_13TeV_amcatnlo_pythia8
#
#  HPlusCharm_4FS_NoGenCuts_M125_13TeV_amcatnlo_pythia8
#
#  HPlusCharm_3FS_DynScaleEtOver4_M125_13TeV_amcatnlo_pythia8
#  HPlusCharm_4FS_DynScaleEtOver4_M125_13TeV_amcatnloFXFX_pythia8

  HPlusCharm_3FS_M125_13TeV_amcatnlo_pythia8
  HPlusCharm_4FS_M125_13TeV_amcatnloFXFX_pythia8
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

if [ ! -d "${GENPROD_DIR}" ]; then
  date
  git clone https://github.com/missirol/genproductions.git $(basename "${GENPROD_DIR}") -o missirol -b devel_3FS
fi

for sample_i in "${SAMPLENAMES[@]}"; do
  date

  if [ ! -d "${GENPROD_DIR}"/bin/MadGraph5_aMCatNLO/cards/production/2017/13TeV/${sample_i} ]; then
    if [ -d "${INI_DIR}"/prod/cards/"${sample_i}" ]; then
      cp -r "${INI_DIR}"/prod/cards/"${sample_i}" "${GENPROD_DIR}"/bin/MadGraph5_aMCatNLO/cards/production/2017/13TeV
    else
      printf "%s\n" ">> missing directory: ${INI_DIR}/prod/cards/${sample_i}"
      exit 1
    fi
  fi

  if ! [ -z "${UFO_FILEPATH}" ]; then
    sed -i "s|wget --no-check-certificate https://cms-project-generators.web.cern.ch/cms-project-generators/|cp ${INI_DIR}/\$\{model\} |g" \
      "${GENPROD_DIR}"/bin/MadGraph5_aMCatNLO/gridpack_generation.sh
  fi

  cd "${GENPROD_DIR}"/bin/MadGraph5_aMCatNLO
  ./gridpack_generation.sh "${sample_i}" cards/production/2017/13TeV/"${sample_i}" "local" "ALL" slc7_amd64_gcc820
  cd "${INI_DIR}"
done
unset sample_i

date

unset INI_DIR UFO_FILEPATH GENPROD_DIR SAMPLENAMES
