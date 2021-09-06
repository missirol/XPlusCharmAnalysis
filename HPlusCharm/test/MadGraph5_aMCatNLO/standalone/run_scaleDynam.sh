#!/bin/bash -e
#SBATCH -p standard
#SBATCH --account=t3
#SBATCH --job-name=mg5_scaleDynam
#SBATCH --mem=4G
#SBATCH --time 10:00:00
#SBATCH --nodes=1
#SBATCH --cpus-per-task=8
#SBATCH -o /work/%u/test/.slurm/%x_%A_%a.out
#SBATCH -e /work/%u/test/.slurm/%x_%A_%a.err

if [ -z ${SLURM_ARRAY_TASK_ID} ]; then
  exit 1;
fi

# define SLURM_JOB_NAME and SLURM_ARRAY_JOB_ID, if they are not defined already (e.g. if script is executed locally)
[ ! -z ${SLURM_JOB_NAME} ] || SLURM_JOB_NAME=mg5_scaleDynam
[ ! -z ${SLURM_ARRAY_JOB_ID} ] || SLURM_ARRAY_JOB_ID=local$(date +%y%m%d%H%M%S)

if [ $# -ne 4 ]; then
  printf "%s\n" ">> invalid number of cmd-line arguments ($# != 4), must be [OUT_DIR] [FS_NAME] [DYN SCALE CHOICE] [DYN SCALE XFAC]"
  exit 1
fi

OUT_DIR=$1
FS_NAME=$2
DYN_SCALE=$3
DYN_SCALE_XFAC=$4

echo "------------------------------------------------------------"
echo "[`date`] Job started"
echo "------------------------------------------------------------"
DATE_START=`date +%s`

echo HOSTNAME: ${HOSTNAME}
echo HOME: ${HOME}
echo USER: ${USER}
echo SLURM_JOB_NAME: ${SLURM_JOB_NAME}
echo SLURM_JOB_ID: ${SLURM_JOB_ID}
echo SLURM_ARRAY_JOB_ID: ${SLURM_ARRAY_JOB_ID}
echo SLURM_ARRAY_TASK_ID: ${SLURM_ARRAY_TASK_ID}

# output directory
#if [ -d ${OUT_DIR} ]; then
#  printf "%s\n" ">> target output directory already exists: ${OUT_DIR}"
#  exit 1
#fi

# path to text file with patch for MG5 source code
# ref: https://answers.launchpad.net/mg5amcnlo/+question/678621
PATCHFILE_MG5=${PWD}/cards/mg5_"${FS_NAME}".patch

if [ ! -f ${PATCHFILE_MG5} ]; then
  printf "%s\n" ">> required input file does not exist: ${PATCHFILE_MG5}"
  exit 1
fi

# path to text file with patch for loop_sm_MSbar_yb UFO
# to use MSbar scheme for the charm Yukawa coupling
PATCHFILE_UFO=${PWD}/cards/loop_sm_MSbar_yb_yc.patch

if [ ! -f ${PATCHFILE_UFO} ]; then
  printf "%s\n" ">> required input file does not exist: ${PATCHFILE_UFO}"
  exit 1
fi

# path to text file with MG5 restriction card
RESTRICTCARDFILE=${PWD}/cards/restrict_"${FS_NAME}".dat

if [ ! -f ${RESTRICTCARDFILE} ]; then
  printf "%s\n" ">> required input file does not exist: ${RESTRICTCARDFILE}"
  exit 1
fi

# path to text file with MG5 process definition
PROCCARDFILE=${PWD}/cards/proc_card_"${FS_NAME}"_scaleDynam.txt

if [ ! -f ${PROCCARDFILE} ]; then
  printf "%s\n" ">> required input file does not exist: ${PROCCARDFILE}"
#  printf "%s\n" ">> invalid value for \"Flavour Scheme\" name (must 3FS or 4FS): ${FS_NAME}"
  exit 1
fi

#export LHAPDF_DATA_PATH=/cvmfs/sft.cern.ch/lcg/external/lhapdfsets/current
#[ -d ${LHAPDF_DATA_PATH} ] || unset LHAPDF_DATA_PATH
if [ -z ${LHAPDF_DATA_PATH} ]; then
  printf "%s\n" "Environment variable \"LHAPDF_DATA_PATH\" is not defined. Job will be stopped." 1>&2
  exit 1
elif [ ! -d ${LHAPDF_DATA_PATH} ]; then
  printf "%s\n" ">> required input directory does not exist: ${LHAPDF_DATA_PATH}"
  exit 1
fi

mkdir -p ${OUT_DIR}
OUT_DIR=$(readlink -e "${OUT_DIR}")
cd ${OUT_DIR}

# download and untar MG5
MG5_DIR=${OUT_DIR}/MG5_aMC_v2_6_5

if [ ! -d ${MG5_DIR} ]; then

  printf "%s\n" ">> setting up MadGraph: ${MG5_DIR}"
  [ -f MG5_aMC_v2.6.5.tar.gz ] || (wget https://cms-project-generators.web.cern.ch/cms-project-generators/MG5_aMC_v2.6.5.tar.gz)
  tar xzf MG5_aMC_v2.6.5.tar.gz
  rm -f MG5_aMC_v2.6.5.tar.gz

  # optional: modify default text editor used when running MG5 in interactive mode
  echo "text_editor = emacs -nw" >> ${MG5_DIR}/input/mg5_configuration.txt
  echo "automatic_html_opening = False" >> ${MG5_DIR}/input/mg5_configuration.txt
  echo "run_mode = 2" >> ${MG5_DIR}/input/mg5_configuration.txt
  echo "nb_core = 8" >> ${MG5_DIR}/input/mg5_configuration.txt
  LHAPDFCONFIG=`echo "$LHAPDF_DATA_PATH/../../bin/lhapdf-config"`
  LHAPDFINCLUDES=`$LHAPDFCONFIG --incdir`
  LHAPDFLIBS=`$LHAPDFCONFIG --libdir`
  export BOOSTINCLUDES=`scram tool tag boost INCLUDE`
  echo "set auto_update 0" > ${MG5_DIR}/input/mg5_configuration.txt
  echo "set automatic_html_opening False" >> ${MG5_DIR}/input/mg5_configuration.txt
  echo "set lhapdf $LHAPDFCONFIG" >> ${MG5_DIR}/input/mg5_configuration.txt

  if [ ! -d ${MG5_DIR}/models/loop_sm_MSbar_yb_yc ]; then
    # download, untar and rename UFO model (and clean up some unnecessary files)
    wget https://cms-project-generators.web.cern.ch/cms-project-generators/loop_sm_MSbar_yb.tar -O loop_sm_MSbar_yb_yc.tar
    tar xvf loop_sm_MSbar_yb_yc.tar
    mv loop_sm_MSbar_yb loop_sm_MSbar_yb_yc
    rm -f loop_sm_MSbar_yb_yc/*{~,.pyo}

    pushd loop_sm_MSbar_yb_yc
    cat "${PATCHFILE_UFO}" | patch -p1
    popd

    # added restriction cards with non-null ymc value
    cp "${RESTRICTCARDFILE}" loop_sm_MSbar_yb_yc

    # move the model in MG5 and remove tarball
    mv loop_sm_MSbar_yb_yc ${MG5_DIR}/models
    rm -f loop_sm_MSbar_yb_yc.tar
  fi

  # apply patch to MG5 source code
  pushd "${MG5_DIR}"
  cat "${PATCHFILE_MG5}" | patch -p1

  git clone https://github.com/missirol/genproductions.git -o missirol -b devel_3FS
  cat genproductions/bin/MadGraph5_aMCatNLO/patches/*.patch | patch -p1
  rm -rf genproductions
  popd
fi

TMPPROCCARDFILE=proc_card.txt

cp -pr "${PROCCARDFILE}" "${TMPPROCCARDFILE}"

sed -i "s|__DYN_SCALE__|${DYN_SCALE}|g" "${TMPPROCCARDFILE}"
sed -i "s|__DYN_SCALE_XFAC__|${DYN_SCALE_XFAC}|g" "${TMPPROCCARDFILE}"

# uncomment the line below to run MG5
"${MG5_DIR}"/bin/mg5_aMC "${TMPPROCCARDFILE}"

echo "------------------------------------------------------------"
echo "[`date`] Job completed successfully"
DATE_END=`date +%s`
runtime=$((DATE_END-DATE_START))
echo "[`date`] Elapsed time: ${runtime} sec"
echo "------------------------------------------------------------"
