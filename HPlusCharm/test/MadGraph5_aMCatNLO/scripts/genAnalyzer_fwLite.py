#!/usr/bin/env python
import os
import argparse
import glob
import array
import math
import ROOT
ROOT.PyConfig.IgnoreCommandLineOptions = True

from DataFormats.FWLite import Runs, Events, Handle

### Utilities
def colored_text(txt, keys=[]):
    _tmp_out = ''
    for _i_tmp in keys:
        _tmp_out += '\033['+_i_tmp+'m'
    _tmp_out += txt
    if len(keys) > 0: _tmp_out += '\033[0m'

    return _tmp_out

### histograms
def create_histograms():

    # bin-edges for TH1Ds and TH2Ds
    binEdges_1d = {}
    binEdges_2d = {}

    binEdges_1d['wgt_weight'] = [-2+0.01*_tmp for _tmp in range(400+1)]
    binEdges_1d['wgt_originalXWGTUP'] = [-.1+0.0001*_tmp for _tmp in range(20000+1)]
    binEdges_1d['wgt_rwgt_1'] = [-2+0.01*_tmp for _tmp in range(400+1)]
    binEdges_1d['wgt_rwgt_2'] = [-2+0.01*_tmp for _tmp in range(400+1)]

    for dir_i in [
      'Nom',
      'YC0',
      'YC1',
      'YC2',
    ]:
      binEdges_1d[dir_i+'/weight'] = [-2+0.01*_tmp for _tmp in range(400+1)]
      binEdges_1d[dir_i+'/h125_isLastCopy_pt'] = [5*_tmp for _tmp in range(100+1)]
      binEdges_1d[dir_i+'/h125_isHardProcess_pt'] = [5*_tmp for _tmp in range(100+1)]
      binEdges_1d[dir_i+'/charm_isLastCopy_pt'] = [5*_tmp for _tmp in range(100+1)]
      binEdges_1d[dir_i+'/charm_isHardProcess_pt'] = [5*_tmp for _tmp in range(100+1)]

    # TH1Ds and TH2Ds
    th1s = {}
    for h_name in binEdges_1d:
        th1s[h_name] = create_TH1D(h_name, binEdges_1d[h_name])

    th2s = {}
    for h_name in binEdges_2d:
        th2s[h_name] = create_TH2D(h_name, binEdges_2d[h_name])

    return th1s, th2s

def create_TH1D(name, binEdges):

    _binEdges_array = array.array('d', sorted(list(set(binEdges))))

    _th1d = ROOT.TH1D(name, name, len(_binEdges_array)-1, _binEdges_array)
    _th1d.SetDirectory(0)
    _th1d.Sumw2()

    return _th1d

def create_TH2D(name, binEdges):

    _binEdgesX_array = array.array('d', sorted(list(set(binEdges[0]))))
    _binEdgesY_array = array.array('d', sorted(list(set(binEdges[1]))))

    _th2d = ROOT.TH2D(name, name, len(_binEdgesX_array)-1, _binEdgesX_array, len(_binEdgesY_array)-1, _binEdgesY_array)
    _th2d.SetDirectory(0)
    _th2d.Sumw2()

    return _th2d

### Run Analysis
def analyse_run(run, handles, th1s={}, th2s={}, verbosity=False):

    if verbosity:
      print '-'*50
      print 'Run =', run.runAuxiliary().run()
      print '-'*50

    run.getByLabel('externalLHEProducer', handles['LHERunInfoProduct'])
    externalLHEProducer = handles['LHERunInfoProduct'].product()

    headerIdx = 0
    for aaaa in externalLHEProducer.headers_begin():
      headerIdx += 1
      if headerIdx > externalLHEProducer.headers_size(): break
      if aaaa == externalLHEProducer.headers_end():
        break
      for bbbb in aaaa.lines():
        print bbbb,
    del headerIdx

