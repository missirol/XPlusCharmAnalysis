
Steps to analyse a NANOAOD file:

 1. find intended list of input files

 1. implement analysis in an AnalysisDriver, e.g. `AnalysisDriverHggPlusCharm`
    (this defines how each event is analysed,
    and which outputs are produced, e.g. which histograms)

 1. run the analysis via the executable `xpcRun`, e.g.
    ```
    xpcRun -o tmp.root -p AnalysisDriverHggPlusCharm -n 10000 -i root://cms-xrd-global.cern.ch//store/mc/RunIISummer19UL18NanoAODv2/GluGluHToGG_M125_TuneCP5_13TeV-amcatnloFXFX-pythia8_storeWeights/NANOAODSIM/106X_upgrade2018_realistic_v15_L1v1-v1/50000/BB278A38-E6E6-5E4E-8698-98DFBF71F24C.root
    ```

---

To use `GenXSecAnalyzer` to determine the cross section of a process from the EDM files of its MC sample:
```
cmsRun macros/genXSecAnalyser_cfg.py inputFiles=file:${INPUT_DIR}/job_*/GEN.root
```