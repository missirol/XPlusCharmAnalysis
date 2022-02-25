#!/bin/bash -e

DryRun=false
if [ $# -eq 1 ]; then
  OUTTAG="${1}"
elif [ $# -eq 2 ]; then
  OUTTAG="${1}"
  ([ x"${2}" != x"-d" ] && [ x"${2}" != x"--dryrun" ]) || DryRun=true
else
  printf "%s\n" "> ./submit_scaleDynam.sh [OUTDIR] [-d/--dryrun]"
  exit 1
fi

mkdir -p /work/${USER}/test/.slurm

fsNames=(
#  yc3FS
  yc4FS
#  yb4FS
#  yb5FS
)

dynscales=(
 -1
#  1
#  2
#  3
)

dynscalefacs=(
#  0.25
  0.50
#  0.75
#  1.00
#  1.25
#  1.50
#  1.75
#  2.00
)

for fsName_i in "${fsNames[@]}"; do
  for dynscale_i in "${dynscales[@]}"; do
    for dynscalefac_i in "${dynscalefacs[@]}"; do
      OUTDIR="${OUTTAG}"/"${fsName_i}"_dyn"${dynscale_i}"_fac"${dynscalefac_i}"
      [ $(ls "${OUTDIR}"/output_*/Events/run_01/summary.txt 2> /dev/null | wc -l) -eq 0 ] || continue
      printf "%s %s %s %s" "${OUTDIR}" "${fsName_i}" "${dynscale_i}" "${dynscalefac_i}"
      if [ x"${DryRun}" = x"true" ]; then
        printf "\n"
      else
        printf "%s" ": "
        rm -rf "${OUTDIR}" && sbatch --array=1 ./run_scaleDynam.sh "${OUTDIR}" "${fsName_i}" "${dynscale_i}" "${dynscalefac_i}"
      fi
    done
  done
done
