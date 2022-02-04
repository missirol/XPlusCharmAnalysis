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
  envDir = kwargs.get('envDir')
  inputSubDirPrefix = kwargs.get('inputSubDirPrefix')
  outputDir = kwargs.get('outputDir')
  outputFileName = kwargs.get('outputFileName')
  pluginName = kwargs.get('pluginName')
  sampleTag = kwargs.get('sampleTag')
  jobID = kwargs.get('jobID')
  nj = kwargs.get('nj')
  batch_part = kwargs.get('batch_part')
  time = kwargs.get('time')

  outputROOTFile = outputFileName
  if not outputROOTFile.endswith('.root'):
    outputROOTFile += '.root'

  outputLogFile = outputROOTFile[:-5]+'.log'

  cmds = [
    '#!/bin/bash -e',
    '#SBATCH --account=t3',
    '#SBATCH --partition='+batch_part,
    '#SBATCH --cpus-per-task=4',
    '#SBATCH --mem=7000',
    '#SBATCH --time='+time,
    '#SBATCH --nodes=1',
    '#SBATCH -o /work/%u/test/.slurm/'+jobLabel+'_%A_%a.out',
    '#SBATCH -e /work/%u/test/.slurm/'+jobLabel+'_%A_%a.err',
    '',
    'echo "------------------------------------------------------------"',
    'echo "[`date`] Job started"',
    'echo "------------------------------------------------------------"',
    'DATE_START=`date +%s`',
    '',
    'echo HOSTNAME: ${HOSTNAME}',
    'echo HOME: ${HOME}',
    'echo USER: ${USER}',
    'echo X509_USER_PROXY: ${X509_USER_PROXY}',
    'echo CMD-LINE ARGS: $@',
    '',
    'if [ ! -d /work/${USER}/test/.slurm ]; then',
    '  mkdir -p /work/${USER}/test/.slurm ',
    'fi',
    '',
    'MYPATH=%cd%',
    'SLURM_ARRAY_TASK_ID='+jobID,
    'SAMPLE='+sampleTag,
    'if [ -z ${SLURM_ARRAY_TASK_ID} ]; then',
    '  printf "%s\n" "Environment variable \"SLURM_ARRAY_TASK_ID\" is not defined. Job will be stopped." 1>&2',
    '  exit 1',
    'fi',
    '',
    '[ ! -z ${SLURM_JOB_NAME} ] || SLURM_JOB_NAME=${SAMPLE}',
    '[ ! -z ${SLURM_ARRAY_JOB_ID} ] || SLURM_ARRAY_JOB_ID=local$(date +%y%m%d%H%M%S)',
    '[ ! -z ${SLURM_JOB_ID} ] || SLURM_JOB_ID='+jobID,
    '',
    'echo SLURM_JOB_NAME: ${SLURM_JOB_NAME}',
    'echo SLURM_JOB_ID: ${SLURM_JOB_ID}',
    'echo SLURM_ARRAY_JOB_ID: ${SLURM_ARRAY_JOB_ID}',
    'echo SLURM_ARRAY_TASK_ID: ${SLURM_ARRAY_TASK_ID}',
    '',
    'INPUT_DIR='+inputDir,
    'OUTPUT_DIR='+outputDir,
    'OUTPUT_FILE='+outputROOTFile,
    'echo INPUT_DIR: ${INPUT_DIR}',
    'echo OUTPUT_DIR: ${OUTPUT_DIR}',
    'echo OUTPUT_FILE: ${OUTPUT_FILE}',
    '',
    '[ ! -f ${OUTPUT_DIR}/flag.done ] || exit 0',
    '',
    'if [ ! -f ${X509_USER_PROXY} ]; then',
    '  printf "%s\n" "Authentication failed, invalid path to grid-certificate proxy: ${X509_USER_PROXY}" 1>&2',
    '  exit 1',
    'fi',
    '',
    'TMPDIR=/scratch/${USER}/slurm/${SLURM_JOB_NAME}_${SLURM_ARRAY_JOB_ID}_${SLURM_ARRAY_TASK_ID}',
    'echo TMPDIR: ${TMPDIR}',
    'mkdir -p ${TMPDIR}',
    'cd ${TMPDIR}',
    '',
    'source /cvmfs/cms.cern.ch/cmsset_default.sh',
    '',
    'export SCRAM_ARCH=slc7_amd64_gcc700e',
    'cd '+envDir,
    'eval `scram runtime -sh`',
    'cd ${TMPDIR}',
    'echo "cmsRun '+envDir+'/XPlusCharmAnalysis/HPlusCharm/test/macros/genXSecAnalyser_cfg.py inputFiles="file:${INPUT_DIR}/'+inputSubDirPrefix+'_'+nj+'/GEN.root" &> genXSecAn.txt"',
    'cmsRun '+envDir+'/XPlusCharmAnalysis/HPlusCharm/test/macros/genXSecAnalyser_cfg.py inputFiles="file:${INPUT_DIR}/'+inputSubDirPrefix+'_'+nj+'/GEN.root" &> genXSecAn.txt',
    'xpcRun -i "${INPUT_DIR}/'+inputSubDirPrefix+'_'+nj+'/NANOGEN.root" -o ${OUTPUT_FILE} -p '+pluginName+' &> ${TMPDIR}'+outputLogFile,
    '', 
    'echo "HERE"',
    'touch ${TMPDIR}/flag.done',
    '',
    'if [ ! -d ${OUTPUT_DIR}/logs ]; then',
    '  if [[ ${OUTPUT_DIR} == /pnfs/* ]]; then',
    '  (',
    '    (! command -v scram &> /dev/null) || eval `scram unsetenv -sh`',
    '    gfal-mkdir -p root://t3dcachedb.psi.ch:1094/${OUTPUT_DIR}/logs',
    '    sleep 5',
    '  )',
    '  else',
    '    mkdir -p ${OUTPUT_DIR}/logs',
    '  fi',
    'fi',
    '',
    'for tmpf in /work/${USER}/test/.slurm/${SLURM_JOB_NAME}_${SLURM_ARRAY_JOB_ID}_${SLURM_ARRAY_TASK_ID}.{out,err}; do',
    '  [ -f ${tmpf} ] || continue # stdout/err outputs not produced if running locally',
    '  if [[ ${OUTPUT_DIR} == /pnfs/* ]]; then',
    '    xrdcp -f -N ${tmpf} root://t3dcachedb.psi.ch:1094//${OUTPUT_DIR}/logs',
    '  else',
    '    cp ${tmpf} ${OUTPUT_DIR}/logs',
    '  fi',
    '  printf "%s\n" "> output file copied: ${tmpf} -> ${OUTPUT_DIR}/logs"',
    'done',
    '',
    'for tmpf in ${TMPDIR}/*.root ${TMPDIR}/flag.done ${TMPDIR}/*.txt; do',
    '  if [[ ${OUTPUT_DIR} == /pnfs/* ]]; then',
    '    xrdcp -f -N ${tmpf} root://t3dcachedb.psi.ch:1094//${OUTPUT_DIR}',
    '  else',
    '    cp ${tmpf} ${OUTPUT_DIR}',
    '  fi',
    '  printf "%s\n" "> output file copied: ${tmpf} -> ${OUTPUT_DIR}"',
    'done',
    '',
    '# removal of temporary working dir when job is completed',
    'rm -rf ${TMPDIR}',
    '',
    'echo "------------------------------------------------------------"',
    'echo "[`date`] Job completed successfully"',
    'DATE_END=`date +%s`',
    'runtime=$((DATE_END-DATE_START))',
    'echo "[`date`] Elapsed time: ${runtime} sec"',
    'echo "------------------------------------------------------------"',
  ]

  runScript = os.path.join(outputDir, 'run.sh')

  with open(runScript, 'w') as ofile:
    ofile.write('#!/bin/bash -e\n')
    for cmd in cmds: ofile.write(cmd+'\n')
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

  parser.add_argument('-b', '--batch-partition', dest='batch_part', action='store', type=str, default='long',
                      help='batch-partition to use (default: long)')

  parser.add_argument('-m', '--max-processes', dest='max_processes', action='store', type=int, default=30,
                      help='maximum number of processes to run in parallel')

  parser.add_argument('-p', '--plugin', dest='plugin', action='store', default='AnalysisDriverHggPlusCharmGENLevel',
                      help='name of the analysis plugin (default: AnalysisDriverHggPlusCharmGENLevel)')

  parser.add_argument('-f', '--output-file', dest='output_file', action='store', default='hggPlusCharmGENLevel.root',
                      help='basename of output ROOT file')

  parser.add_argument('--jobdirname', dest='jobdirname', action='store', default='job',
                      help='prefix of input sub-directories (example: [JOBDIRNAME]_[counter]/)')

  parser.add_argument('-n', '--number-jobs', dest='nj', action='store',type=int, default=-1,
                      help='number of job to work on, -1 = all')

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

  for sampleTagIdx, sampleTag in enumerate(sorted(inputDatasets.keys())):
    outputSubDir = os.path.join(outputDir, sampleTag)
    MKDIRP(outputSubDir, dry_run=False, verbose=(opts.verbosity > 0))

    commands.append('sbatch '+getCommand(**{
      'jobLabel': sampleTag,
      'inputDir': inputDatasets[sampleTag],
      'inputSubDirPrefix': opts.jobdirname,
      'envDir': os.environ['CMSSW_BASE']+'/src',
      'outputDir': outputSubDir,
      'outputFileName': opts.output_file,
      'pluginName': opts.plugin,
      'sampleTag': sampleTag,
      'jobID': str(sampleTagIdx),
      'nj': '*' if opts.nj == -1 else str(opts.nj),
      'batch_part': opts.batch_part,
      'time': '2-00:00:00' if opts.batch_part == 'long' else ('12:00:00' if opts.batch_part == 'standard' else '00:45:00'),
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
