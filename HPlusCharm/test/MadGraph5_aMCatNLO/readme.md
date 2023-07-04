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
these recipes require to copy files from `lxplus` machines;
in the following, it is assumed that the environment variable
`${USER_CERN}` contains your CERN username.

**Prerequisites**:
the only input necessary to execute the instructions outlined below is
the UFO (Universal FeynRules Output) file for the physics model used to simulate the signal.
Copy the file in the same directory as this `readme`:
```
scp ${USER_CERN}@lxplus.cern.ch:/afs/cern.ch/work/m/missirol/public/for_psiuzh/phys/loop_sm_MSbar_yb_yc.tar.gz .
```

### Simulation of Matrix-Element (ME) events outside of CMSSW

To test the setup locally,
one can download a copy of `MG5_aMC`
and generate ME events (in LHE format)
independently of the Offline CMS SoftWare (CMSSW).

This local test can be started by executing the following script:
```
# use model1 or model2 depending on the UFO model of interest
./HPlusCharm_generateProcesses_standalone_{model1,model2}.sh
```
To modify the path to the output directory,
open the script and change the content of `OUT_DIR`.
This first step sets up the simulation of a physics process,
which is currently Higgs+charm production at (QCD) NLO
(this is the first step of the simulation procedure;
collision events are simulated in a second step).

No events have been simulated yet.
To generate events, one can run the executable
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

### Event Simulation in CMSSW

#### Step-1: gridpack

The event simulation with `MG5_aMC` in CMSSW starts from the creation of a gridpack,
which is the input needed to generate EDM events in LHE format.

Once this is done, the LHE events are processed with a series of standard steps
corresponding to the various parts of the event simulation chain:
these include the MC generation step (GEN) step,
the simulation of the detector response,
the trigger emulation,
the offline reconstruction (RECO),
and ultimately the conversion
to the MINIAODSIM and NANOAODSIM formats,
which contain higher-level objects used for physics analysis.
For more information on the different data types (or, data tiers)
of the CMS Event Data Model (EDM), see the relevant Twiki pages.

To generate the gridpack, run the following commands on T3_PSI_CH
(note: run this from a session where a CMSSW area is *not* already enabled)
```
export VO_CMS_SW_DIR=/cvmfs/cms.cern.ch/
source ${VO_CMS_SW_DIR}/cmsset_default.sh
./HPlusCharm_create_gridpacks.sh
```
If successful, the execution will conclude pointing to the location of the output file,
i.e. the gridpack (referred to as `${GRIDPACK}` below).
In the following, the location of the gridpack is assumed to be
```
${CMSSW_BASE}/src/XPlusCharmAnalysis/HPlusCharm/test/MadGraph5_aMCatNLO/HPlusCharm_4FS_M125_13TeV_amcatnlo_pythia8_slc7_amd64_gcc820_CMSSW_10_6_19_tarball.tar.xz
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
git clone git@github.com:missirol/XPlusCharmAnalysis.git -o missirol -b master
cd XPlusCharmAnalysis/HPlusCharm/test/MadGraph5_aMCatNLO
./HPlusCharm_create_gridpacks.sh
```

In order to simulate gridpacks for H+c and H+b samples particular branches of genproduction have to be used:
* for Run2:  `https://github.com/missirol/genproductions.git -b devel_3FS` ([used here](https://github.com/TizianoBevilacqua/XPlusCharmAnalysis/blob/b646451940cc36c3fee84756261ef3235df070a8/HPlusCharm/test/MadGraph5_aMCatNLO/HPlusCharm_create_gridpacks.sh#L44)).
* for Run3: if you want to use MG v2.6 $\rightarrow$ `https://github.com/TizianoBevilacqua/genproductions-1.git -b devel_3FS`, if you want to use MG v2.9.9 (recomanded for Run3) $\rightarrow$ `https://github.com/TizianoBevilacqua/genproductions-1.git -b devel-3FS-v2p9` (as can be seen [here](https://github.com/TizianoBevilacqua/XPlusCharmAnalysis/blob/b646451940cc36c3fee84756261ef3235df070a8/HPlusCharm/test/MadGraph5_aMCatNLO/HPlusCharm_Run3_create_gridpacks.sh#L44)). For the second I updated Marino's branch to include the support for 3- and 4-FS but rebasing to the branch of genproduction [mg29x](https://github.com/cms-sw/genproductions/tree/mg29x) 
#### Step-2: generation and reconstruction of simulated events

The next step is to use the gridpack(s) to generate and reconstruct events,
running the various steps of the simulation and reconstruction chain.

Below is a self-contained recipe to create the scripts
for the event simulation, and submit them a batch system.
The recipe below uses a pre-made gridpack, which can be downloaded from `lxplus`.
The `bdriver_mg5naod` command can take several minutes to complete,
because it requires the creation of several CMSSW areas and configuration files
(one for each step of the simulation+reconstruction chain).
```
##
## step-2: generate H(gg)+c MC events in EDM format
##
cd ${XPC_BASEDIR}
cmsrel CMSSW_10_6_18
cd CMSSW_10_6_18/src
cmsenv
git clone git@github.com:missirol/XPlusCharmAnalysis.git -o missirol -b master
scram b
cd XPlusCharmAnalysis/HPlusCharm/test/MadGraph5_aMCatNLO
scp ${USER_CERN}@lxplus.cern.ch:/afs/cern.ch/work/m/missirol/public/for_psiuzh/phys/HPlusCharm_4FS_M125_13TeV_amcatnlo_pythia8_slc7_amd64_gcc820_CMSSW_10_6_19_tarball.tar.xz .
voms-proxy-init --voms cms --rfc --valid 168:00
OUTDIR=/pnfs/psi.ch/cms/trivcat/store/user/${USER}/test/phys/xpluscharm/prod/$(date +%y%m%d)
bdriver_mg5naod \
-d ../../../../../../cmssw_areas \
-w prod/wfs/HPlusCharm_4FS_HToGG_M125_workflows_UL18.json \
-g HPlusCharm_4FS_M125_13TeV_amcatnlo_pythia8_slc7_amd64_gcc820_CMSSW_10_6_19_tarball.tar.xz \
-f prod/fragments/HPlusCharm_4FS_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8.py \
-o ${OUTDIR}/output_HPlusCharm_4FS_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8 \
-l 1 -j 1000 -n 100 --time 08:00:00 --mem 4000
bmonitor -i ${OUTDIR}/output_HPlusCharm_4FS_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8 -r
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
