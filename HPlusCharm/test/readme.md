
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
cmsRun macros/genXSecAnalyser_cfg.py inputFiles="file:${GEN_INPUTDIR}/job_*/GEN.root"
```

---

Notes on running analysis of H+c MC samples in `GEN` and `nGEN` format:

1. Run `GenXSecAnalyzer` on `GEN` files, and `AnalysisDriverHggPlusCharmGENLevelV2` on `nGEN` files:
   to run locally use the hPlusCharm_HToGG_analysis.py script: 
   ```
   python hPlusCharm_HToGG_analysis.py -j  json_files/{input_json} -o {output_dir} -f {output_file_name.root} 
   ```
   to run the analysis in parallel with slurm use the hPlusCharm_HToGG_slurm_analysis.py script:
   ```
   python hPlusCharm_HToGG_slurm_analysis.py -j  json_files/{input_json} -o {output_dir} -f {output_file_name.root} -b {batch_partition} -n -1

   optional arguments:
   -h, --help            show this help message and exit
   -j INPUT_JSON, --input-json INPUT_JSON
                         path to file with input datasets (format: .json)
   -o OUTPUT_DIR, --output OUTPUT_DIR
                         path to output directory
   -m MAX_PROCESSES, --max-processes MAX_PROCESSES
                         maximum number of processes to run in parallel
   -p PLUGIN, --plugin PLUGIN
                         name of the analysis plugin (default: AnalysisDriverHggPlusCharmGENLevel)
   -f OUTPUT_FILE, --output-file OUTPUT_FILE
                         basename of output ROOT file
   --jobdirname JOBDIRNAME
                         prefix of input sub-directories (example:[JOBDIRNAME]_[counter]/)
   -d, --dry-run         enable dry-run mode
   -v [VERBOSITY], --verbosity [VERBOSITY]
                         level of verbosity (default: 0)
   [only for the slurm analysis]
   -n NJ, --number-jobs NJ
                         number of job to work on, -1 = all
   -b BATCH_PART, --batch-partition BATCH_PART
                         batch-partition to use (default: long)
   ```
   for both scripts the input have to be specified with a .json file containing a list of MC samples tag and locations:
   ```
   {
        "HPlusBottomGENVal_4FS_MuRFScaleDynX0p50_PSScaleDynX0p50": "/pnfs/psi.ch/cms/trivcat/store/user/bevila_t/test2/phys/xpluscharm/prod/211221/output_HPlusBottomGENVal_4FS_MuRFScaleDynX0p50_PSScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8",
        "HPlusBottomGENVal_5FS_MuRFScaleDynX0p50_PSScaleDynX0p50": "/pnfs/psi.ch/cms/trivcat/store/user/bevila_t/test2/phys/xpluscharm/prod/211221/output_HPlusBottomGENVal_5FS_MuRFScaleDynX0p50_PSScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8"
   }
   ```
   To check the cross-section values in the `.txt` outputs from `genXSecAnalyser_cfg.py`:
   ```
   grep -i 'After matching' "${INPDIR}"/*.txt | sort -u | sed "s|${INPDIR}/hc_||" | sed 's|_genXSecAn.txt:After matching: total cross section =||'
   ```
   This step produces `.txt` files with the outputs of `genXSecAnalyser_cfg.py` which include the cross-section values,
   and `.root` files with histograms (outputs of a basic GEN-level analysis done with `AnalysisDriverHggPlusCharmGENLevelV2`).
   It currently runs locally (not on the batch system), and takes a few hours to complete for O(10) MC samples.

2. Produce comparison plots:
   plot for each "flavor sample" can be produced with plots_HggPlusCharmGENLevel.py 
   and plots_HggPlusBottomGENLevel.py scripts. The input directory must contain the 
   .root  and .txt files obtained with step 1. The MC labels in the code are set to match 
   the output of prod_211130 and prod_211221 for HggPlusCharm and HggPlusBottom respectively.
     To run use:
   ```
   "${CMSSW_BASE}"/src/XPlusCharmAnalysis/HPlusCharm/test/macros/plots_HggPlusCharmGENLevel.py -i "${INPDIR}" -o "${OUTDIR}" -e pdf
   ```
   or 
   ```
   "${CMSSW_BASE}"/src/XPlusCharmAnalysis/HPlusCharm/test/macros/plots_HggPlusBottomGENLevel.py -i "${INPDIR}" -o "${OUTDIR}" -e pdf
   ```
