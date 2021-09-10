# Auto generated configuration file
# using: 
# Revision: 1.19 
# Source: /local/reps/CMSSW/CMSSW/Configuration/Applications/python/ConfigBuilder.py,v 
# with command line options: step1 --filein file:RECO.root --fileout file:MINIAOD.root --mc --eventcontent MINIAODSIM --runUnscheduled --datatier MINIAODSIM --conditions 106X_upgrade2018_realistic_v11_L1v1 --step PAT --nThreads 1 --geometry DB:Extended --era Run2_2018 --customise Configuration/DataProcessing/Utils.addMonitoring --no_exec -n -1 --python_file tmp.py
#
# Manually edited to remove PAT modules, and add user-defined ones (incl. VarParsing)
#
# Example:
# cmsRun TrackingNTuple_cfg.py inputFiles=file:AOD.root output=tmp.root maxEvents=-1
#
import FWCore.ParameterSet.Config as cms

from Configuration.Eras.Era_Run2_2018_cff import Run2_2018

process = cms.Process('ANALYSIS', Run2_2018)

# import of standard configurations
process.load('Configuration.StandardSequences.Services_cff')
process.load('SimGeneral.HepPDTESSource.pythiapdt_cfi')
process.load('FWCore.MessageService.MessageLogger_cfi')
process.load('Configuration.EventContent.EventContent_cff')
process.load('SimGeneral.MixingModule.mixNoPU_cfi')
process.load('Configuration.StandardSequences.GeometryRecoDB_cff')
process.load('Configuration.StandardSequences.MagneticField_cff')
process.load('Configuration.StandardSequences.EndOfProcess_cff')
process.load('Configuration.StandardSequences.FrontierConditions_GlobalTag_cff')

# Schedule
process.schedule = cms.Schedule()

# Command-line arguments
import FWCore.ParameterSet.VarParsing as vpo
opts = vpo.VarParsing('analysis')

opts.register('skipEvents', 0,
              vpo.VarParsing.multiplicity.singleton,
              vpo.VarParsing.varType.int,
              'number of events to be skipped')

opts.register('dumpPython', None,
              vpo.VarParsing.multiplicity.singleton,
              vpo.VarParsing.varType.string,
              'path to python file with content of cms.Process')

opts.register('numThreads', 1,
              vpo.VarParsing.multiplicity.singleton,
              vpo.VarParsing.varType.int,
              'number of threads')

opts.register('numStreams', 0,
              vpo.VarParsing.multiplicity.singleton,
              vpo.VarParsing.varType.int,
              'number of streams')

opts.register('lumis', None,
              vpo.VarParsing.multiplicity.singleton,
              vpo.VarParsing.varType.string,
              'path to .json with list of luminosity sections')

opts.register('wantSummary', False,
              vpo.VarParsing.multiplicity.singleton,
              vpo.VarParsing.varType.bool,
              'show cmsRun summary at job completion')

opts.register('globalTag', '106X_upgrade2018_realistic_v11_L1v1',
              vpo.VarParsing.multiplicity.singleton,
              vpo.VarParsing.varType.string,
              'argument of process.GlobalTag.globaltag')

opts.register('output', 'tmp.root',
              vpo.VarParsing.multiplicity.singleton,
              vpo.VarParsing.varType.string,
              'path to output ROOT file')

opts.register('verbosity', 0,
              vpo.VarParsing.multiplicity.singleton,
              vpo.VarParsing.varType.int,
              'level of output verbosity')

opts.parseArguments()

###
### customisations
###

