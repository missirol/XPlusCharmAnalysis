#!/bin/bash -e

INI_DIR=$(dirname $(readlink -e "${BASH_SOURCE[0]}"))

UFO_FILENAME=loop_sm_MSbar_yb_yc.tar.gz
UFO_FILEPATH="${INI_DIR}"/"${UFO_FILENAME}"

RUN_IN_PARALLEL=true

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

if [ ! -f "${UFO_FILEPATH}" ]; then
  printf "%s\n" ">> missing UFO file: ${UFO_FILEPATH}"
  wget https://missirol.web.cern.ch/missirol/phys/higgsPlusCharm/220310/models/"${UFO_FILENAME}" -O "${UFO_FILEPATH}"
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

  git clone https://github.com/"${GENPROD_FORK}"/genproductions.git -o "${GENPROD_FORK}" -b "${GENPROD_BRANCH}" $(basename "${GENPROD_DIR}")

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

  # routine to add the Higgs decay to ZZ and to 4l
  if [ "X${isHToZZTo4L}" = "Xtrue" ]; then

    echo '========================================'
    echo '           patching gridpack            '

    rm -rf .tmp_"${SAMPLE_NAME}"
    mkdir .tmp_"${SAMPLE_NAME}"
    cd .tmp_"${SAMPLE_NAME}"

    # copying the just created gridpack and patching it by adding JHUGen executable and decay card
    cp -p "${GENPROD_DIR}"/bin/MadGraph5_aMCatNLO/"${SAMPLE_NAME}"*.tar.xz .

    if [ $(ls "${SAMPLE_NAME}"*.tar.xz 2> /dev/null | wc -l) -ne 1 ]; then
      printf "\n%s\n" "ERROR -- ${SAMPLE_NAME}*.tar.xz did not return exactly one match:\n"$(ls "${SAMPLE_NAME}"*.tar.xz)
      exit 1
    fi

    gpBasename=$(ls "${SAMPLE_NAME}"*.tar.xz)

    tar xf "${gpBasename}"
    rm "${gpBasename}"
    cp -p runcmsgrid.sh original_runcmsgrid.sh
    wget https://missirol.web.cern.ch/missirol/phys/higgsPlusCharm/220310/JHUGen/JHUGen.input -O InputCards/JHUGen.input
    wget https://missirol.web.cern.ch/missirol/phys/higgsPlusCharm/220310/JHUGen/JHUGen -O JHUGen
    chmod a+x JHUGen

    # inserting the JHUGen step in the script used to create LHE events from the gridpack
    sed -i -e 's/exit 0/echo "Doing JHUGen decay" \nmv cmsgrid_final.lhe undecayed.lhe \n.\/JHUGen $(cat InputCards\/JHUGen.input) ReadLHE=undecayed.lhe DataFile=cmsgrid_final.lhe Seed=${rnum} \nexit 0/' runcmsgrid.sh

    echo '         creating new tarball           '
    echo '========================================'

    # recompressing
    cd ..
    tar -C .tmp_"${SAMPLE_NAME}" -cJf "${gpBasename}" .
    rm -rf .tmp_"${SAMPLE_NAME}"
    mv "${gpBasename}" "${GENPROD_DIR}"/bin/MadGraph5_aMCatNLO/
    echo "JHU Gridpack completed: ${GENPROD_DIR}/${gpBasename}"
  fi

  unset SAMPLE_NAME GENPROD_DIR
  date
}

createGridpacks(){

  for sample_i in "${SAMPLENAMES[@]}"; do

    if [[ "${sample_i}" == *"HToZZTo4L"* ]]; then
      isHToZZTo4L=true
    else
      isHToZZTo4L=false
    fi

    echo ">>> ${sample_i} isHToZZTo4L=${isHToZZTo4L}"

    if [ "X${RUN_IN_PARALLEL}" = "Xtrue" ]; then
      createGridpack "${sample_i}" &> gridpack_"${sample_i}".log &
      sleep 1
    else
      createGridpack "${sample_i}"
    fi

    unset isHToZZTo4L
  done
  unset sample_i
}

GENPROD_FORK=missirol
GENPROD_BRANCH=devel_3FS
SAMPLENAMES=(
  HPlusCharm_3FS_MuRFScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8
  HPlusCharm_3FS_MuRFScaleDynX0p50_HToZZTo4L_M125_TuneCP5_13TeV_amcatnlo_JHUGenV7011_pythia8
  HPlusCharm_4FS_MuRFScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusCharm_4FS_MuRFScaleDynX0p50_HToZZTo4L_M125_TuneCP5_13TeV_amcatnloFXFX_JHUGenV7011_pythia8
)
createGridpacks

GENPROD_FORK=missirol
GENPROD_BRANCH=devel_3FS_GENVal
SAMPLENAMES=(
  HPlusCharm_4FS_MuRFScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8
  HPlusCharm_4FS_MuRFScaleDynX0p50_HToZZTo4L_M125_TuneCP5_13TeV_amcatnlo_JHUGenV7011_pythia8
)
createGridpacks

GENPROD_FORK=missirol
GENPROD_BRANCH=devel_3FS
SAMPLENAMES=(
  HPlusBottom_4FS_MuRFScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8
  HPlusBottom_4FS_MuRFScaleDynX0p50_HToZZTo4L_M125_TuneCP5_13TeV_amcatnlo_JHUGenV7011_pythia8
  HPlusBottom_5FS_MuRFScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8
  HPlusBottom_5FS_MuRFScaleDynX0p50_HToZZTo4L_M125_TuneCP5_13TeV_amcatnlo_JHUGenV7011_pythia8
  HPlusBottom_5FS_MuRFScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8
  HPlusBottom_5FS_MuRFScaleDynX0p50_HToZZTo4L_M125_TuneCP5_13TeV_amcatnloFXFX_JHUGenV7011_pythia8
)
createGridpacks

if [ "X${RUN_IN_PARALLEL}" = "Xtrue" ]; then
  jobs && wait
fi

rm -f "${UFO_FILEPATH}"

unset INI_DIR UFO_FILENAME UFO_FILEPATH RUN_IN_PARALLEL
unset GENPROD_FORK GENPROD_BRANCH SAMPLENAMES
