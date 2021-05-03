Simulation of H+c process with MadGraph5_aMC@NLO
------------------------------------------------

This is a set of preliminary instructions to simulate the process `pp -> hc`
at LO with the MC generator MadGraph5_aMC@NLO (`MG5_aMC`).

**Note #1**:
this is only a set of preliminary instructions for certain tests;
some concepts and tools are often introduced without context
(e.g. Matrix Element calculation, Monte Carlo simulation, CMSSW),
and the reader is implicitly referred elsewhere for proper documentation on those subjects.

**Note #2**:
these recipes require to copy files from lxplus machines;
in the following, it is assumed that the environment variable `${USER_CERN}`
contains your CERN username.

**Prerequisites**:
the only input necessary to execute the instructions outlined below is
the UFO (Universal FeynRules Output) file for the physics model used to simulate the signal.
The model itself only differs from the SM by the addition of
the effective Higgs gluon-fusion (`ggH`) coupling.
Copy the file in the same directory as this `readme`:
```
scp ${USER_CERN}@lxplus.cern.ch:/afs/cern.ch/work/m/missirol/public/for_psiuzh/phys/HC_NLO_X0_UFO_yb_yc.tar.gz .
```

### Simulation of Matrix-Element (ME) events outside of CMSSW

To test the setup locally,
one can download a copy of `MG5_aMC`
and generate ME events (in LHE format)
independently of the CMS SoftWare (CMSSW).

This local test can be started by executing the following script:
```
./HPlusCharm_generateProcesses_standalone.sh
```
As discussed below, this creates 4 simulated physics processes
(this is the first step of the simulation procedure;
collision events are simulated in a second step).
To modify the path to the output directory,
open the script and change the content of `OUT_DIR`.

*Reminder*: the cross section of the `gc -> hc` process can be divided in 3 types of contributions,
which differ in their dependence on the Yukawa coupling of the charm quark to the Higgs boson (`YC`).

Executing the script `standalone_HPlusCharm_generateProcesses.sh`
creates 4 output directories, each corresponding to a different type of simulation:

 1. Full ME (`HPlusCharm`): the full ME of the `gc -> hc` process.

 1. Terms not dependent on the Charm Yukawa coupling (`HPlusCharmYC0`).

 1. Terms with a linear dependence on the Charm Yukawa coupling (`HPlusCharmYC1`).

 1. Terms with a quadratic dependence on the Charm Yukawa coupling (`HPlusCharmYC2`).

The first type of simulation corresponds to the sum of the other three;
in all cases of this example, the value of `YC` is the default one (i.e. the SM one).

Each of the 4 directories now corresponds to a specific process
(or, in other words, cross-section expression);
no events have been simulated yet.
To generate events for any one of these 4 cases, one can run the executable
```
[..]/HPlusCharm[..]/bin/generate_events
```
Each execution will create a directory under `[..]/HPlusCharm[..]/Events/run_*`
containing the corresponding LHE events.
The parameters of each simulation run
(e.g. number of events, kinematic cuts, values of parameters in the physics model)
can be configured by editing the relevants "cards", i.e.
the text files in `[..]/HPlusCharm[..]/Cards` directory
(the 2 most important cards are usually `run_card.dat` and `param_card.dat`).

One alternative to generating 3 distinct MC samples to separate the different contributions
to the `gc -> hc` process is to use the *reweighting* functionality of `MG5_aMC`;
this is what is attempted in the example based on CMSSW.

### Event Simulation in CMSSW

#### Step-1: gridpack

The event simulation with `MG5_aMC` in CMSSW starts from the creation of a gridpack,
which is the input needed to generate EDM events in LHE format.

Once this is done, the LHE events are processed with a series of standardized steps
corresponding to the various parts of the event simulation chain:
these include the MC generation step (GEN) step,
the simulation of the detector response,
the trigger emulation,
the offline reconstruction (RECO),
and ultimately the conversion
to the MINIAODSIM and NANOAODSIM formats,
which contain higher-level objects used for physics analysis.

