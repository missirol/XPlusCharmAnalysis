#!/usr/bin/env python
import argparse
import os
import stat
import json
import multiprocessing
from commands import getstatusoutput
from XPlusCharmAnalysis.Core.utils.common import KILL, MKDIRP

# execute program
def runCommand(cmd):
  cmd_exitcode, cmd_out = getstatusoutput(cmd)
  return cmd_exitcode

def showCommand(cmd):
  print cmd
  return 0

def getCommand(**kwargs):
  jobLabel = kwargs.get('jobLabel')
  inputDir = kwargs.get('inputDir')
  inputSubDirPrefix = kwargs.get('inputSubDirPrefix')
  cmsRunCfgGenXSecAnalyser = kwargs.get('cmsRunCfgGenXSecAnalyser')
  outputDir = kwargs.get('outputDir')
  outputFileName = kwargs.get('outputFileName')
  pluginName = kwargs.get('pluginName')

  outputROOTFile = outputFileName
  if not outputROOTFile.endswith('.root'):
    outputROOTFile += '.root'

  outputLogFile = outputROOTFile[:-5]+'.log'

  cmsRunCfgGenXSecAnalyserRelPath = os.path.relpath(cmsRunCfgGenXSecAnalyser, outputDir)

  cmds = [
    'echo "Started: '+jobLabel+'"',
    'cd '+outputDir,
    'cmsRun '+cmsRunCfgGenXSecAnalyserRelPath+' inputFiles="file:'+inputDir+'/'+inputSubDirPrefix+'_*/GEN.root" &> genXSecAn.txt',
    'echo "Finished: '+jobLabel+' [GenXSecAnalyser]"',
    'rm -f '+outputROOTFile,
    'xpcRun -i "'+inputDir+'/job_*/NANOGEN.root" -o '+outputROOTFile+' -p '+pluginName+' &> '+outputLogFile,
    'echo "Finished: '+jobLabel+' [xpcRun]"',
  ]

  runScript = os.path.join(outputDir, 'run.sh')

  with open(runScript, 'w') as ofile:
    ofile.write('#!/bin/bash -e\n')
    for cmd in cmds: ofile.write('\n'+cmd+'\n')
    os.chmod(ofile.name, os.stat(ofile.name).st_mode | stat.S_IEXEC)

  return runScript

# main function
def main():
  ### args
  parser = argparse.ArgumentParser(
   prog='./'+os.path.basename(__file__),
   formatter_class=argparse.RawDescriptionHelpFormatter,
   description=__doc__)

  parser.add_argument('-j', '--input-json', dest='input_json', action='store', default=None, required=True,
                      help='path to file with input datasets (format: .json)')

  parser.add_argument('-o', '--output', dest='output_dir', action='store', default=None, required=True,
                      help='path to output directory')

  parser.add_argument('-m', '--max-processes', dest='max_processes', action='store', type=int, default=30,
                      help='maximum number of processes to run in parallel')

  parser.add_argument('-p', '--plugin', dest='plugin', action='store', default='AnalysisDriverHggPlusCharmGENLevel',
                      help='name of the analysis plugin (default: AnalysisDriverHggPlusCharmGENLevel)')

  parser.add_argument('-f', '--output-file', dest='output_file', action='store', default='hggPlusCharmGENLevel.root',
                      help='basename of output ROOT file')

  parser.add_argument('--jobdirname', dest='jobdirname', action='store', default='job',
                      help='prefix of input sub-directories (example: [JOBDIRNAME]_[counter]/)')

  parser.add_argument('-d', '--dry-run', dest='dry_run', action='store_true', default=False,
                      help='enable dry-run mode')

  parser.add_argument('-v', '--verbosity', dest='verbosity', nargs='?', type=int, default=0, const=1,
                      help='level of verbosity (default: 0)')

  opts, opts_unknown = parser.parse_known_args()
  ### -------------------------

  log_prx = os.path.basename(__file__)+' -- '

  ### opts --------------------
  if len(opts_unknown) > 0:
    KILL(log_prx+'unrecognized command-line arguments: '+str(opts_unknown))

  if 'CMSSW_BASE' not in os.environ:
    KILL(log_prx+'global variable CMSSW_BASE is not defined (set up CMSSW environment with "cmsenv" before submitting jobs)')

  if os.path.exists(opts.output_dir):
    KILL(log_prx+'target path to output directory already exists [-o]: '+str(opts.output_dir))

  outputDir = os.path.abspath(opts.output_dir)

  if not os.path.isfile(opts.input_json):
    KILL(log_prx+'invalid path to file with input datasets (format: .json) [-j]: '+str(opts.input_json))

  inputDatasets = json.load(open(opts.input_json))

  commands = []
  commandTags = []

  for sampleTag in sorted(inputDatasets.keys()):
    outputSubDir = os.path.join(outputDir, sampleTag)
    MKDIRP(outputSubDir, dry_run=False, verbose=(opts.verbosity > 0))

    commands.append(getCommand(**{
      'jobLabel': sampleTag,
      'inputDir': inputDatasets[sampleTag],
      'inputSubDirPrefix': opts.jobdirname,
      'cmsRunCfgGenXSecAnalyser': os.environ['CMSSW_BASE']+'/src/XPlusCharmAnalysis/HPlusCharm/test/macros/genXSecAnalyser_cfg.py',
      'outputDir': outputSubDir,
      'outputFileName': opts.output_file,
      'pluginName': opts.plugin,
    }))

    commandTags.append(sampleTag)

  pool = multiprocessing.Pool(processes=min(opts.max_processes, len(commands)))
  count = pool.map(showCommand if opts.dry_run else runCommand, commands)

  maxTagLength = max([len(tmp) for tmp in commandTags])
  maxExitCodeLength = max([len(str(tmp)) for tmp in count])

  reportLineFormat = '{: <'+str(maxTagLength)+'} : {: '+str(maxExitCodeLength)+'d}'

  for sampleTagIdx in range(len(commandTags)):
    print reportLineFormat.format(commandTags[sampleTagIdx], count[sampleTagIdx])

###
### main
###
if __name__ == '__main__':
  main()
