#!/bin/bash
echo data

echo RUN2016B
echo number of files:
dasgoclient --query="file dataset=/SingleMuon/Run2016B_ver2-Nano25Oct2019_ver2-v1/NANOAOD" | wc -l
echo number of events:
dasgoclient --query="dataset=/SingleMuon/Run2016B_ver2-Nano25Oct2019_ver2-v1/NANOAOD | grep dataset.nevents"

echo RUN2016C
echo number of files:
dasgoclient --query="file dataset=/SingleMuon/Run2016C-Nano25Oct2019-v1/NANOAOD" | wc -l
echo number of events:
dasgoclient --query="dataset=/SingleMuon/Run2016C-Nano25Oct2019-v1/NANOAOD | grep dataset.nevents"

echo RUN2016D
echo number of files:
dasgoclient --query="file dataset=/SingleMuon/Run2016D-Nano25Oct2019-v1/NANOAOD" | wc -l
echo number of events:
dasgoclient --query="dataset=/SingleMuon/Run2016D-Nano25Oct2019-v1/NANOAOD | grep dataset.nevents"

echo RUN2016E
echo number of files:
dasgoclient --query="file dataset=/SingleMuon/Run2016E-Nano25Oct2019-v1/NANOAOD" | wc -l
echo number of events:
dasgoclient --query="dataset=/SingleMuon/Run2016E-Nano25Oct2019-v1/NANOAOD | grep dataset.nevents"

echo RUN2016F
echo number of files:
dasgoclient --query="file dataset=/SingleMuon/Run2016F-Nano25Oct2019-v1/NANOAOD" | wc -l
echo number of events:
dasgoclient --query="dataset=/SingleMuon/Run2016F-Nano25Oct2019-v1/NANOAOD | grep dataset.nevents"

echo RUN2016G
echo number of files:
dasgoclient --query="file dataset=/SingleMuon/Run2016G-Nano25Oct2019-v1/NANOAOD" | wc -l
echo number of events:
dasgoclient --query="dataset=/SingleMuon/Run2016G-Nano25Oct2019-v1/NANOAOD | grep dataset.nevents"

echo RUN2016H
echo number of files:
dasgoclient --query="file dataset=/SingleMuon/Run2016H-Nano25Oct2019-v1/NANOAOD" | wc -l
echo number of events:
dasgoclient --query="dataset=/SingleMuon/Run2016H-Nano25Oct2019-v1/NANOAOD | grep dataset.nevents"


echo dy

echo DYToLL_0J_13TeV-amcatnloFXFX-pythia8
echo number of files:
dasgoclient --query="file dataset=/DYToLL_0J_13TeV-amcatnloFXFX-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8_ext1-v1/NANOAODSIM" | wc -l
echo number of events:
dasgoclient --query="dataset=/DYToLL_0J_13TeV-amcatnloFXFX-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8_ext1-v1/NANOAODSIM | grep dataset.nevents"

echo DYToLL_1J_13TeV-amcatnloFXFX-pythia8
echo number of files:
dasgoclient --query="file dataset=/DYToLL_1J_13TeV-amcatnloFXFX-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8_ext1-v1/NANOAODSIM" | wc -l
echo number of events:
dasgoclient --query="dataset=/DYToLL_1J_13TeV-amcatnloFXFX-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8_ext1-v1/NANOAODSIM | grep dataset.nevents"

echo DYToLL_2J_13TeV-amcatnloFXFX-pythia8
echo number of files:
dasgoclient --query="file dataset=/DYToLL_2J_13TeV-amcatnloFXFX-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM" | wc -l
echo number of events:
dasgoclient --query="dataset=/DYToLL_2J_13TeV-amcatnloFXFX-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM | grep dataset.nevents"

echo DYJetsToLL_M-50_TuneCUETP8M1_13TeV-madgraphMLM-pythia8
echo number of files:
dasgoclient --query="file dataset=/DYJetsToLL_M-50_TuneCUETP8M1_13TeV-madgraphMLM-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8_ext1-v1/NANOAODSIM" | wc -l
echo number of events:
dasgoclient --query="dataset=/DYJetsToLL_M-50_TuneCUETP8M1_13TeV-madgraphMLM-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8_ext1-v1/NANOAODSIM | grep dataset.nevents"

echo DY01234jets_13TeV-sherpa
echo number of files:
dasgoclient --query="file dataset=/DY01234jets_13TeV-sherpa/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM" | wc -l
echo number of events:
dasgoclient --query="dataset=/DY01234jets_13TeV-sherpa/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM | grep dataset.nevents"




echo Diboson

echo WW_TuneCUETP8M1_13TeV-pythia8
echo number of files:
dasgoclient --query="file dataset=/WW_TuneCUETP8M1_13TeV-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM" | wc -l
echo number of events:
dasgoclient --query="dataset=/WW_TuneCUETP8M1_13TeV-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM | grep dataset.nevents"

echo WZ_TuneCUETP8M1_13TeV-pythia8
echo number of files:
dasgoclient --query="file dataset=/WZ_TuneCUETP8M1_13TeV-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM" | wc -l
echo number of events:
dasgoclient --query="dataset=/WZ_TuneCUETP8M1_13TeV-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM | grep dataset.nevents"

echo ZZ_TuneCUETP8M1_13TeV-pythia8
echo number of files:
dasgoclient --query="file dataset=/ZZ_TuneCUETP8M1_13TeV-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM" | wc -l
echo number of events:
dasgoclient --query="dataset=/ZZ_TuneCUETP8M1_13TeV-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM | grep dataset.nevents"



echo tt_inclusive
echo number of files:
dasgoclient --query="file dataset=/TTJets_TuneCUETP8M2T4_13TeV-amcatnloFXFX-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM" | wc -l
echo number of events:
dasgoclient --query="dataset=/TTJets_TuneCUETP8M2T4_13TeV-amcatnloFXFX-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM | grep dataset.nevents"

echo tt_inclusive_PSweights
echo number of files:
dasgoclient --query="file dataset=/TTJets_TuneCP5_PSweights_13TeV-amcatnloFXFX-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM" | wc -l
echo number of events:
dasgoclient --query="dataset=/TTJets_TuneCP5_PSweights_13TeV-amcatnloFXFX-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM | grep dataset.nevents"


echo tt_dilept
echo number of files:
dasgoclient --query="file dataset=/TTJets_Dilept_TuneCUETP8M2T4_13TeV-amcatnloFXFX-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM" | wc -l
echo number of events:
dasgoclient --query="dataset=/TTJets_Dilept_TuneCUETP8M2T4_13TeV-amcatnloFXFX-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM | grep dataset.nevents"
