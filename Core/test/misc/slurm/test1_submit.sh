#!/bin/bash -e

mkdir -p /work/${USER}/test/.slurm
mkdir -p /work/${USER}/test/.voms
export X509_USER_PROXY=/work/${USER}/test/.voms/x509up_u${UID}
[ -f ${X509_USER_PROXY} ] || voms-proxy-init -voms cms -rfc -valid 168:00

sbatch --array=1-10 test1_job.sh some cmd-line args
