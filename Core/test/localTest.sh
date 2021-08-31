#!/bin/bash

set -e

if ! [ -f nanoAOD_testFile.root ]; then
  xrdcp root://cms-xrd-global.cern.ch/$(dasgoclient --query="file dataset=/SingleMuon/Run2016D-Nano1June2019-v1/NANOAOD" -limit 1) nanoAOD_testFile.root
fi

exes=(
 analysisDriverBase_t
 treeReader1_t
 treeReader2_t
# treeReaderFast_t
)

for testBin in "${exes[@]}"; do
  echo ${CMSSW_BASE}/test/${SCRAM_ARCH}/${testBin}
  for exeNum in {1..3}; do
    ${CMSSW_BASE}/test/${SCRAM_ARCH}/${testBin} -1 nanoAOD_testFile.root
  done
  unset -v exeNum
done
unset -v testBin exes
