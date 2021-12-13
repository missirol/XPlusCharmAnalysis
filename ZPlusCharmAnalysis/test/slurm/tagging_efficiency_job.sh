#!/bin/bash -e
#SBATCH -p standard,long
#SBATCH --account=t3
#SBATCH --job-name=ZPlusCharm
#SBATCH --mem=2G
#SBATCH --time 02:00:00
#SBATCH --nodes=1
#SBATCH --ntasks-per-node=1
#SBATCH -o /work/%u/test/.slurm/%x_%A_%a.out
#SBATCH -e /work/%u/test/.slurm/%x_%A_%a.err

echo "------------------------------------------------------------"
echo "[`date`] Job started"
echo "------------------------------------------------------------"
DATE_START=`date +%s`

echo HOSTNAME: ${HOSTNAME}
echo HOME: ${HOME}
echo USER: ${USER}

if [ -z ${SLURM_ARRAY_TASK_ID} ]; then
  printf "%s\n" "Environment variable \"SLURM_ARRAY_TASK_ID\" is not defined. Job will be stopped." 1>&2
  exit 1
fi

# define SLURM_JOB_NAME and SLURM_ARRAY_JOB_ID, if they are not defined already (e.g. if script is executed locally)
[ ! -z ${SLURM_JOB_NAME} ] || SLURM_JOB_NAME=test1_job
[ ! -z ${SLURM_ARRAY_JOB_ID} ] || SLURM_ARRAY_JOB_ID=local$(date +%y%m%d%H%M%S)

echo SLURM_JOB_NAME: ${SLURM_JOB_NAME}
echo SLURM_JOB_ID: ${SLURM_JOB_ID}
echo SLURM_ARRAY_JOB_ID: ${SLURM_ARRAY_JOB_ID}
echo SLURM_ARRAY_TASK_ID: ${SLURM_ARRAY_TASK_ID}

if [ ! -f ${X509_USER_PROXY} ]; then
  printf "%s\n" "Authentication failed, invalid path to grid-certificate proxy: ${X509_USER_PROXY}" 1>&2
  exit 1
fi

echo X509_USER_PROXY: ${X509_USER_PROXY}
echo CMD-LINE ARGS: $@

#OUTPUT_DIR=/pnfs/psi.ch/cms/trivcat/store/user/${USER}/test/tmp_slurm/test1_$(date +%y%m%d%H%M%S)_out${SLURM_ARRAY_TASK_ID}
# temporary change for output_dir
OUTPUT_DIR=/work/${USER}/slurm_output/$1_slurm_output/$1_$(date +%y%m%d%H%M%S)_out${SLURM_ARRAY_TASK_ID}/
echo OUTPUT_DIR: ${OUTPUT_DIR}

[ ! -f ${OUTPUT_DIR}/flag.done ] || exit 0

# local /scratch dir to be used by the job ### changed to work
export TMPDIR=/scratch/${USER}/slurm_${SLURM_ARRAY_JOB_ID}_${SLURM_JOB_ID}_${SLURM_ARRAY_TASK_ID}/
echo TMPDIR: ${TMPDIR}
mkdir -p ${TMPDIR}

# the job is running here
python3 run_tagging_efficiency_job.py ${TMPDIR} $1 ${SLURM_ARRAY_TASK_ID}
#sleep 180
#touch ${TMPDIR}/out.txt
touch ${TMPDIR}/flag.done

#if [ ! -d ${OUTPUT_DIR} ]; then
#  (
#    (! command -v scram &> /dev/null) || eval `scram unsetenv -sh`
#    gfal-mkdir -p root://t3dcachedb.psi.ch:1094/${OUTPUT_DIR}
#    sleep 5
#  )
#fi

## replacement if output_dir is in work
if [ ! -d ${OUTPUT_DIR} ] 
then
    mkdir -p ${OUTPUT_DIR}
    sleep 5
fi

echo "------------------------------------------------------------"
echo "[`date`] Job completed successfully"
DATE_END=`date +%s`
runtime=$((DATE_END-DATE_START))
echo "[`date`] Elapsed time: ${runtime} sec"
echo "------------------------------------------------------------"

for tmpf in /work/${USER}/test/.slurm/${SLURM_JOB_NAME}_${SLURM_ARRAY_JOB_ID}_${SLURM_ARRAY_TASK_ID}.{err,out}; do
  [ -f ${tmpf} ] || continue # stdout/err outputs not produced if running locally
  #xrdcp -f -N ${tmpf} root://t3dcachedb.psi.ch:1094//${OUTPUT_DIR}
  cp -r ${tmpf} ${OUTPUT_DIR}
  printf "%s\n" "> output file copied: ${tmpf} -> ${OUTPUT_DIR}"
done

for tmpf in ${TMPDIR}/*.* ${TMPDIR}/flag.done; do
  #xrdcp -f -N ${tmpf} root://t3dcachedb.psi.ch:1094//${OUTPUT_DIR}
  cp -r ${tmpf} ${OUTPUT_DIR}
  printf "%s\n" "> output file copied: ${tmpf} -> ${OUTPUT_DIR}"
done

# removal of temporary working dir when job is completed
rm -rf ${TMPDIR}