#    for lhew_i in externalLHEProducer.weights():
##        if verbosity:
##          print '  LHE Weight:',
##          print '  id={:}'.format(lhew_i.id),
##          print '  wgt={:>8.5f}'.format(lhew_i.wgt/wgt_originalXWGTUP)
#
#        if lhew_i.id == 'rwgt_1':
#           wgt_rwgt_1 = lhew_i.wgt/wgt_originalXWGTUP
#        elif lhew_i.id == 'rwgt_2':
#           wgt_rwgt_2 = lhew_i.wgt/wgt_originalXWGTUP
#
#    if verbosity:
#       print '  weight={:>5.9f}'.format(wgt_weight)
#       print '  originalXWGTUP={:>5.9f}'.format(wgt_originalXWGTUP)
#       print '  rwgt_1/originalXWGTUP={:>5.9f} (x originalXWGTUP -> {:>5.9f})'.format(wgt_rwgt_1, wgt_rwgt_1*wgt_originalXWGTUP)
#       print '  rwgt_2/originalXWGTUP={:>5.9f} (x originalXWGTUP -> {:>5.9f})'.format(wgt_rwgt_2, wgt_rwgt_2*wgt_originalXWGTUP)

### Event Analysis
def analyse_event(event, handles, th1s={}, th2s={}, verbosity=0):

    if verbosity > 1:
      print '-'*50
      print 'Run             =', event.eventAuxiliary().run()
      print 'LuminosityBlock =', event.eventAuxiliary().luminosityBlock()
      print 'Event           =', event.eventAuxiliary().event()
      print '-'*50

    event.getByLabel('genParticles', handles['recoGenParticles'])
    genParticles = None
    if handles['recoGenParticles'].isValid():
      genParticles = handles['recoGenParticles'].product()

    event.getByLabel('generator', handles['GenEventInfoProduct'])
    generator = handles['GenEventInfoProduct'].product()

    event.getByLabel('externalLHEProducer', handles['LHEEventProduct'])
    externalLHEProducer = handles['LHEEventProduct'].product()

    wgt_weight = generator.weight()
    th1s['wgt_weight'].Fill(wgt_weight)

    wgt_originalXWGTUP = externalLHEProducer.originalXWGTUP()
    th1s['wgt_originalXWGTUP'].Fill(wgt_originalXWGTUP)

    if verbosity > 1:
      for lhew_i in externalLHEProducer.weights():
        print '  LHE Weight (index : weight):',
        print '   {:<10} : {:>8.5f}'.format(lhew_i.id, lhew_i.wgt / wgt_originalXWGTUP)

      for genwIdx in range(len(generator.weights())):
        print '  GEN Weight (index : weight):',
        print '   {:<10} : {:>8.5f}'.format(genwIdx, generator.weights()[genwIdx])

    wgt_rwgt_1 = -999.
    wgt_rwgt_2 = -999.

    for lhew_i in externalLHEProducer.weights():
      if lhew_i.id == 'rwgt_1':
        wgt_rwgt_1 = lhew_i.wgt/wgt_originalXWGTUP
      elif lhew_i.id == 'rwgt_2':
        wgt_rwgt_2 = lhew_i.wgt/wgt_originalXWGTUP

    th1s['wgt_rwgt_1'].Fill(wgt_rwgt_1)
    th1s['wgt_rwgt_2'].Fill(wgt_rwgt_2)

    if verbosity > 0:
      print '  weight={:>5.9f}'.format(wgt_weight)
      print '  originalXWGTUP={:>5.9f}'.format(wgt_originalXWGTUP)
      print '  rwgt_1/originalXWGTUP={:>5.9f} (x originalXWGTUP -> {:>5.9f})'.format(wgt_rwgt_1, wgt_rwgt_1*wgt_originalXWGTUP)
      print '  rwgt_2/originalXWGTUP={:>5.9f} (x originalXWGTUP -> {:>5.9f})'.format(wgt_rwgt_2, wgt_rwgt_2*wgt_originalXWGTUP)

    weightDict = {
      'Nom': wgt_weight,
      'YC0': wgt_weight*wgt_rwgt_1,
      'YC1': wgt_weight*0.5*(1-wgt_rwgt_2),
      'YC2': wgt_weight*0.5*(1-2*wgt_rwgt_1+wgt_rwgt_2),
    }

    for _tmp in weightDict:
      th1s[_tmp+'/weight'].Fill(weightDict[_tmp])

    valDict = {
      'h125_isLastCopy_pt': [],
      'h125_isHardProcess_pt': [],
      'charm_isLastCopy_pt': [],
      'charm_isHardProcess_pt': [],
    }

    if genParticles is not None:
     for genp_i in genParticles:
      absPdgId = abs(genp_i.pdgId())

      if verbosity > 2:
        if absPdgId in [4, 25]:
          print '  pdgId={:>2d}'.format(genp_i.pdgId()),
          print '  (pt,eta,phi,m)={: >5.2f},{: >5.2f},{: >5.2f},{: >5.2f}'.format(genp_i.pt(), genp_i.eta(), genp_i.phi(), genp_i.mass()),
          print '  status={:>4d}'.format(genp_i.status()),
