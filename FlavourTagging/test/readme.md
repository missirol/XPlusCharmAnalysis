
Steps to analyse a NANOAOD file:

 1. find intended list of input files

 1. implement analysis in an AnalysisDriver, e.g. `AnalysisDriverJetTagger`
    (this defines how each event is analysed,
    and which outputs are produced, e.g. which histograms)

 1. run the analysis via the executable `xpcRun`, e.g.
    ```
    xpcRun -o tmp.root -p AnalysisDriverJetTagger -n 10000 -i root://cms-xrd-global.cern.ch//store/mc/RunIISummer20UL18NanoAODv9/TTToHadronic_TuneCP5_13TeV-powheg-pythia8/NANOAODSIM/106X_upgrade2018_realistic_v16_L1v1-v1/270000/0A0C246F-D01B-6F4D-85E6-3A75C27C5197.root
    ```
