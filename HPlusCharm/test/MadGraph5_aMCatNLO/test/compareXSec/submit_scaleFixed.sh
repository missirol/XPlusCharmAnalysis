#!/bin/bash -e

OUTTAG=tmpout_scaleFixed

muRFscales=(
  10
  20
  30
  40
  50
  60
  70
  80
  90
 100
 110
 120
 130
 140
 150
 160
)

for fsName_i in yc3FS yc4FS yb4FS yb5FS; do
  for muRFscale_i in  "${muRFscales[@]}"; do
    OUTDIR="${OUTTAG}"/"${fsName_i}"_muRF_"${muRFscale_i}"
    [ $(ls "${OUTDIR}"/output_*/Events/run_01/summary.txt 2> /dev/null | wc -l) -eq 0 ] || continue
    rm -rf "${OUTDIR}"
    echo sbatch --array=1 ./run_scaleFixed.sh "${OUTDIR}" "${fsName_i}" "${muRFscale_i}"
  done
done
