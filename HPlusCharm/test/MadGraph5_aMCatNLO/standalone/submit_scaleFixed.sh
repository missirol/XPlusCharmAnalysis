#!/bin/bash -e

DryRun=false
if [ $# -eq 1 ]; then
  OUTTAG="${1}"
elif [ $# -eq 2 ]; then
  OUTTAG="${1}"
  ([ x"${2}" != x"-d" ] && [ x"${2}" != x"--dryrun" ])|| DryRun=true
else
  printf "%s\n" "> ./submit_scaleFixed.sh [OUTDIR] [-d/--dryrun]"
  exit 1
fi

mkdir -p /work/${USER}/test/.slurm

fsNames=(
  yc3FS
  yc4FS
  yb4FS
  yb5FS
)

muRFscales=(
  10 20 30 40 50 60
  70 80 90 100 110 120
  130 140 150 160
)

for fsName_i in "${fsNames[@]}"; do
  for muRFscale_i in  "${muRFscales[@]}"; do
    OUTDIR="${OUTTAG}"/"${fsName_i}"_muRF_"${muRFscale_i}"
    [ $(ls "${OUTDIR}"/output_*/Events/run_01/summary.txt 2> /dev/null | wc -l) -eq 0 ] || continue
    printf "%s %s %s" "${OUTDIR}" "${fsName_i}" "${muRFscale_i}"
    if [ x"${DryRun}" = x"true" ]; then
      printf "\n"
    else
      printf "%s" ": "
      rm -rf "${OUTDIR}" && sbatch --array=1 ./run_scaleFixed.sh "${OUTDIR}" "${fsName_i}" "${muRFscale_i}"
    fi
  done
done
