Scripts to run MG5 standalone and produce cross section estimates for different processes.

Current examples include comparisons between Higgs+bottom/charm with different flavor schemes
and choice of factorisation and renormalisation scales.

Running these scripts requires LHAPDF>6.2.1,
which can be loaded for example via `CMSSW_12_0_0_pre6`.

Example:
```
scram project CMSSW CMSSW_12_0_0_pre6
cd CMSSW_12_0_0_pre6/src
eval `scram -runtime sh`
scram build

git clone https://github.com/missirol/XPlusCharmAnalysis.git -o missirol -b master
cd XPlusCharmAnalysis/HPlusCharm/test/MadGraph5_aMCatNLO/test/compareXSec

SLURM_ARRAY_TASK_ID=1 ./run_scaleFixed.sh tmpout_yc3FS yc3FS 30
SLURM_ARRAY_TASK_ID=1 ./run_scaleDynam.sh tmpout_yc4FS yc4FS 2 0.5

# to submit jobs via SLURM
./run_scaleFixed.sh tmpout_v11_scaleFixed
./run_scaleDynam.sh tmpout_v11_scaleDynam
```

Plotting:
```
rm -rf tmpout_v11_plots && ./scripts/mg5_xsec_plots.py tmpout_v11_scaleFixed tmpout_v11_scaleDynam tmpout_v11_plots
```
