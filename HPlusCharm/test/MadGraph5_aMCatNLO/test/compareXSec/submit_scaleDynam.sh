#!/bin/bash -e

OUTTAG=tmpout_scaleDynam

dynscales=(
 -1
  1
  2
  3
  4
)

dynscalefacs=(
  0.25
  0.50
  0.75
  1.00
  1.25
  1.50
  1.75
  2.00
)

for fsName_i in yc3FS yc4FS yb4FS yb5FS; do
  for dynscale_i in "${dynscales[@]}"; do
    for dynscalefac_i in "${dynscalefacs[@]}"; do
      OUTDIR="${OUTTAG}"/"${fsName_i}"_dyn"${dynscale_i}"_fac"${dynscalefac_i}"
      [ $(ls "${OUTDIR}"/output_*/Events/run_01/summary.txt 2> /dev/null | wc -l) -eq 0 ] || continue
      rm -rf "${OUTDIR}"
      sbatch --array=1 ./run_scaleDynam.sh "${OUTDIR}" "${fsName_i}" "${dynscale_i}" "${dynscalefac_i}"
    done
  done
done
