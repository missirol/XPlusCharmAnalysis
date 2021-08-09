#!/bin/bash
pileupCalc.py -i Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt --inputLumiJSON pileup_latest.txt --calcMode true --minBiasXsec 69200 --maxPileupBin 100 --numPileupBins 100 pileup_hist_2016.root