#          print '  collisionId={:>2d}'.format(genp_i.collisionId()),
#          print '  isPromptFinalState={:>2d}'.format(genp_i.isPromptFinalState()),
#          print '  isPromptDecayed={:>2d}'.format(genp_i.isPromptDecayed()),
          print '  isPrompt={:>2d}'.format(genp_i.statusFlags().isPrompt()),
          print '  isHardProcess={:>2d}'.format(genp_i.isHardProcess()),
          print '  fromHardProcessFinalState={:>2d}'.format(genp_i.fromHardProcessFinalState()),
          print '  fromHardProcessDecayed={:>2d}'.format(genp_i.fromHardProcessDecayed()),
#          print '  isDirectHardProcessTauDecayProductFinalState={:>2d}'.format(genp_i.isDirectHardProcessTauDecayProductFinalState()),
          print '  fromHardProcessBeforeFSR={:>2d}'.format(genp_i.fromHardProcessBeforeFSR()),
#          print '  isMostlyLikePythia6Status3={:>2d}'.format(genp_i.isMostlyLikePythia6Status3()),
          print '  isLastCopy={:>2d}'.format(genp_i.isLastCopy()),
          print '  isLastCopyBeforeFSR={:>2d}'.format(genp_i.isLastCopyBeforeFSR())

        if absPdgId == 25:
          if genp_i.isLastCopy():
            valDict['h125_isLastCopy_pt'] += [genp_i.pt()]
          if genp_i.isHardProcess():
            valDict['h125_isHardProcess_pt'] += [genp_i.pt()]

        elif (absPdgId == 4) and (genp_i.status() != 21):
          if genp_i.isLastCopy():
            valDict['charm_isLastCopy_pt'] += [genp_i.pt()]
          if genp_i.isHardProcess():
            valDict['charm_isHardProcess_pt'] += [genp_i.pt()]

    for val_key in valDict:
      for val_idx in range(len(valDict[val_key])):
        if (val_key == 'charm_isHardProcess_pt') and ((val_idx+1) != len(valDict[val_key])):
          continue
          for wgt_key in weightDict:
            th1s[wgt_key+'/'+val_key].Fill(valDict[val_key][val_idx], weightDict[wgt_key])

