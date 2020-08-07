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

To execute the GEN step, run
```
./HPlusCharm-GEN.sh ${GRIDPACK}
```
This step simulates the hard-scattering for a predefined number of events
and saves the output of the GEN step in an EDM file.

------------

**Next Steps**

 1. Validate output of GEN step

 1. Add next processing steps

------------