To generate the gridpack, run the following command
```
./HPlusCharm_create_gridpacks.sh
```
If successful, the execution will conclude pointing to the location of the output file,
i.e. the gridpack (referred to as `${GRIDPACK}` below).
In the following, the discussion is restricted to the simulation of the full signal process
(with the additional weights needed to separate its three components),
and the location of the corresponding gridpack is assumed to be
```
${CMSSW_BASE}/src/XPlusCharmAnalysis/HPlusCharm/test/MadGraph5_aMCatNLO/HPlusCharm_5FS_M125_13TeV_madgraph_slc7_amd64_gcc820_CMSSW_10_6_19_tarball.tar.xz
```

Below is a self-contained recipe to create the gridpack:
```
##
## step-1: MG5 gridpacks
## (optional: pre-made gridpacks can be downloaded from lxplus, see step-2)
##
XPC_BASEDIR=${PWD}
mkdir gridpacks
cd gridpacks
git clone https://github.com/missirol/XPlusCharmAnalysis.git -o missirol -b master
cd XPlusCharmAnalysis/HPlusCharm/test/MadGraph5_aMCatNLO
./HPlusCharm_create_gridpacks.sh
```

#### Step-2: generation and reconstruction of simulated events

The next step is to use the gridpack(s) to generate and reconstruct events,
running the various steps of the simulation and reconstruction chain.

Below is a self-contained recipe to create the scripts for the event simulation, and submit them a batch system.
At the moment, only the HTCondor batch system (i.e. the one available on `lxplus` machines) is supported,
so this recipe does not work on the PSI Tier-3; this will be fixed in the near future.
The recipe below uses a pre-made gridpack, which can downloaded from `lxplus`.
The `bdriver_mg5naod` command can take several minutes to complete,
because it requires the creation of several CMSSW areas and configuration files
(one for each step of the simulation+reconstruction chain).
Currently, the only output of this workflow are the simulated events in NANOAOD format
(other, intermediate, formats can be retained by commenting
the relevant `rm` directives in `bdriver_mg5naod`).
```
##
## step-2: generate H(gg)+c MC events in EDM format
##
cd ${XPC_BASEDIR}
cmsrel CMSSW_10_6_18
cd CMSSW_10_6_18/src
cmsenv
git clone https://github.com/missirol/XPlusCharmAnalysis.git -o missirol -b master
scram b
cd XPlusCharmAnalysis/HPlusCharm/test/MadGraph5_aMCatNLO
scp ${USER_CERN}@lxplus.cern.ch:/afs/cern.ch/work/m/missirol/public/for_psiuzh/phys/HPlusCharm_5FS_M125_13TeV_madgraph_slc7_amd64_gcc820_CMSSW_10_6_19_tarball.tar.xz .
voms-proxy-init --voms cms --rfc --valid 168:00
bdriver_mg5naod -g HPlusCharm_5FS_M125_13TeV_madgraph_slc7_amd64_gcc820_CMSSW_10_6_19_tarball.tar.xz \
-f gen_fragments/HPlusCharm_5FS_HToGG_M125_TuneCP5_13TeV_madgraph_pythia8.py \
-w HPlusCharm_HToGG_M125_workflows_UL18.json \
-d ../../../../../../cmssw_areas \
-o output_HPlusCharm_5FS_HToGG_M125_TuneCP5_13TeV_madgraph_pythia8 \
-l 1 -j 1000 -n 100
bmonitor -i output_HPlusCharm_5FS_HToGG_M125_TuneCP5_13TeV_madgraph_pythia8 -r
```

------------

#### Notes

* Configurations for MC production steps (via `cmsDriver`) taken
  from the following `H -> Gamma Gamma` sample of UL-2018 campaign:
  ```
  /GluGluHToGG_M125_TuneCP5_13TeV-amcatnloFXFX-pythia8_storeWeights/RunIISummer19UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v1/MINIAODSIM
  ```

* Web-page hosting publicly available UFOs for central CMS MC production:
  https://cms-project-generators.web.cern.ch/cms-project-generators/