### main
if __name__ == '__main__':
   ### args
   parser = argparse.ArgumentParser()

   parser.add_argument('-i', '--inputs', dest='inputs', required=True, nargs='+', default=None,
                       help='path to input .root file(s)')

   parser.add_argument('-o', '--output', dest='output', action='store', default=None,
                       help='path to output .root file')

   parser.add_argument('-e', '--every', dest='every', action='store', type=int, default=1e2,
                       help='show progress of processing every N events')

   parser.add_argument('-s', '--skipEvents', dest='skipEvents', action='store', type=int, default=0,
                       help='index of first event to be processed (inclusive)')

   parser.add_argument('-n', '--maxEvents', dest='maxEvents', action='store', type=int, default=-1,
                       help='maximum number of events to be processed (inclusive)')

   parser.add_argument('-v', '--verbosity', dest='verbosity', action='store', type=int, default=0,
                       help='level of verbosity')

   opts, opts_unknown = parser.parse_known_args()

   ROOT.gROOT.SetBatch()
   ROOT.gErrorIgnoreLevel = ROOT.kError #kWarning

   log_prx = os.path.basename(__file__)+' -- '

   ### args validation
   INPUT_FILES = []
   for i_inpf in opts.inputs:
     i_inpf_ls = glob.glob(i_inpf)
     if len(i_inpf_ls) == 0:
       i_inpf_ls = [i_inpf]
     for i_inpf_2 in i_inpf_ls:
       i_inpfile = os.path.abspath(os.path.realpath(i_inpf_2)) if os.path.isfile(i_inpf_2) else i_inpf_2
       INPUT_FILES += [i_inpfile]

   INPUT_FILES = sorted(list(set(INPUT_FILES)))

   if len(INPUT_FILES) == 0:
     raise RuntimeError(log_prx+'empty list of input files [-i]')

   if (opts.output is not None) and os.path.exists(opts.output):
     raise RuntimeError(log_prx+'target path to output .root file already exists [-o]: '+opts.output)

   SHOW_EVERY = opts.every
   if SHOW_EVERY <= 0:
     WARNING(log_prx+'invalid (non-positive) value for option "-e/--every" ('+str(SHOW_EVERY)+'), value will be changed to 100')
     SHOW_EVERY = 1e2

   if len(opts_unknown) > 0:
     raise RuntimeError(log_prx+'unrecognized command-line arguments: '+str(opts_unknown))

   ## histograms
   th1s, th2s = create_histograms()

   nEvtProcessed = 0

   for i_inpf in INPUT_FILES:

       if opts.verbosity:
          print colored_text('[input]', ['1','94']), os.path.relpath(i_inpf)

       try:
          runs = Runs(i_inpf)
       except:
          WARNING(log_prx+'target TFile does not contain a TTree named "Runs" (file will be ignored) [-t]: '+i_inpf)
          continue

       runHandles = {
         'LHERunInfoProduct': Handle('LHERunInfoProduct'),
       }

       skipRuns = 0

       runIndex = 0
       for run in runs:
         if runIndex < skipRuns:
           continue

         if (not (runIndex % SHOW_EVERY)) and (runIndex > 0):
           print '-'*10
           print 'Run #'+str(runIndex)

         analyse_run(run=run, handles=runHandles, verbosity=opts.verbosity)
         runIndex += 1

       try:
          events = Events(i_inpf)
       except:
          WARNING(log_prx+'target TFile does not contain a TTree named "Events" (file will be ignored) [-t]: '+i_inpf)
          continue

       eventHandles = {
         'GenEventInfoProduct': Handle('GenEventInfoProduct'),
         'LHEEventProduct': Handle('LHEEventProduct'),
         'recoGenParticles': Handle('std::vector<reco::GenParticle>'),
       }

       skipEvents = 0 if opts.skipEvents < 0 else opts.skipEvents

       eventIndex = 0
       for event in events:
         if (eventIndex < skipEvents) or ((opts.maxEvents >= 0) and (nEvtProcessed >= opts.maxEvents)):
           continue

         if (not (eventIndex % SHOW_EVERY)) and (eventIndex > 0):
           print '-'*10
           print 'Event #'+str(eventIndex)

         analyse_event(event=event, handles=eventHandles, th1s=th1s, th2s=th2s, verbosity=opts.verbosity)
         nEvtProcessed += 1
         eventIndex += 1

   print '='*30
   print colored_text('Events processed =', ['1']), nEvtProcessed

   ## output file
   if opts.output is not None:
     output_dirname = os.path.dirname(os.path.abspath(opts.output))
     if not os.path.isdir(output_dirname): EXE('mkdir -p '+output_dirname)
     del output_dirname
  
     output_tfile = ROOT.TFile(opts.output, 'recreate')
     if (not output_tfile) or output_tfile.IsZombie() or output_tfile.TestBit(ROOT.TFile.kRecovered):
        raise SystemExit(1)
  
     output_tfile.cd()
  
     hEvtProcessed = create_TH1D('eventsProcessed', [0,1])
     hEvtProcessed.SetBinContent(1, nEvtProcessed)
     hEvtProcessed.SetBinError(1, math.sqrt(nEvtProcessed))
     hEvtProcessed.Write()
  
     for i_idx in sorted(th1s.keys() + th2s.keys()):
  
         output_tfile.cd()
  
         out_key = i_idx
  
         while '/' in out_key:
            slash_index = out_key.find('/')
            out_dir = out_key[:slash_index]
            out_key = out_key[slash_index+1:]
            out_dir = getattr(output_tfile, 'Get' if output_tfile.Get(out_dir) else 'mkdir')(out_dir)
            out_dir.cd()
  
         the_dict = th1s if i_idx in th1s else th2s
  
         the_dict[i_idx].SetName(out_key)
         the_dict[i_idx].SetTitle(out_key)
         the_dict[i_idx].Write()
  
     output_tfile.Close()
  
     print colored_text('[output]', ['1','94']), os.path.relpath(opts.output)
     print '='*30
