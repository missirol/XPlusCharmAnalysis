#!/bin/bash

set -e

if [ ! -d ${JMEANA_BASE} ]; then
  printf "%s\n" "environment variable JMEANA_BASE does not contain a valid directory: JMEANA_BASE=${JMEANA_BASE}"
  exit 1
fi

tar_output=0
while [[ $# -gt 0 ]]; do
  case "$1" in
    --tar) tar_output=1; shift;;
  esac
done

inpdir=.
outdir=tmptmptmp

samples=(
# Phase2HLTTDR_QCD_Pt_15to3000_Flat_14TeV_NoPU
# Phase2HLTTDR_QCD_Pt_15to3000_Flat_14TeV_PU200
# Phase2HLTTDR_VBF_HToInvisible_14TeV_NoPU
# Phase2HLTTDR_VBF_HToInvisible_14TeV_PU200
)

exts=(
  pdf
  png
  root
)

outdirbase=${outdir%%/*}

if [ ${tar_output} -gt 0 ] && [ -f ${outdirbase}.tar.gz ]; then
  printf "%s\n" ">> target output file already exists: ${outdirbase}.tar.gz"
  exit 1
fi

if [ -d ${outdirbase} ]; then
  printf "%s\n" ">> target output directory already exists: ${outdirbase}"
  exit 1
fi

#for sample in "${samples[@]}"; do
#
#  outd_i=${outdir}/${sample}

  ./jmePlots.py -k jme_compare \
    -o ${outdir}/YC0 -l 'H+c [ "A" component ]' -e ${exts[*]} -i \
    ${inpdir}/histos_HPlusCharm-GEN.root:'Full ME + A-rewgt':1:1:20 \
    ${inpdir}/histos_HPlusCharm-GEN_YC0.root:'A-only MC':2:1:24

  ./jmePlots.py -k jme_compare \
    -o ${outdir}/YC1 -l 'H+c [ "B" component ]' -e ${exts[*]} -i \
    ${inpdir}/histos_HPlusCharm-GEN.root:'Full ME + B-rewgt':1:1:20 \
    ${inpdir}/histos_HPlusCharm-GEN_YC1.root:'B-only MC':801:1:24

  ./jmePlots.py -k jme_compare \
    -o ${outdir}/YC2 -l 'H+c [ "C" component ]' -e ${exts[*]} -i \
    ${inpdir}/histos_HPlusCharm-GEN.root:'Full ME + C-rewgt':1:1:20 \
    ${inpdir}/histos_HPlusCharm-GEN_YC2.root:'C-only MC':4:1:24

#  unset outd_i
#done
#unset sample

if [ ${tar_output} -gt 0 ] && [ -d ${outdirbase} ]; then
  tar cfz ${outdirbase}.tar.gz ${outdirbase}
  rm -rf ${outdirbase}
fi

unset inpdir outdir samples exts outdirbase tar_output
