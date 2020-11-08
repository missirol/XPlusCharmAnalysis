Simulation of H+c process with MadGraph5_aMC@NLO
------------------------------------------------

This is a set of preliminary instructions to simulate the process `pp -> hc`
at LO with the MC generator MadGraph5_aMC@NLO (`MG5_aMC`).

**Prerequisites**:
the only input necessary to execute the instructions outlined below is
the UFO (Universal FeynRules Output) file for the physics model used to simulate the signal.
The model itself only differs from the SM by the addition of
the effective Higgs gluon-fusion (`ggH`) coupling.
Copy the file in the same directory as this `readme`:
```
scp lxplus.cern.ch:/afs/cern.ch/user/m/missirol/public/for_lars/SM_Hgg_HC_UFO.tar.xz .
```

**Note**:
this is only a set of preliminary instructions for certain tests;
some concepts and tools are often introduced without context
(e.g. Matrix Element calculation, Monte Carlo simulation, CMSSW),
and the reader is implicitly referred elsewhere for proper documentation on those subjects.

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
genproductions/bin/MadGraph5_aMCatNLO/HPlusCharm_M125_TuneCP5_13TeV_madgraphMLM_pythia8_slc7_amd64_gcc630_CMSSW_9_3_16_tarball.tar.xz
```

------------

[START OF OUTDATED TEXT]

The next step is to use the gridpack(s) to generate and reconstruct events,
running the various steps of the simulation and reconstruction chain.
The script `job_UL18.templ.sh` is an example of a *template*
where these different steps are executed in the correct sequence;
it is a template in the sense that some environment variables contain
placeholders which need to be replaced with actual configuration parameters,
so the script cannot be executed as it is.

The latter configuration is done by the script `jobs_driver.sh`,
which effectively takes a certain template workflow (for example, `job_UL18.templ.sh`)
and gridpack, and creates a set of multiple jobs that can be executed in parallel
(TO BE UPDATED: enable workflow to submit jobs on a batch system, e.g. `HTCondor`);
the executable for each of these jobs is a copy of the original template script,
updated with the appropriate configuration parameters;
the driver also takes care of setting up the enviroment
(e.g. CMSSW areas) required for the jobs to run.

To execute the full simulation and reconstruction chain on a few events, run
```
./jobs_driver.sh
./output_hc/job_1/run.sh
```
In the example above, the first command configures
a certain number of jobs (each in a given sub-directory named `job_*`),
and the second command corresponds to executing the first job manually.
Several parameters (e.g. number of jobs, number of events per job)
are currently hard-coded in `jobs_driver.sh`;
this will be made more configurable in the near future.
Currently, the only output of this workflow are the simulated events in NANOAOD format
(other, intermediate, formats can be retained by commenting
the relevant `rm` directives in `job_UL18.templ.sh`).

[END OF OUTDATED TEXT]

------------

```
scram project -n CMSSW_10_6_18_baseXPC CMSSW CMSSW_10_6_18
cd CMSSW_10_6_18_baseXPC/src/
git clone https://github.com/missirol/XPlusCharmAnalysis.git -o missirol -b master
eval `scram runtime -sh`
scram b
```

------------

```
##
## MG5 gridpacks
## (optional: pre-made gridpacks can be downloaded from lxplus)
##
mkdir gridpacks
cd gridpacks
git clone https://github.com/missirol/XPlusCharmAnalysis.git -o missirol -b master
cd XPlusCharmAnalysis/HPlusCharm/test/MadGraph5_aMCatNLO
scp lxplus.cern.ch:/afs/cern.ch/work/m/missirol/public/for_psiuzh/phys/SM_Hgg_HC_UFO.tar.xz .
./HPlusCharm_create_gridpacks.sh

##
## generate H+c MC events in EDM format
##
cmsrel CMSSW_10_6_18
cd CMSSW_10_6_18/src
cmsenv
git clone https://github.com/missirol/XPlusCharmAnalysis.git -o missirol -b master
scram b
cd XPlusCharmAnalysis/HPlusCharm/test/MadGraph5_aMCatNLO
scp lxplus.cern.ch:/afs/cern.ch/work/m/missirol/public/for_psiuzh/phys/HPlusCharm_M125_TuneCP5_13TeV_madgraphMLM_pythia8_slc7_amd64_gcc630_CMSSW_9_3_16_tarball.tar.xz .
voms-proxy-init --voms cms --rfc --valid 168:00
bdriver_mg5naod -g HPlusCharm_M125_TuneCP5_13TeV_madgraphMLM_pythia8_slc7_amd64_gcc630_CMSSW_9_3_16_tarball.tar.xz \
-f HPlusCharm_HToGG_M125_GEN_fragment.py \
-d ../../../../../../cmssw_areas \
-o output_HPlusCharm_HToGG_M125_TuneCP5_13TeV_madgraphMLM_pythia8 \
-l 1 -j 10 -n 10
```
