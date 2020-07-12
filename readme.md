### Software Tools for *X+c* Analyses

* [Setup](#setup)
* [Instructions](#instructions)
* [Miscellanea](#miscellanea)

----------

### Setup

List of commands to set up a local CMSSW area
(assuming the CMS software environment is already set up):
```shell
# set up CMSSW local area
scram project CMSSW_10_2_22
cd CMSSW_10_2_22/src
eval `scram runtime -sh`

# download the CMSSW packages in this repository
git clone https://github.com/missirol/XPlusCharmAnalysis.git -o missirol -b master

# compile CMSSW source code
scram b
```

----------

### A Working Example

First set of instructions to execute an event loop on a NanoAOD file.
```
# move to test/ directory of TestAnalysis
cd ${CMSSW_BASE}/src/XPlusCharmAnalysis/TestAnalysis/test

# set up additional environment variables
source env.sh

# create proxy of grid certificate (needed for remote data access)
voms-proxy-init --voms cms --rfc --valid 168:00

# download one NanoAOD file locally
xrdcp root://cms-xrd-global.cern.ch/$(dasgoclient --query="file dataset=/SingleMuon/Run2016D-Nano1June2019-v1/NANOAOD" -limit 1) nanoAOD_testFile.root

# run AnalysisDriverTest01 on 10 events
run.py -i nanoAOD_testFile.root -t Events -o tmp_out.root -p AnalysisDriverTest01 -v 100 -m 10
```

----------

### Proposing Updates

To propose updates to this repository,
fork it and prepare a
[Pull Request (PR)](https://docs.github.com/en/github/collaborating-with-issues-and-pull-requests/about-pull-requests)
to the relevant branch.

Before submitting a PR,
please make sure that the code compiles, unit tests pass,
and the code is properly formatted.

#### Code format and static checks

The script in
[`Core/scripts/xpc_code-format`](https://github.com/missirol/XPlusCharmAnalysis/blob/master/Core/scripts/xpc_code-format)
can be used to format the c++ source code of this repository with `clang-format`.
In addition, a set of standard code checks can be applied with the script in
[`Core/scripts/xpc_code-checks`](https://github.com/missirol/XPlusCharmAnalysis/blob/master/Core/scripts/xpc_code-checks),
which makes use of `clang-tidy`.

After building the CMSSW area with `scram`,
both the
[`Core/scripts/xpc_code-format`](https://github.com/missirol/XPlusCharmAnalysis/blob/master/Core/scripts/xpc_code-format)
and
[`Core/scripts/xpc_code-checks`](https://github.com/missirol/XPlusCharmAnalysis/blob/master/Core/scripts/xpc_code-checks)
scripts
can be executed, from any directory, by typing
[`Core/scripts/xpc_code-format`](https://github.com/missirol/XPlusCharmAnalysis/blob/master/Core/scripts/xpc_code-format),
or
[`Core/scripts/xpc_code-checks`](https://github.com/missirol/XPlusCharmAnalysis/blob/master/Core/scripts/xpc_code-checks),
respectively.
Each of these commands may apply changes to the source code;
afterwards, these can be inspected (for example, with `git diff`)
and possibly committed.

At present, the files `.clang-format` and `.clang-tidy`
(which define the format rules and code checks applied to the source code)
in this repository correspond to the one used in
the central CMSSW repository
[[.clang-format]](https://github.com/cms-sw/cmssw/blob/master/.clang-format)
[[.clang-tidy]](https://github.com/cms-sw/cmssw/blob/master/.clang-tidy).

----------

### Miscellanea

 * [Example] DAS query for a set of datasets:
   ```shell
   dasgoclient --query="dataset dataset=/SingleMuon/Run2016D*/NANOAOD*"
   ```

 * [Example] DAS query for files of a specific dataset (here, limited to a single file):
   ```shell
   dasgoclient --query="file dataset=/SingleMuon/Run2016D-Nano25Oct2019-v1/NANOAOD" -limit 1
   ```

----------
