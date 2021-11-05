#!/bin/bash -e

mkdir -p /work/${USER}/test/.slurm
mkdir -p /work/${USER}/test/.voms
export X509_USER_PROXY=/work/${USER}/test/.voms/x509up_u${UID}
[ -f ${X509_USER_PROXY} ] || voms-proxy-init -voms cms -rfc -valid 168:00

### DATA ###
#echo "RUN2016B"
#sbatch --array=1-81 test1_job.sh RUN2016B
#echo "RUN2016C"
#sbatch --array=1-28 test1_job.sh RUN2016C
#echo "RUN2016D"
#sbatch --array=1-67 test1_job.sh RUN2016D
#echo "RUN2016E"
#sbatch --array=1-49 test1_job.sh RUN2016E
#echo "RUN2016F"
#sbatch --array=1-39 test1_job.sh RUN2016F
#echo "RUN2016G"
#sbatch --array=1-82 test1_job.sh RUN2016G
#echo "RUN2016H"
#sbatch --array=1-85 test1_job.sh RUN2016H

### MC ###
echo "DYToLL_0J_13TeV-amcatnloFXFX-pythia8"
sbatch --array=1-41 test1_job.sh DYToLL_0J_13TeV-amcatnloFXFX-pythia8
echo "DYToLL_1J_13TeV-amcatnloFXFX-pythia8"
sbatch --array=1-49 test1_job.sh DYToLL_1J_13TeV-amcatnloFXFX-pythia8
echo "DYToLL_2J_13TeV-amcatnloFXFX-pythia8"
sbatch --array=1-34 test1_job.sh DYToLL_2J_13TeV-amcatnloFXFX-pythia8
echo "DYJetsToLL_M-50_TuneCUETP8M1_13TeV-madgraphMLM-pythia8"
sbatch --array=1-33 test1_job.sh DYJetsToLL_M-50_TuneCUETP8M1_13TeV-madgraphMLM-pythia8
echo "DY01234jets_13TeV-sherpa"
sbatch --array=1-132 test1_job.sh DY01234jets_13TeV-sherpa
echo "TTJets_Dilept_TuneCUETP8M2T4_13TeV-amcatnloFXFX-pythia8"
sbatch --array=1-30 test1_job.sh TTJets_Dilept_TuneCUETP8M2T4_13TeV-amcatnloFXFX-pythia8
echo "WW_TuneCUETP8M1_13TeV-pythia8"
sbatch --array=1 test1_job.sh WW_TuneCUETP8M1_13TeV-pythia8
echo "WZ_TuneCUETP8M1_13TeV-pythia8"
sbatch --array=1-4 test1_job.sh WZ_TuneCUETP8M1_13TeV-pythia8
echo "ZZ_TuneCUETP8M1_13TeV-pythia8"
sbatch --array=1-5 test1_job.sh ZZ_TuneCUETP8M1_13TeV-pythia8

### tests ##
#echo "RUN2016D"
#sbatch --array=1 test1_job.sh RUN2016D
#echo "DY01234jets_13TeV-sherpa"
#sbatch --array=1 test1_job.sh DY01234jets_13TeV-sherpa

