#!/bin/bash

set -e

EXE="run.py -i ../../../../../HPlusCharm_HToGG_M125_TuneCP5_13TeV_madgraphMLM_pythia8/job_*/NANOAOD.root -p AnalysisDriverHggPlusCharm"

${EXE} --output-mode recreate -o output_HggPlusCharm.root
${EXE} --output-mode recreate -o output_HggPlusCharm_S0.root --opt weight=S0
${EXE} --output-mode recreate -o output_HggPlusCharm_S1.root --opt weight=S1
${EXE} --output-mode recreate -o output_HggPlusCharm_S2.root --opt weight=S2

unset EXE
