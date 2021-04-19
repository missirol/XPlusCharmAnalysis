#!/usr/bin/env python
"""
FWLite script to analyse NANOGEN(flat TTree) and HLT-Scouting (EDM) files.

Example:
> macros/fwLite_hmg.py --input-NANOGEN tmpABC/job_1/nanogen.root -i scouting_test/outputScoutingPF.root -v 2 -n 10
"""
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
    try:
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
    except:
      pass

### Event Analysis
def analyse_event(event1, event2, handles, th1s={}, th2s={}, verbosity=0):

    if verbosity > 1:
      print '-'*50
      print 'Run             =', event2.eventAuxiliary().run()
      print 'LuminosityBlock =', event2.eventAuxiliary().luminosityBlock()
      print 'Event           =', event2.eventAuxiliary().event()
      print '-'*50

    event2.getByLabel('hltScoutingEgammaPacker', handles['scoutingPhotons'])
    scoutingPhotons = handles['scoutingPhotons'].product()

    event2.getByLabel('hltScoutingTrackPacker', handles['scoutingTracks'])
    scoutingTracks = handles['scoutingTracks'].product()

    event2.getByLabel('hltScoutingPFPacker', handles['scoutingPFCands'])
    scoutingPFCands = handles['scoutingPFCands'].product()

    genPart_higgsIdx = None
    for genIdx in range(event1.nGenPart):
      if event1.GenPart_pdgId[genIdx] != 25: continue
      genPart_higgsIdx = genIdx

    genPart_rhoIdx = None
    genPart_photonIdx = None
    for genIdx in range(event1.nGenPart):
      if event1.GenPart_genPartIdxMother[genIdx] != genPart_higgsIdx: continue
      if event1.GenPart_pdgId[genIdx] == 113: genPart_rhoIdx = genIdx
      elif event1.GenPart_pdgId[genIdx] == 22: genPart_photonIdx = genIdx
      else:
        raise RuntimeError('GEN info is not as expected [1]')

    genPart_pionpIdx = None
    genPart_pionmIdx = None
    for genIdx in range(event1.nGenPart):
      if event1.GenPart_genPartIdxMother[genIdx] != genPart_rhoIdx: continue
      if event1.GenPart_pdgId[genIdx] == 211: genPart_pionpIdx = genIdx
      elif event1.GenPart_pdgId[genIdx] == -211: genPart_pionmIdx = genIdx
      elif event1.GenPart_pdgId[genIdx] == 113: genPart_rhoIdx = genIdx
      else:
        raise RuntimeError('GEN info is not as expected [2]')

    if verbosity > 1:
      print '-'*75
      print 'GEN Photon (pt, eta, phi): {:5.5f}, {:5.5f}, {:5.5f}'.format(
        event1.GenPart_pt[genPart_photonIdx],
        event1.GenPart_eta[genPart_photonIdx],
        event1.GenPart_phi[genPart_photonIdx],
      )
      print '-'*75
      for sPho_i in scoutingPhotons:
        if abs(sPho_i.eta() - event1.GenPart_eta[genPart_photonIdx]) < 0.2:
          if abs(sPho_i.phi() - event1.GenPart_phi[genPart_photonIdx]) < 0.2:
            print '  - RECO Photon (pt, eta, phi): {:5.5f}, {:5.5f}, {:5.5f}'.format(sPho_i.pt(), sPho_i.eta(), sPho_i.phi())
      print '-'*75

      print 'GEN Pion+ (pt, eta, phi): {:5.5f}, {:5.5f}, {:5.5f}'.format(
        event1.GenPart_pt[genPart_pionpIdx],
        event1.GenPart_eta[genPart_pionpIdx],
        event1.GenPart_phi[genPart_pionpIdx],
      )
      print '-'*75
      for sTrk_i in scoutingTracks:
        if abs(sTrk_i.tk_eta() - event1.GenPart_eta[genPart_pionpIdx]) < 0.2:
          if abs(sTrk_i.tk_phi() - event1.GenPart_phi[genPart_pionpIdx]) < 0.2:
            print '  - RECO Track (pt, eta, phi): {:5.5f}, {:5.5f}, {:5.5f}'.format(sTrk_i.tk_pt(), sTrk_i.tk_eta(), sTrk_i.tk_phi())
      for sPFC_i in scoutingPFCands:
        if abs(sPFC_i.eta() - event1.GenPart_eta[genPart_pionpIdx]) < 0.2:
          if abs(sPFC_i.phi() - event1.GenPart_phi[genPart_pionpIdx]) < 0.2:
            print '  - RECO PF-Cand (pt, eta, phi) [pdgId]: {:5.5f}, {:5.5f}, {:5.5f} [{:d}]'.format(sPFC_i.pt(), sPFC_i.eta(), sPFC_i.phi(), sPFC_i.pdgId())
      print '-'*75

      print 'GEN Pion- (pt, eta, phi): {:5.5f}, {:5.5f}, {:5.5f}'.format(
        event1.GenPart_pt[genPart_pionmIdx],
        event1.GenPart_eta[genPart_pionmIdx],
        event1.GenPart_phi[genPart_pionmIdx],
      )
      print '-'*75
      for sTrk_i in scoutingTracks:
        if abs(sTrk_i.tk_eta() - event1.GenPart_eta[genPart_pionmIdx]) < 0.2:
          if abs(sTrk_i.tk_phi() - event1.GenPart_phi[genPart_pionmIdx]) < 0.2:
            print '  - RECO Track (pt, eta, phi): {:5.5f}, {:5.5f}, {:5.5f}'.format(sTrk_i.tk_pt(), sTrk_i.tk_eta(), sTrk_i.tk_phi())
      for sPFC_i in scoutingPFCands:
        if abs(sPFC_i.eta() - event1.GenPart_eta[genPart_pionmIdx]) < 0.2:
          if abs(sPFC_i.phi() - event1.GenPart_phi[genPart_pionmIdx]) < 0.2:
            print '  - RECO PF-Cand (pt, eta, phi) [pdgId]: {:5.5f}, {:5.5f}, {:5.5f} [{:d}]'.format(sPFC_i.pt(), sPFC_i.eta(), sPFC_i.phi(), sPFC_i.pdgId())

