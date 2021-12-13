#!/bin/bash -e

mkdir -p /work/${USER}/test/.slurm
mkdir -p /work/${USER}/test/.voms
export X509_USER_PROXY=/work/${USER}/test/.voms/x509up_u${UID}
[ -f ${X509_USER_PROXY} ] || voms-proxy-init -voms cms -rfc -valid 168:00

#sbatch --array=1-81 tagging_efficiency_job.sh RUN2016B
#sbatch --array=1-28 tagging_efficiency_job.sh RUN2016C
#sbatch --array=1-67 tagging_efficiency_job.sh RUN2016D
#sbatch --array=1-49 tagging_efficiency_job.sh RUN2016E
#sbatch --array=1-39 tagging_efficiency_job.sh RUN2016F
#sbatch --array=1-82 tagging_efficiency_job.sh RUN2016G
#sbatch --array=1-85 tagging_efficiency_job.sh RUN2016H
#sbatch --array=1-41 tagging_efficiency_job.sh DYToLL_0J_13TeV-amcatnloFXFX-pythia8
#sbatch --array=1-49 tagging_efficiency_job.sh DYToLL_1J_13TeV-amcatnloFXFX-pythia8
#sbatch --array=1-34 tagging_efficiency_job.sh DYToLL_2J_13TeV-amcatnloFXFX-pythia8
#sbatch --array=1-33 tagging_efficiency_job.sh DYJetsToLL_M-50_TuneCUETP8M1_13TeV-madgraphMLM-pythia8
#sbatch --array=1-132 tagging_efficiency_job.sh DY01234jets_13TeV-sherpa
#sbatch --array=1-30 tagging_efficiency_job.sh TTJets_Dilept_TuneCUETP8M2T4_13TeV-amcatnloFXFX-pythia8
#sbatch --array=1 tagging_efficiency_job.sh WW_TuneCUETP8M1_13TeV-pythia8
#sbatch --array=1-4 tagging_efficiency_job.sh WZ_TuneCUETP8M1_13TeV-pythia8
#sbatch --array=1-5 tagging_efficiency_job.sh ZZ_TuneCUETP8M1_13TeV-pythia8

#sbatch --array=1-44 tagging_efficiency_job.sh TTJets_TuneCUETP8M2T4_13TeV-amcatnloFXFX-pythia8
sbatch --array=1-174 tagging_efficiency_job.sh TTJets_TuneCP5_PSweights_13TeV-amcatnloFXFX-pythia8

### tests ##
#sbatch --array=1 tagging_efficiency_job.sh RUN2016D
#sbatch --array=1 tagging_efficiency_job.sh DY01234jets_13TeV-sherpa
#sbatch --array=1 tagging_efficiency_job.sh TTJets_TuneCUETP8M2T4_13TeV-amcatnloFXFX-pythia8
