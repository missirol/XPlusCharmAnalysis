# Ref: https://twiki.cern.ch/twiki/bin/view/CMS/HowToGenXSecAnalyzer#Running_the_GenXSecAnalyzer_on_a
import os
import glob
import FWCore.ParameterSet.Config as cms
from FWCore.ParameterSet.VarParsing import VarParsing

options = VarParsing('analysis')
options.parseArguments()

process = cms.Process('XSEC')

process.maxEvents = cms.untracked.PSet(
    input = cms.untracked.int32(options.maxEvents)
)

process.load('FWCore.MessageService.MessageLogger_cfi')
process.MessageLogger.cerr.FwkReport.reportEvery = 100000

inputFiles = []
for fblock in options.inputFiles:
  if fblock.startswith('file:'):
    fblock = fblock[5:]
  inputFiles += glob.glob(fblock)
inputFiles = sorted(list(set(['file:'+file_i if os.path.isfile(file_i) else file_i for file_i in inputFiles])))

process.source = cms.Source("PoolSource", fileNames = cms.untracked.vstring(inputFiles))
process.genXSecAnalyser = cms.EDAnalyzer("GenXSecAnalyzer")
process.genXSecAnalysisPath = cms.Path(process.genXSecAnalyser)
process.schedule = cms.Schedule(process.genXSecAnalysisPath)