### main
if __name__ == '__main__':
   ### args
   parser = argparse.ArgumentParser(
     prog='./'+os.path.basename(__file__),
     formatter_class=argparse.RawDescriptionHelpFormatter,
     description=__doc__)

   parser.add_argument('-i', '--inputs', dest='inputs', required=True, nargs='+', default=None,
                       help='path to input .root file(s)')

   parser.add_argument('--input-NANOGEN', dest='input_NANOGEN', required=True, action='store', default=None,
                       help='path to input .root file in NANOGEN format')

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

   nanogenTFile = ROOT.TFile.Open(opts.input_NANOGEN)
   nanogenTTree = nanogenTFile.Get('Events')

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
         'scoutingPhotons': Handle('std::vector<Run3ScoutingPhoton>'),
         'scoutingTracks': Handle('std::vector<Run3ScoutingTrack>'),
         'scoutingPFCands': Handle('std::vector<Run3ScoutingParticle>'),
       }

       skipEvents = 0 if opts.skipEvents < 0 else opts.skipEvents

       eventIndex = 0
       for event2 in events:
         if (eventIndex < skipEvents) or ((opts.maxEvents >= 0) and (nEvtProcessed >= opts.maxEvents)):
           continue

         if (not (eventIndex % SHOW_EVERY)) and (eventIndex > 0):
           print '-'*10
           print 'Event #'+str(eventIndex)

         for event1 in nanogenTTree:
           if event1.event != event2.eventAuxiliary().event(): continue
           if event1.luminosityBlock != event2.eventAuxiliary().luminosityBlock(): continue
           if event1.run != event2.eventAuxiliary().run(): continue
           analyse_event(event1=event1, event2=event2, handles=eventHandles, th1s=th1s, th2s=th2s, verbosity=opts.verbosity)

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