## Output NTuple
process.TrkNTuple = cms.EDAnalyzer('TrackingNTupleProducer',
  TTreeName = cms.string('Events'),
  TriggerResults = cms.InputTag('TriggerResults'),
  TriggerResultsFilterOR = cms.vstring(),
  TriggerResultsFilterAND = cms.vstring(),
  TriggerResultsCollections = cms.vstring(),
  outputBranchesToBeDropped = cms.vstring(),

  GenEventInfoProduct = cms.InputTag('generator'),
  PileupSummaryInfo = cms.InputTag('addPileupInfo'),

  doubles = cms.PSet(

    offlineFixedGridRhoFastjetAll = cms.InputTag('fixedGridRhoFastjetAll'),
  ),

  # GEN
  recoGenParticleCollections = cms.PSet(

    genp = cms.InputTag('genParticles'),
  ),

  recoGenJetCollections = cms.PSet(

    genjet = cms.InputTag('ak4GenJetsNoNu'),
  ),

  recoGenMETCollections = cms.PSet(

    genmet = cms.InputTag('genMetTrue'),
  ),

  # RECO
  recoTrackCollections = cms.PSet(

    trks = cms.InputTag('generalTracks'),
  ),

  recoVertexCollections = cms.PSet(

    pvtx = cms.InputTag('offlinePrimaryVertices'),
  ),

  # Object Cut-Selectors
  stringCutObjectSelectors = cms.PSet(

    # GEN
    genp = cms.string(
      # charm, bottom, higgs (only status < 30), and D mesons
      '((status < 30) && ('+(' || '.join(['abs(pdgId)=='+str(_tmp) for _tmp in [4, 5, 25]]))+')) ||'+\
      ' || '.join(['abs(pdgId)=='+str(_tmp) for _tmp in [411, 421, 413, 423, 415, 425, 431, 433, 435, 10411, 10421, 10413, 10423, 20413, 20423, 10431, 10433, 20433]])
    ),
    genjet = cms.string('pt > -1'),

    # RECO
    trks = cms.string('pt > -1'),
  )
)

process.TrkNTupleEndPath = cms.EndPath(process.TrkNTuple)
process.schedule_().append(process.TrkNTupleEndPath)

###
### standard options
###

# GlobalTag
from Configuration.AlCa.GlobalTag import GlobalTag
process.GlobalTag = GlobalTag(process.GlobalTag, opts.globalTag, '')

# Input source
process.source = cms.Source("PoolSource",
  fileNames = cms.untracked.vstring(opts.inputFiles),
  secondaryFileNames = cms.untracked.vstring(opts.secondaryInputFiles),
  # number of events to be skipped
  skipEvents = cms.untracked.uint32(opts.skipEvents)
)

# Select luminosity sections from .json file
if opts.lumis is not None:
  import FWCore.PythonUtilities.LumiList as LumiList
  process.source.lumisToProcess = LumiList.LumiList(filename = opts.lumis).getVLuminosityBlockRange()

# Max number of events to be processed
process.maxEvents = cms.untracked.PSet(
  input = cms.untracked.int32(opts.maxEvents)
)

# Output File
process.TFileService = cms.Service('TFileService',
  fileName = cms.string(opts.output)
)

# Options PSet
process.options = cms.untracked.PSet(
  # multi-threading settings
  numberOfThreads = cms.untracked.uint32(max(opts.numThreads, 1)),
  numberOfStreams = cms.untracked.uint32(max(opts.numStreams, 0)),
  # show cmsRun summary at job completion
  wantSummary = cms.untracked.bool(opts.wantSummary)
)

# Remove FastTimerService
if hasattr(process, 'FastTimerService'):
  del process.FastTimerService

# Remove MessageLogger
if hasattr(process, 'MessageLogger'):
  del process.MessageLogger

# Automatic addition of the customisation function from Configuration.DataProcessing.Utils
from Configuration.DataProcessing.Utils import addMonitoring 
process = addMonitoring(process)

# Add early deletion of temporary data products to reduce peak memory need
from Configuration.StandardSequences.earlyDeleteSettings_cff import customiseEarlyDelete
process = customiseEarlyDelete(process)

# Dump content of cms.Process to python file
if opts.dumpPython is not None:
  open(opts.dumpPython, 'w').write(process.dumpPython())

# Print info to stdout
if opts.verbosity > 0:
  print '--- TrackingNTuple_cfg.py ---'
  print ''
  print 'option: output =', opts.output
  print 'option: reco =', opts.reco
  print 'option: dumpPython =', opts.dumpPython
  print ''
  print 'process.GlobalTag =', process.GlobalTag.dumpPython()
  print 'process.source =', process.source.dumpPython()
  print 'process.maxEvents =', process.maxEvents.dumpPython()
  print 'process.options =', process.options.dumpPython()
  print '-------------------------------'
