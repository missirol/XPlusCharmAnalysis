#!/usr/bin/env python
import argparse
import os
import ROOT
import re
import numpy as np

from XPlusCharmAnalysis.Core.utils.common import *
from XPlusCharmAnalysis.Core.utils.analysis.th1 import *
from XPlusCharmAnalysis.Core.utils.analysis.plot import *

def get_histo_withTheoryUnc(theTFile, theHistoKey, theBinEdges=[]):
   h0 = get_histo_from_rootfile(theTFile, 'Nominal/'+theHistoKey, theBinEdges)

   systHistos = {}
   for LHEScaleIdx in range(9):
     if LHEScaleIdx in [2, 6]: continue # skip (0.5,2) variations
     systDirName = 'LHEScale'+str(LHEScaleIdx)
     systHistos[systDirName] = get_histo_from_rootfile(theTFile, systDirName+'/'+theHistoKey, theBinEdges)

   for binIdx in range(2+h0.GetNbinsX()):
     h0_bc = h0.GetBinContent(binIdx)
     max_syst_diff = -1.
     for systKey in systHistos:
       max_syst_diff = max(max_syst_diff, abs(h0_bc - systHistos[systKey].GetBinContent(binIdx)))
     h0.SetBinError(binIdx, max_syst_diff)

   return h0

def get_GENHistos(tfilepath, xsecTimesLumi, scale_option='',normToOne=False):

   tfile = ROOT.TFile.Open(tfilepath)

   sampleHistos = {}

   # 1-bin histogram with yields before cuts
   sampleHistos['NoCuts_norm'] = get_histo_withTheoryUnc(tfile, 'NoCuts_Yield')
   sampleHistos['NoCuts_HiggsPt'] = get_histo_withTheoryUnc(tfile, 'AfterGenHggPhotonPtEtaCut_GenHiggs_pt', [])
   sampleHistos['NoCuts_HiggsEta'] = get_histo_withTheoryUnc(tfile, 'AfterGenHggPhotonPtEtaCut_GenHiggs_eta', [5])
   sampleHistos['NoCuts_nGenJets'] = get_histo_withTheoryUnc(tfile, 'AfterGenHggPhotonPtEtaCut_GenJet_n', [])
   sampleHistos['NoCuts_nCharmGenJets'] = get_histo_withTheoryUnc(tfile, 'AfterGenHggPhotonPtEtaCut_GenJetC_n', [])

   
   sampleHistos['GoodDiphoton_norm'] = get_histo_withTheoryUnc(tfile, 'AfterGenHggPhotonPtEtaCut_Yield')
   sampleHistos['GoodDiphoton_HiggsPt'] = get_histo_withTheoryUnc(tfile, 'AfterGenHggPhotonPtEtaCut_GenHiggs_pt', [])
   sampleHistos['GoodDiphoton_HiggsEta'] = get_histo_withTheoryUnc(tfile, 'AfterGenHggPhotonPtEtaCut_GenHiggs_eta', [5])
   sampleHistos['GoodDiphoton_nGenJets'] = get_histo_withTheoryUnc(tfile, 'AfterGenHggPhotonPtEtaCut_GenJet_n', [])
   sampleHistos['GoodDiphoton_nCharmGenJets'] = get_histo_withTheoryUnc(tfile, 'AfterGenHggPhotonPtEtaCut_GenJetC_n', [])

   sampleHistos['GoodDiphotonPlusCharmPt10_norm'] = get_histo_withTheoryUnc(tfile, 'HasGenHggAndCharmGenJetPt10_Yield')
   sampleHistos['GoodDiphotonPlusCharmPt10_HiggsPt'] = get_histo_withTheoryUnc(tfile, 'HasGenHggAndCharmGenJetPt10_GenHiggs_pt', [])
   sampleHistos['GoodDiphotonPlusCharmPt10_HiggsEta'] = get_histo_withTheoryUnc(tfile, 'HasGenHggAndCharmGenJetPt10_GenHiggs_eta', [5])
   sampleHistos['GoodDiphotonPlusCharmPt10_CharmGenJetPt'] = get_histo_withTheoryUnc(tfile, 'HasGenHggAndCharmGenJetPt10_GenJetC0_pt', [])
   sampleHistos['GoodDiphotonPlusCharmPt10_CharmGenJetEta'] = get_histo_withTheoryUnc(tfile, 'HasGenHggAndCharmGenJetPt10_GenJetC0_eta', [5])

   sampleHistos['GoodDiphotonPlusCharmPt25_norm'] = get_histo_withTheoryUnc(tfile, 'HasGenHggAndCharmGenJetPt25_Yield')
   sampleHistos['GoodDiphotonPlusCharmPt25_HiggsPt'] = get_histo_withTheoryUnc(tfile, 'HasGenHggAndCharmGenJetPt25_GenHiggs_pt', [])
   sampleHistos['GoodDiphotonPlusCharmPt25_HiggsEta'] = get_histo_withTheoryUnc(tfile, 'HasGenHggAndCharmGenJetPt25_GenHiggs_eta', [5])
   sampleHistos['GoodDiphotonPlusCharmPt25_CharmGenJetPt'] = get_histo_withTheoryUnc(tfile, 'HasGenHggAndCharmGenJetPt25_GenJetC0_pt', [])
   sampleHistos['GoodDiphotonPlusCharmPt25_CharmGenJetEta'] = get_histo_withTheoryUnc(tfile, 'HasGenHggAndCharmGenJetPt25_GenJetC0_eta', [5])

   # sum-of-weights (assuming input file accounts for the full MC sample)
   h_normFactors = get_histo_from_rootfile(tfile, 'eventsProcessedWeighted')
   sampleHistos['NORM'] = get_histo_from_rootfile(tfile, 'eventsProcessedWeighted')

   # conversion factor: MC-events -> expected events in Data
   yieldFactor = xsecTimesLumi / h_normFactors.GetBinContent(1)
   
   # normalise all histograms to target luminosity
   for _tmp in sampleHistos:
     sampleHistos[_tmp].Scale(yieldFactor, scale_option)
     #for binIdx in range(2+sampleHistos[_tmp].GetNbinsX()):
     #  sampleHistos[_tmp].SetBinError(binIdx, sampleHistos[_tmp].GetBinContent(binIdx)*yieldFactor)

   if normToOne:
     for _tmp in sampleHistos:
       sampleHistos[_tmp].Scale(1./sampleHistos[_tmp].Integral(0,-1))

   # close input file
   tfile.Close()

   return sampleHistos

def get_GENHistos_Stat(tfilepath, xsecTimesLumi, scale_option='',normToOne=False):

   tfile = ROOT.TFile.Open(tfilepath)

   sampleHistos = {}

   # 1-bin histogram with yields before cuts
   sampleHistos['NoCuts_norm'] = get_histo_from_rootfile(tfile, 'Nominal/'+'NoCuts_Yield')
   sampleHistos['NoCuts_HiggsPt'] = get_histo_from_rootfile(tfile, 'Nominal/'+'AfterGenHggPhotonPtEtaCut_GenHiggs_pt', [])
   sampleHistos['NoCuts_HiggsEta'] = get_histo_from_rootfile(tfile, 'Nominal/'+'AfterGenHggPhotonPtEtaCut_GenHiggs_eta', [5])
   sampleHistos['NoCuts_nGenJets'] = get_histo_from_rootfile(tfile, 'Nominal/'+'AfterGenHggPhotonPtEtaCut_GenJet_n', [])
   sampleHistos['NoCuts_nCharmGenJets'] = get_histo_from_rootfile(tfile, 'Nominal/'+'AfterGenHggPhotonPtEtaCut_GenJetC_n', [])

   
   sampleHistos['GoodDiphoton_norm'] = get_histo_from_rootfile(tfile, 'Nominal/'+'AfterGenHggPhotonPtEtaCut_Yield')
   sampleHistos['GoodDiphoton_HiggsPt'] = get_histo_from_rootfile(tfile, 'Nominal/'+'AfterGenHggPhotonPtEtaCut_GenHiggs_pt', [])
   sampleHistos['GoodDiphoton_HiggsEta'] = get_histo_from_rootfile(tfile, 'Nominal/'+'AfterGenHggPhotonPtEtaCut_GenHiggs_eta', [5])
   sampleHistos['GoodDiphoton_nGenJets'] = get_histo_from_rootfile(tfile, 'Nominal/'+'AfterGenHggPhotonPtEtaCut_GenJet_n', [])
   sampleHistos['GoodDiphoton_nCharmGenJets'] = get_histo_from_rootfile(tfile, 'Nominal/'+'AfterGenHggPhotonPtEtaCut_GenJetC_n', [])

   sampleHistos['GoodDiphotonPlusCharmPt10_norm'] = get_histo_from_rootfile(tfile, 'Nominal/'+'HasGenHggAndCharmGenJetPt10_Yield')
   sampleHistos['GoodDiphotonPlusCharmPt10_HiggsPt'] = get_histo_from_rootfile(tfile, 'Nominal/'+'HasGenHggAndCharmGenJetPt10_GenHiggs_pt', [])
   sampleHistos['GoodDiphotonPlusCharmPt10_HiggsEta'] = get_histo_from_rootfile(tfile, 'Nominal/'+'HasGenHggAndCharmGenJetPt10_GenHiggs_eta', [5])
   sampleHistos['GoodDiphotonPlusCharmPt10_CharmGenJetPt'] = get_histo_from_rootfile(tfile, 'Nominal/'+'HasGenHggAndCharmGenJetPt10_GenJetC0_pt', [])
   sampleHistos['GoodDiphotonPlusCharmPt10_CharmGenJetEta'] = get_histo_from_rootfile(tfile, 'Nominal/'+'HasGenHggAndCharmGenJetPt10_GenJetC0_eta', [5])

   sampleHistos['GoodDiphotonPlusCharmPt25_norm'] = get_histo_from_rootfile(tfile, 'Nominal/'+'HasGenHggAndCharmGenJetPt25_Yield')
   sampleHistos['GoodDiphotonPlusCharmPt25_HiggsPt'] = get_histo_from_rootfile(tfile, 'Nominal/'+'HasGenHggAndCharmGenJetPt25_GenHiggs_pt', [])
   sampleHistos['GoodDiphotonPlusCharmPt25_HiggsEta'] = get_histo_from_rootfile(tfile, 'Nominal/'+'HasGenHggAndCharmGenJetPt25_GenHiggs_eta', [5])
   sampleHistos['GoodDiphotonPlusCharmPt25_CharmGenJetPt'] = get_histo_from_rootfile(tfile, 'Nominal/'+'HasGenHggAndCharmGenJetPt25_GenJetC0_pt', [])
   sampleHistos['GoodDiphotonPlusCharmPt25_CharmGenJetEta'] = get_histo_from_rootfile(tfile, 'Nominal/'+'HasGenHggAndCharmGenJetPt25_GenJetC0_eta', [5])

   # sum-of-weights (assuming input file accounts for the full MC sample)
   h_normFactors = get_histo_from_rootfile(tfile, 'eventsProcessedWeighted')
   sampleHistos['NORM'] = get_histo_from_rootfile(tfile, 'eventsProcessedWeighted')

   # conversion factor: MC-events -> expected events in Data
   yieldFactor = xsecTimesLumi / h_normFactors.GetBinContent(1)
   
   # normalise all histograms to target luminosity
   for _tmp in sampleHistos:
     sampleHistos[_tmp].Scale(yieldFactor, scale_option)
     #for binIdx in range(2+sampleHistos[_tmp].GetNbinsX()):
     #  sampleHistos[_tmp].SetBinError(binIdx, sampleHistos[_tmp].GetBinContent(binIdx)*yieldFactor)

   if normToOne:
     for _tmp in sampleHistos:
       sampleHistos[_tmp].Scale(1./sampleHistos[_tmp].Integral(0,-1))

   # close input file
   tfile.Close()

   return sampleHistos

##
## main
##
if __name__ == '__main__':
   ### args
   parser = argparse.ArgumentParser(
    prog='./'+os.path.basename(__file__),
    formatter_class=argparse.RawDescriptionHelpFormatter,
    description=__doc__)

   parser.add_argument('-i', '--input-dirs', dest='input_dirs', nargs='+', default=[], required=True,
                       help='list of paths to input directories')

   parser.add_argument('-o', '--output-dir', dest='output_dir', action='store', default=None, required=True,
                       help='path to output directory')

   parser.add_argument('-e', '--exts', dest='exts', nargs='+', default=['pdf', 'png', 'root'],
                       help='list of extensions for output file(s)')

   parser.add_argument('-d', '--dry-run', dest='dry_run', action='store_true', default=False,
                       help='enable dry-run mode')

   parser.add_argument('-v', '--verbosity', dest='verbosity', nargs='?', type=int, default=0, const=1,
                       help='level of verbosity (default: 0)')

   opts, opts_unknown = parser.parse_known_args()
   ### ----

   log_prx = os.path.basename(__file__)+' -- '

   if len(opts_unknown) > 0:
     KILL(log_prx+'unsupported command-line arguments: '+str(opts_unknown))

   # input directories
   INPUT_DIRS = []
   for i_opt in opts.input_dirs:
     if not os.path.isdir(i_opt):
       if opts.verbosity > 0:
         WARNING(log+'input argument is not a valid directory (will be ignored): '+i_opt)
       continue
     INPUT_DIRS += [os.path.abspath(i_opt)]
   INPUT_DIRS = list(set(INPUT_DIRS))

   if len(INPUT_DIRS) == 0:
     KILL(log_prx+'found no valid input directories [-i]: '+str(INPUT_DIRS))
   elif len(INPUT_DIRS) != 1:
     KILL(log_prx+'found more than 1 valid input directory (not supported) [-i]: '+str(INPUT_DIRS))

   INPUT_DIR = INPUT_DIRS[0]

   # output directory
   if os.path.exists(opts.output_dir):
     KILL(log_prx+'target output directory already exists [-o]: '+str(opts.output_dir))

   OUTPUT_DIR = opts.output_dir

   # extensions of output files
   EXTS = list(set(opts.exts))

   # BR: HiggsToGammaGamma
   BR = 0.00227

   # Integrated Luminosity
   LUMI = 1e5 # 100/fb

   # Normalise all histograms to unit integral
   NORM_TO_ONE = False
   XSEC = True
  
   mcLabels = [
     '3FS_MuRFScaleDynX0p25_PSScaleDynX0p25',
     '3FS_MuRFScaleDynX0p50_PSScaleDynX0p50',
     '3FS_MuRFScaleDynX0p50_PSScaleDynX1p00',
     '3FS_MuRFScaleDynX1p00_PSScaleDynX1p00',
     '3FS_MuRFScaleDynX1p50_PSScaleDynX1p50',
     '3FS_MuRFScaleDynX2p00_PSScaleDynX2p00',

     '3FS_MuRFScaleFixedV01_PSScaleDynX0p50',
     '3FS_MuRFScaleFixedV01_PSScaleDynX1p00',

     '4FS_MuRFScaleDynX0p25_PSScaleDynX0p25',
     '4FS_MuRFScaleDynX0p50_PSScaleDynX0p50',
     '4FS_MuRFScaleDynX0p50_PSScaleDynX1p00',
     '4FS_MuRFScaleDynX1p00_PSScaleDynX1p00',
     '4FS_MuRFScaleDynX1p50_PSScaleDynX1p50',
     '4FS_MuRFScaleDynX2p00_PSScaleDynX2p00',

     '4FS_MuRFScaleFixedV01_PSScaleDynX0p50',
     '4FS_MuRFScaleFixedV01_PSScaleDynX1p00',
   ]

   histos_scale = {}
   histos_stat  = {}
   Rplot_scale  = {}
   Rplot_stat   = {}

   Xhistos = {
     'XSections_4FS_stat' : {
        'NoCuts_norm' : [ROOT.TH1F(), ROOT.TH1F()],
        'GoodDiphoton_norm' : [ROOT.TH1F(), ROOT.TH1F()],
        'GoodDiphotonPlusCharmPt10_norm' : [ROOT.TH1F(), ROOT.TH1F()],
        'GoodDiphotonPlusCharmPt25_norm' : [ROOT.TH1F(), ROOT.TH1F()],
     },
     'XSections_3FS' : {
        'NoCuts_norm' : [ROOT.TH1F(), ROOT.TH1F()],                            #Xsect histo, Xsection ratio histo
        'GoodDiphoton_norm' : [ROOT.TH1F(), ROOT.TH1F()],
        'GoodDiphotonPlusCharmPt10_norm' : [ROOT.TH1F(), ROOT.TH1F()],
        'GoodDiphotonPlusCharmPt25_norm' : [ROOT.TH1F(), ROOT.TH1F()],
        },
     'XSections_4FS' : {
        'NoCuts_norm' : [ROOT.TH1F(), ROOT.TH1F()],
        'GoodDiphoton_norm' : [ROOT.TH1F(), ROOT.TH1F()],
        'GoodDiphotonPlusCharmPt10_norm' : [ROOT.TH1F(), ROOT.TH1F()],
        'GoodDiphotonPlusCharmPt25_norm' : [ROOT.TH1F(), ROOT.TH1F()],
     },
     'XSections_3FS_stat' : {
        'NoCuts_norm' : [ROOT.TH1F(), ROOT.TH1F()],
        'GoodDiphoton_norm' : [ROOT.TH1F(), ROOT.TH1F()],
        'GoodDiphotonPlusCharmPt10_norm' : [ROOT.TH1F(), ROOT.TH1F()],
        'GoodDiphotonPlusCharmPt25_norm' : [ROOT.TH1F(), ROOT.TH1F()],
        },
   }

   legendDict = {
     '3FS_MuRFScaleDynX0p25_PSScaleDynX0p25': '3FS (#mu=H_{T}/2*0.25, R_{sh}=H_{T}/2*0.25)',
     '3FS_MuRFScaleDynX0p50_PSScaleDynX0p50': '3FS (#mu=H_{T}/2*0.5,  R_{sh}=H_{T}/2*0.5)',
     '3FS_MuRFScaleDynX0p50_PSScaleDynX1p00': '3FS (#mu=H_{T}/2*0.5,  R_{sh}=H_{T}/2*1)',
     '3FS_MuRFScaleDynX1p00_PSScaleDynX1p00': '3FS (#mu=H_{T}/2*1,    R_{sh}=H_{T}/2*1)',
     '3FS_MuRFScaleDynX1p50_PSScaleDynX1p50': '3FS (#mu=H_{T}/2*1.5,  R_{sh}=H_{T}/2*1.5)',
     '3FS_MuRFScaleDynX2p00_PSScaleDynX2p00': '3FS (#mu=H_{T}/2*2,    R_{sh}=H_{T}/2*2)',

     '3FS_MuRFScaleFixedV01_PSScaleDynX0p50': '3FS (#mu=Fixed, R_{sh}=H_{T}/2*0.5)',
     '3FS_MuRFScaleFixedV01_PSScaleDynX1p00': '3FS (#mu=Fixed, R_{sh}=H_{T}/2*1)',

     '4FS_MuRFScaleDynX0p25_PSScaleDynX0p25': '4FS (#mu=H_{T}/2*0.25, R_{sh}=H_{T}/2*0.25)',
     '4FS_MuRFScaleDynX0p50_PSScaleDynX0p50': '4FS (#mu=H_{T}/2*0.5,  R_{sh}=H_{T}/2*0.5)',
     '4FS_MuRFScaleDynX0p50_PSScaleDynX1p00': '4FS (#mu=H_{T}/2*0.5,  R_{sh}=H_{T}/2*1)',
     '4FS_MuRFScaleDynX1p00_PSScaleDynX1p00': '4FS (#mu=H_{T}/2*1,    R_{sh}=H_{T}/2*1)',
     '4FS_MuRFScaleDynX1p50_PSScaleDynX1p50': '4FS (#mu=H_{T}/2*1.5,  R_{sh}=H_{T}/2*1.5)',
     '4FS_MuRFScaleDynX2p00_PSScaleDynX2p00': '4FS (#mu=H_{T}/2*2,    R_{sh}=H_{T}/2*2)',

     '4FS_MuRFScaleFixedV01_PSScaleDynX0p50': '4FS (#mu=Fixed, R_{sh}=H_{T}/2*0.5)',
     '4FS_MuRFScaleFixedV01_PSScaleDynX1p00': '4FS (#mu=Fixed, R_{sh}=H_{T}/2*1)',

     'XSections_3FS'                        : '3FS_scale',
     'XSections_4FS'                        : '4FS_scale',
     'XSections_3FS_stat'                   : '3FS_stat',
     'XSections_4FS_stat'                   : '4FS_stat',

     '3FS_MuRFScaleDynX0p25_PSScaleDynX0p25_ratio': '3/4 (#mu=H_{T}/2*0.25, R_{sh}=H_{T}/2*0.25)',
     '3FS_MuRFScaleDynX0p50_PSScaleDynX0p50_ratio': '3/4 (#mu=H_{T}/2*0.5,  R_{sh}=H_{T}/2*0.5)',
     '3FS_MuRFScaleDynX0p50_PSScaleDynX1p00_ratio': '3/4 (#mu=H_{T}/2*0.5,  R_{sh}=H_{T}/2*1)',
     '3FS_MuRFScaleDynX1p00_PSScaleDynX1p00_ratio': '3/4 (#mu=H_{T}/2*1,    R_{sh}=H_{T}/2*1)',
     '3FS_MuRFScaleDynX1p50_PSScaleDynX1p50_ratio': '3/4 (#mu=H_{T}/2*1.5,  R_{sh}=H_{T}/2*1.5)',
     '3FS_MuRFScaleDynX2p00_PSScaleDynX2p00_ratio': '3/4 (#mu=H_{T}/2*2,    R_{sh}=H_{T}/2*2)',

     '3FS_MuRFScaleFixedV01_PSScaleDynX0p50_ratio': '3/4 (#mu=Fixed, R_{sh}=H_{T}/2*0.5)',
     '3FS_MuRFScaleFixedV01_PSScaleDynX1p00_ratio': '3/4 (#mu=Fixed, R_{sh}=H_{T}/2*1)',
   }
#%%
   for key in Xhistos:
     for norm in Xhistos[key]:
       Xhistos[key][norm][0] = ROOT.TH1F(key+norm, key+norm, 8, 0, 8)
       Xhistos[key][norm][1] = ROOT.TH1F(key+norm+'ratio', key+norm+'ratio', 8, 0, 8)
   i3, i4 = 1, 1
#%%

   for mcLabel in mcLabels:
     mcXSec = None
     xsecLogFilePath = os.path.join(INPUT_DIR, 'HPlusCharmGENVal_'+mcLabel+'_genXSecAn.txt')
     with open(xsecLogFilePath, 'r') as xsecLogFile:
       for logFileLine in xsecLogFile.readlines():
         if 'After matching: total cross section =' in logFileLine:
           mcXSec = float(logFileLine[len('After matching: total cross section ='):].split()[0])
           break

     if mcXSec == None:
       KILL(log_prx+'failed to find cross-section value in .txt file: '+xsecLogFilePath)

     histos_scale[mcLabel] = get_GENHistos     (os.path.join(INPUT_DIR, 'HPlusCharmGENVal_'+mcLabel+'_hggPlusCharmGENLevelV2.root'), mcXSec * BR * LUMI, '', normToOne=NORM_TO_ONE)
     histos_stat[mcLabel]  = get_GENHistos_Stat(os.path.join(INPUT_DIR, 'HPlusCharmGENVal_'+mcLabel+'_hggPlusCharmGENLevelV2.root'), mcXSec * BR * LUMI, '', normToOne=NORM_TO_ONE)
     Rplot_scale[mcLabel]  = get_GENHistos     (os.path.join(INPUT_DIR, 'HPlusCharmGENVal_'+mcLabel+'_hggPlusCharmGENLevelV2.root'), mcXSec * BR * LUMI, '', normToOne=NORM_TO_ONE)
     Rplot_stat[mcLabel]   = get_GENHistos_Stat(os.path.join(INPUT_DIR, 'HPlusCharmGENVal_'+mcLabel+'_hggPlusCharmGENLevelV2.root'), mcXSec * BR * LUMI, '', normToOne=NORM_TO_ONE)

     
     labels = re.split('3FS |4FS ', legendDict[mcLabel]) # Fill X-Section comparison plot, in each entry of the dictionary there are 2 plots to do the ratio
     if mcLabel.split('_')[0] == '3FS':
        for key in Xhistos:
          for norm in Xhistos[key]:
            for Xhisto in Xhistos['XSections_3FS'][norm]:      Xhisto.SetBinContent(i3, histos_scale[mcLabel][norm].GetBinContent(1))
            for Xhisto in Xhistos['XSections_3FS_stat'][norm]: Xhisto.SetBinContent(i3, histos_stat [mcLabel][norm].GetBinContent(1))
            
            for Xhisto in Xhistos['XSections_3FS'][norm]:      Xhisto.SetBinError(i3, histos_scale[mcLabel][norm].GetBinError(1))
            for Xhisto in Xhistos['XSections_3FS_stat'][norm]: Xhisto.SetBinError(i3, histos_stat [mcLabel][norm].GetBinError(1))
            
            for Xhisto in Xhistos['XSections_3FS'][norm]:      Xhisto.GetXaxis().SetBinLabel(i3, labels[1])
            for Xhisto in Xhistos['XSections_3FS_stat'][norm]: Xhisto.GetXaxis().SetBinLabel(i3, labels[1])
        i3 = i3 + 1
     if mcLabel.split('_')[0] == '4FS':
        for key in Xhistos:
          for norm in Xhistos[key]:
            for Xhisto in Xhistos['XSections_4FS'][norm]:      Xhisto.SetBinContent(i4, histos_scale[mcLabel][norm].GetBinContent(1))
            for Xhisto in Xhistos['XSections_4FS_stat'][norm]: Xhisto.SetBinContent(i4, histos_stat [mcLabel][norm].GetBinContent(1))
            
            for Xhisto in Xhistos['XSections_4FS'][norm]:      Xhisto.SetBinError(i4, histos_scale[mcLabel][norm].GetBinError(1))
            for Xhisto in Xhistos['XSections_4FS_stat'][norm]: Xhisto.SetBinError(i4, histos_stat [mcLabel][norm].GetBinError(1))
            
            for Xhisto in Xhistos['XSections_4FS'][norm]:      Xhisto.GetXaxis().SetBinLabel(i4, labels[1])
            for Xhisto in Xhistos['XSections_4FS_stat'][norm]: Xhisto.GetXaxis().SetBinLabel(i4, labels[1])
        i4 = i4 + 1


   ############################## PRINT OUT XSECT INFO ###############################
#%%
   print '-'*150
   print ' {:45} | {:17} | {:17} | {:17} | {:17}'.format('XSections (x1e5 pb)' if XSEC else 'Event Yields (100/fb)' , 'No GEN Cuts', '2 Photons ("H(gg)")', 'H(gg) + 1 C-Jet (10 GeV)', 'H(gg) + 1 C-Jet (25 GeV)')
   print '-'*150
   for mcLabel in mcLabels:
     NoCuts_val = histos_scale[mcLabel]['NoCuts_norm'].GetBinContent(1)
     NoCuts_err = histos_scale[mcLabel]['NoCuts_norm'].GetBinError(1)

     GoodDiphoton_val = histos_scale[mcLabel]['GoodDiphoton_norm'].GetBinContent(1)
     GoodDiphoton_err = histos_scale[mcLabel]['GoodDiphoton_norm'].GetBinError(1)

     GoodDiphotonPlusCharmPt10_val = histos_scale[mcLabel]['GoodDiphotonPlusCharmPt10_norm'].GetBinContent(1)
     GoodDiphotonPlusCharmPt10_err = histos_scale[mcLabel]['GoodDiphotonPlusCharmPt10_norm'].GetBinError(1)

     GoodDiphotonPlusCharmPt25_val = histos_scale[mcLabel]['GoodDiphotonPlusCharmPt25_norm'].GetBinContent(1)
     GoodDiphotonPlusCharmPt25_err = histos_scale[mcLabel]['GoodDiphotonPlusCharmPt25_norm'].GetBinError(1)

     print ' {:45} | {: >6.1f} +/- {: >6.1f} |  {: >6.2f} +/- {: >6.2f}  |    {: >6.2f} +/- {: >6.2f}     |    {: >6.2f} +/- {: >6.2f}'.format(
       legendDict[mcLabel],
       NoCuts_val*1e5/LUMI, NoCuts_err*1e5/LUMI,
       GoodDiphoton_val*1e5/LUMI, GoodDiphoton_err*1e5/LUMI,
       GoodDiphotonPlusCharmPt10_val*1e5/LUMI, GoodDiphotonPlusCharmPt10_err*1e5/LUMI,
       GoodDiphotonPlusCharmPt25_val*1e5/LUMI, GoodDiphotonPlusCharmPt25_err*1e5/LUMI,
     )
   print '-'*150
#%%
   if NORM_TO_ONE:
     titleY = 'Fraction of Events'  
   else:
     titleY = 'd#sigma/dx [pb]' if XSEC else 'Events' 

   range_norm = 1/LUMI     
   plotKeyDict = {
     'NoCuts_norm': [';;'+titleY, [0, 1e-5/0.00227*BR*LUMI, 7, 30e-5/0.00227*BR*LUMI]],                                        #Label: ['title; x title; ytitle', [xlow, ylow, xmax, ymax]],
     'GoodDiphoton_norm': [';;'+titleY, [0, 1e-5/0.00227*BR*LUMI, 7, 20e-5/0.00227*BR*LUMI]], 
     'GoodDiphotonPlusCharmPt10_norm': [';;'+titleY, [0, 0.001e-5/0.00227*BR*LUMI, 7, 7e-5/0.00227*BR*LUMI]], 
     'GoodDiphotonPlusCharmPt25_norm': [';;'+titleY, [0, 0.001e-5/0.00227*BR*LUMI, 7, 7e-5/0.00227*BR*LUMI]], 

     'NoCuts_HiggsPt': [';GEN Higgs p_{T} [GeV];'+titleY, [0, 0.001e-5/0.00227*BR*LUMI, 200, 3.5e-5/0.00227*BR*LUMI]],
     'NoCuts_HiggsEta': [';GEN Higgs #eta;'+titleY, [-6, 0.001e-5/0.00227*BR*LUMI, 6, 1.5e-5/0.00227*BR*LUMI]],
     'NoCuts_nGenJets': [';Number of GEN Jets;'+titleY, [0, 0.001e-5/0.00227*BR*LUMI, 10, 8e-5/0.00227*BR*LUMI]],
     'NoCuts_nCharmGenJets': [';Number of GEN Charm Jets;'+titleY, [0, 0.001e-5/0.00227*BR*LUMI, 10, 15e-5/0.00227*BR*LUMI]],

     'GoodDiphoton_HiggsPt': [';GEN Higgs p_{T} [GeV];'+titleY, [0, 0.001e-5/0.00227*BR*LUMI, 200, 3.5e-5/0.00227*BR*LUMI]],
     'GoodDiphoton_HiggsEta': [';GEN Higgs #eta;'+titleY, [-6, 0.001e-5/0.00227*BR*LUMI, 6, 1.5e-5/0.00227*BR*LUMI]],
     'GoodDiphoton_nGenJets': [';Number of GEN Jets;'+titleY, [0, 0.001e-5/0.00227*BR*LUMI, 10, 8e-5/0.00227*BR*LUMI]],
     'GoodDiphoton_nCharmGenJets': [';Number of GEN Charm Jets;'+titleY, [0, 0.001e-5/0.00227*BR*LUMI, 10, 15e-5/0.00227*BR*LUMI]],

     'GoodDiphotonPlusCharmPt10_HiggsPt': [';GEN Higgs p_{T} [GeV];'+titleY, [0, 0.001e-5/0.00227*BR*LUMI, 200, 1.0e-5/0.00227*BR*LUMI]],
     'GoodDiphotonPlusCharmPt10_HiggsEta': [';GEN Higgs #eta;'+titleY, [-6, 0.001e-5/0.00227*BR*LUMI, 6, 1.0e-5/0.00227*BR*LUMI]],
     'GoodDiphotonPlusCharmPt10_CharmGenJetPt': [';Charm GenJet p_{T} [GeV];'+titleY, [0, 0.001e-5/0.00227*BR*LUMI, 200, 1.8e-5/0.00227*BR*LUMI]],
     'GoodDiphotonPlusCharmPt10_CharmGenJetEta': [';Charm GenJet #eta;'+titleY, [-6, 0.001e-5/0.00227*BR*LUMI, 6, 1.0e-5/0.00227*BR*LUMI]],

     'GoodDiphotonPlusCharmPt25_HiggsPt': [';GEN Higgs p_{T} [GeV];'+titleY, [0, 0.001e-5/0.00227*BR*LUMI, 200, 0.4e-5/0.00227*BR*LUMI]],
     'GoodDiphotonPlusCharmPt25_HiggsEta': [';GEN Higgs #eta;'+titleY, [-6, 0.001e-5/0.00227*BR*LUMI, 6, 0.4e-5/0.00227*BR*LUMI]],
     'GoodDiphotonPlusCharmPt25_CharmGenJetPt': [';Charm GenJet p_{T} [GeV];'+titleY, [0, 0.001e-5/0.00227*BR*LUMI, 200, 0.6e-5/0.00227*BR*LUMI]],
     'GoodDiphotonPlusCharmPt25_CharmGenJetEta': [';Charm GenJet #eta;'+titleY, [-6, 0.001e-5/0.00227*BR*LUMI, 6, 0.4e-5/0.00227*BR*LUMI]],
   }

   if NORM_TO_ONE:
     plotKeyDict['GoodDiphoton_HiggsPt'][1] = [0, 0.001, 200, 0.25]
     plotKeyDict['GoodDiphoton_HiggsEta'][1] = [-6, 0.001, 6, 0.15]
     plotKeyDict['GoodDiphoton_nGenJets'][1] = [0, 0.001, 10, 0.5]
     plotKeyDict['GoodDiphoton_nCharmGenJets'][1] = [0, 0.001, 10, 1.3]

     plotKeyDict['GoodDiphotonPlusCharmPt10_HiggsPt'][1] = [0, 0.001, 200, 0.15]
     plotKeyDict['GoodDiphotonPlusCharmPt10_HiggsEta'][1] = [-6, 0.001, 6, 0.2]
     plotKeyDict['GoodDiphotonPlusCharmPt10_CharmGenJetPt'][1] = [0, 0.001, 200, 0.4]
     plotKeyDict['GoodDiphotonPlusCharmPt10_CharmGenJetEta'][1] = [-6, 0.001, 6, 0.2]

     plotKeyDict['GoodDiphotonPlusCharmPt25_HiggsPt'][1] = [0, 0.001, 200, 0.15]
     plotKeyDict['GoodDiphotonPlusCharmPt25_HiggsEta'][1] = [-6, 0.001, 6, 0.2]
     plotKeyDict['GoodDiphotonPlusCharmPt25_CharmGenJetPt'][1] = [0, 0.001, 200, 0.4]
     plotKeyDict['GoodDiphotonPlusCharmPt25_CharmGenJetEta'][1] = [-6, 0.001, 6, 0.2]

   plotTypeDict = {
     ## Comparisons for mu_R/F choice (for a given FS)
     '3FS_Dynamic': [
       ('3FS_MuRFScaleDynX0p25_PSScaleDynX0p25', ROOT.kAzure-4,  ROOT.kAzure-4),  # Histo mc sample, marker color, fill color
       ('3FS_MuRFScaleDynX0p50_PSScaleDynX0p50', ROOT.kAzure-2,  ROOT.kAzure-2),
       ('3FS_MuRFScaleDynX0p50_PSScaleDynX1p00', ROOT.kAzure,    ROOT.kAzure),
       ('3FS_MuRFScaleDynX1p00_PSScaleDynX1p00', ROOT.kBlue-4,   ROOT.kBlue-4),
       ('3FS_MuRFScaleDynX1p50_PSScaleDynX1p50', ROOT.kBlue+1,   ROOT.kBlue+1),
       ('3FS_MuRFScaleDynX2p00_PSScaleDynX2p00', ROOT.kBlue+2,   ROOT.kBlue+2),
       ('3FS_MuRFScaleFixedV01_PSScaleDynX0p50', ROOT.kCyan+2, ROOT.kCyan+2),
     ],

     '4FS_Dynamic': [
       ('4FS_MuRFScaleDynX0p25_PSScaleDynX0p25', ROOT.kRed-7, ROOT.kRed-7),
       ('4FS_MuRFScaleDynX0p50_PSScaleDynX0p50', ROOT.kRed+0, ROOT.kRed+0),
       ('4FS_MuRFScaleDynX0p50_PSScaleDynX1p00', ROOT.kRed-9, ROOT.kRed-9),
       ('4FS_MuRFScaleDynX1p00_PSScaleDynX1p00', ROOT.kRed+1, ROOT.kRed+1),
       ('4FS_MuRFScaleDynX1p50_PSScaleDynX1p50', ROOT.kRed+2, ROOT.kRed+2),
       ('4FS_MuRFScaleDynX2p00_PSScaleDynX2p00', ROOT.kRed+3, ROOT.kRed+3),
       ('4FS_MuRFScaleFixedV01_PSScaleDynX0p50', ROOT.kOrange+2, ROOT.kOrange+2),
     ],

     '3FS_ScaleFixed': [
       ('3FS_MuRFScaleFixedV01_PSScaleDynX0p50', ROOT.kCyan+2, ROOT.kCyan+2),
       ('3FS_MuRFScaleFixedV01_PSScaleDynX1p00', ROOT.kCyan+4, ROOT.kCyan+4),
     ],

     '4FS_ScaleFixed': [
       ('4FS_MuRFScaleFixedV01_PSScaleDynX0p50', ROOT.kOrange+2, ROOT.kOrange+2),
       ('4FS_MuRFScaleFixedV01_PSScaleDynX1p00', ROOT.kOrange+1, ROOT.kOrange+1),
     ],

     'PS_Comparison_3FS_fixed': [
       ('3FS_MuRFScaleFixedV01_PSScaleDynX0p50', ROOT.kCyan+2, ROOT.kCyan+2),
       ('3FS_MuRFScaleFixedV01_PSScaleDynX1p00', ROOT.kCyan+4, ROOT.kCyan+4),
     ],

     'PS_Comparison_3FS_dynamic': [
       ('3FS_MuRFScaleDynX0p50_PSScaleDynX0p50', ROOT.kAzure-2,  ROOT.kAzure-2),
       ('3FS_MuRFScaleDynX0p50_PSScaleDynX1p00', ROOT.kAzure,    ROOT.kAzure),
     ],

     'PS_Comparison_3FS': [
       ('3FS_MuRFScaleDynX0p50_PSScaleDynX0p50', ROOT.kAzure-2,  ROOT.kAzure-2),
       ('3FS_MuRFScaleDynX0p50_PSScaleDynX1p00', ROOT.kAzure,    ROOT.kAzure),
       ('3FS_MuRFScaleFixedV01_PSScaleDynX0p50', ROOT.kCyan+2, ROOT.kCyan+2),
       ('3FS_MuRFScaleFixedV01_PSScaleDynX1p00', ROOT.kCyan+4, ROOT.kCyan+4),
     ],

     'PS_Comparison_4FS': [
       ('4FS_MuRFScaleFixedV01_PSScaleDynX0p50', ROOT.kOrange+2, ROOT.kOrange+2),
       ('4FS_MuRFScaleFixedV01_PSScaleDynX1p00', ROOT.kOrange+1, ROOT.kOrange+1),
       ('4FS_MuRFScaleDynX0p50_PSScaleDynX0p50', ROOT.kRed+0, ROOT.kRed+0),
       ('4FS_MuRFScaleDynX0p50_PSScaleDynX1p00', ROOT.kRed-9, ROOT.kRed-9),
     ],

     'PS_Comparison_4FS_fixed': [
       ('4FS_MuRFScaleFixedV01_PSScaleDynX0p50', ROOT.kOrange+2, ROOT.kOrange+2),
       ('4FS_MuRFScaleFixedV01_PSScaleDynX1p00', ROOT.kOrange+1, ROOT.kOrange+1),
     ],

     'PS_Comparison_4FS_dynamic': [
       ('4FS_MuRFScaleDynX0p50_PSScaleDynX0p50', ROOT.kRed+0, ROOT.kRed+0),
       ('4FS_MuRFScaleDynX0p50_PSScaleDynX1p00', ROOT.kRed-9, ROOT.kRed-9),
     ],

     '3vs4FS_Comparison_Nominal': [
       ('4FS_MuRFScaleDynX0p50_PSScaleDynX0p50', ROOT.kRed+0, ROOT.kRed+0),
       ('4FS_MuRFScaleFixedV01_PSScaleDynX0p50', ROOT.kOrange+2, ROOT.kOrange+2),
       ('3FS_MuRFScaleDynX0p50_PSScaleDynX0p50', ROOT.kAzure-2,  ROOT.kAzure-2),
       ('3FS_MuRFScaleFixedV01_PSScaleDynX0p50', ROOT.kCyan+2, ROOT.kCyan+2),
     ],

     '3vs4FS_Comparison_Best': [
       ('4FS_MuRFScaleDynX0p25_PSScaleDynX0p25', ROOT.kRed-7, ROOT.kRed-7),
       ('4FS_MuRFScaleFixedV01_PSScaleDynX0p50', ROOT.kOrange+2, ROOT.kOrange+2),
       ('3FS_MuRFScaleDynX0p25_PSScaleDynX0p25', ROOT.kAzure-4,  ROOT.kAzure-4),
       ('3FS_MuRFScaleFixedV01_PSScaleDynX0p50', ROOT.kCyan+2, ROOT.kCyan+2),
     ],

     ## Comparisons mu_R/F set equal to PS-RefScale
     'XSection_vs_scales': [
       ('XSections_4FS_stat', ROOT.kRed+1,  ROOT.kRed+1),
       ('XSections_3FS_stat', ROOT.kBlue+0, ROOT.kBlue+0),
       ('XSections_4FS',      ROOT.kRed+1,  ROOT.kRed+1),
       ('XSections_3FS',      ROOT.kBlue+0, ROOT.kBlue+0),
     ],

     '3over4FS_Comparison': [
       (('3FS_MuRFScaleDynX0p25_PSScaleDynX0p25', '4FS_MuRFScaleDynX0p25_PSScaleDynX0p25', ROOT.kRed+2,  ROOT.kRed+2,  ROOT.kAzure-4,  ROOT.kAzure-4 )),
       (('3FS_MuRFScaleDynX0p50_PSScaleDynX0p50', '4FS_MuRFScaleDynX0p50_PSScaleDynX0p50', ROOT.kRed+0,  ROOT.kRed+0,  ROOT.kAzure-2,  ROOT.kAzure-2 )),
       #(('3FS_MuRFScaleDynX1p00_PSScaleDynX1p00', '4FS_MuRFScaleDynX1p00_PSScaleDynX1p00', ROOT.kBlue-4, ROOT.kBlue-4, ROOT.kRed+1,    ROOT.kRed+1   )),
       (('3FS_MuRFScaleFixedV01_PSScaleDynX0p50', '4FS_MuRFScaleFixedV01_PSScaleDynX0p50', ROOT.kCyan+2, ROOT.kCyan+2, ROOT.kOrange+2, ROOT.kOrange+2)),
     ],

     '3over4FS_PS_Comparison': [
       (('3FS_MuRFScaleDynX0p50_PSScaleDynX0p50', '4FS_MuRFScaleDynX0p50_PSScaleDynX0p50', ROOT.kRed+0,    ROOT.kRed+0,    ROOT.kAzure-2,  ROOT.kAzure-2 )),
       (('3FS_MuRFScaleDynX0p50_PSScaleDynX1p00', '4FS_MuRFScaleDynX0p50_PSScaleDynX1p00', ROOT.kAzure,    ROOT.kAzure,    ROOT.kRed-9,    ROOT.kRed-9 )),
       (('3FS_MuRFScaleFixedV01_PSScaleDynX1p00', '4FS_MuRFScaleFixedV01_PSScaleDynX1p00', ROOT.kOrange+2, ROOT.kOrange+2, ROOT.kRed+1,    ROOT.kRed+1   )),
       (('3FS_MuRFScaleFixedV01_PSScaleDynX0p50', '4FS_MuRFScaleFixedV01_PSScaleDynX0p50', ROOT.kCyan+2,   ROOT.kCyan+2,   ROOT.kOrange+2, ROOT.kOrange+2)),
     ],
   }

   ROOT.gROOT.SetBatch()
   ROOT.TGaxis.SetMaxDigits(4)

   firstPlot = True

   histos = (histos_scale, histos_stat)
   Rplots = (Rplot_scale,  Rplot_stat)

   for plotKey in plotKeyDict:
     plotTitle = plotKeyDict[plotKey][0]
     plotRanges = plotKeyDict[plotKey][1]

     for plotType in plotTypeDict:
       SAVE = False

       canvas = ROOT.TCanvas('canvas', 'canvas', 750, 750)
       canvas.cd()
       canvas.SetGrid(1,1)

       canvas.SetTopMargin(0.10)
       canvas.SetBottomMargin(0.15)
       canvas.SetRightMargin(0.05)
       canvas.SetLeftMargin(0.15)

       if (plotType != 'XSection_vs_scales' and '3over4FS' not in plotType):
        pad1Ylow   = 0.3
        pad1Bmarg  = 0.005
        pad2Bmarg  = 0.25
       elif ('3over4FS' in plotType):
        pad1Ylow   = 0.02
        pad1Bmarg  = 0.25
        pad2Bmarg  = 0.005
       else:
        pad1Ylow   = 0.5
        pad1Bmarg  = 0.005
        pad2Bmarg  = 0.5

       pad1   = ROOT.TPad("pad1",   "pad1",   0, pad1Ylow, 1, 1.0)
       pad1.SetBottomMargin(pad1Bmarg) 
       pad1.SetGridx()
       pad1.SetGridy()
       pad1.Draw()
       pad1.cd()
       canvas.cd()

       pad2   = ROOT.TPad("pad2",   "pad2",   0, 0.03, 1, pad1Ylow)
       pad2.SetTopMargin(0.05)
       pad2.SetBottomMargin(pad2Bmarg)
       pad2.SetGridx() 
       pad2.Draw()
       pad2.cd()

       leg = ROOT.TLegend(0.5, 0.7, 0.95, 0.9)
       leg.SetFillColor(0)

       if '3over4FS' not in plotType:
         for (histoKey, color1, color2) in plotTypeDict[plotType]:
          if plotType != 'XSection_vs_scales': 
            SAVE = True
            canvas.cd()
            pad1.cd()
            for histo in histos:
              histo[histoKey][plotKey].SetLineWidth(2)
              histo[histoKey][plotKey].SetLineColor(color1)
              histo[histoKey][plotKey].SetMarkerSize(0.)
              histo[histoKey][plotKey].SetMarkerColor(color1)
              histo[histoKey][plotKey].SetStats(0)
              histo[histoKey][plotKey].SetTitle(plotTitle)
              histo[histoKey][plotKey].GetYaxis().SetRangeUser(plotRanges[1], plotRanges[3])
              histo[histoKey][plotKey].GetXaxis().SetRangeUser(plotRanges[0], plotRanges[2])
            histos_scale[histoKey][plotKey].Draw('hist,e0,same')
            histos_stat[histoKey][plotKey].SetFillColorAlpha(color2, 0.35)
            histos_stat[histoKey][plotKey].Draw('e3,same')
            #print histoKey, plotKey, histo[histoKey][plotKey].Integral(0,-1)
            canvas.cd()
            pad2.cd()
            Rplot_scale[histoKey][plotKey] = histos_scale[histoKey][plotKey].Clone('ratio_scale_'+histoKey+plotKey+plotType)
            Rplot_scale[histoKey][plotKey].Divide(histos_scale[plotTypeDict[plotType][0][0]][plotKey])
            Rplot_stat [histoKey][plotKey] = histos_stat[histoKey][plotKey].Clone('ratio_stat_'+histoKey+plotKey+plotType)
            Rplot_stat [histoKey][plotKey].Divide(histos_stat[plotTypeDict[plotType][0][0]][plotKey])
            for binIdx in range (2+Rplot_scale[histoKey][plotKey].GetNbinsX()):
              binErr = histos_scale[histoKey][plotKey].GetBinError(binIdx)
              scale  = histos_scale[plotTypeDict[plotType][0][0]][plotKey].GetBinContent(binIdx)
              Rplot_scale[histoKey][plotKey].SetBinError(binIdx, binErr/scale if scale != 0 else 0)
              binErr = histos_stat[histoKey][plotKey].GetBinError(binIdx)
              Rplot_stat [histoKey][plotKey].SetBinError(binIdx, binErr/scale if scale != 0 else 0)
            for Rplot in Rplots:
              Rplot[histoKey][plotKey].SetLineWidth(2)
              Rplot[histoKey][plotKey].SetLineColor(color1)
              Rplot[histoKey][plotKey].SetMarkerSize(0.)
              Rplot[histoKey][plotKey].SetMarkerColor(color1)
              Rplot[histoKey][plotKey].SetStats(0)
            
              Rplot[histoKey][plotKey].SetTitle(plotTitle)
              Rplot[histoKey][plotKey].GetYaxis().SetTitle('ratio') 
              Rplot[histoKey][plotKey].GetXaxis().SetTitleSize(0.08)
              Rplot[histoKey][plotKey].GetXaxis().SetLabelSize(0.07)
              Rplot[histoKey][plotKey].GetYaxis().SetLabelSize(0.07)
              Rplot[histoKey][plotKey].GetXaxis().SetTitleOffset(1.1)
              Rplot[histoKey][plotKey].GetYaxis().SetTitleSize(0.07)
              Rplot[histoKey][plotKey].GetYaxis().SetTitleOffset(0.5)
              Rplot[histoKey][plotKey].GetYaxis().SetRangeUser(0, 3)
              Rplot[histoKey][plotKey].GetYaxis().SetLimits(0, 3)
              Rplot[histoKey][plotKey].GetXaxis().SetRangeUser(plotRanges[0], plotRanges[2])
              #Rplot[histoKey][plotKey].GetXaxis().SetLimits(plotRanges[0], plotRanges[2])
  
            Rplot_scale[histoKey][plotKey].Draw('hist,e0,same')
            Rplot_stat [histoKey][plotKey].SetFillColorAlpha(color2,0.35)
            Rplot_stat [histoKey][plotKey].Draw('e3,same')
            #leg.AddEntry(Rplot_scale[histoKey][plotKey], legendDict[histoKey], 'le')
            leg.AddEntry(histos_scale[histoKey][plotKey], legendDict[histoKey], 'le')
          elif plotKey.split('_')[1] == 'norm' and plotType == 'XSection_vs_scales' :
            SAVE = True
            canvas.cd()
            pad1.cd()
            Xhistos[histoKey][plotKey][0].SetTitle(';;inclusive #sigma [pb]' if plotKey == 'NoCuts_norm' else ';;exclusive #sigma [pb]')
            Xhistos[histoKey][plotKey][0].GetYaxis().SetTitleSize(0.037)
            Xhistos[histoKey][plotKey][0].GetYaxis().SetLabelSize(0.03)
            Xhistos[histoKey][plotKey][0].GetYaxis().SetTitleOffset(1)
            Xhistos[histoKey][plotKey][0].SetLineWidth(2)
            Xhistos[histoKey][plotKey][0].SetLineColor(color1)
            Xhistos[histoKey][plotKey][0].SetMarkerSize(0.)
            Xhistos[histoKey][plotKey][0].SetMarkerColor(color1)
            Xhistos[histoKey][plotKey][0].SetStats(0)

            canvas.cd()
            pad2.cd()
            Xhistos[histoKey][plotKey][1].Divide(Xhistos['XSections_4FS'][plotKey][0])
            for binIdx in range (2+Xhistos[histoKey][plotKey][1].GetNbinsX()):          # Adjusting errors
              binErr = Xhistos[histoKey][plotKey][0].GetBinError(binIdx)
              scale  = Xhistos['XSections_4FS'][plotKey][0].GetBinContent(binIdx)
              Xhistos[histoKey][plotKey][1].SetBinError(binIdx, binErr/scale if scale != 0 else 0)
            Xhistos[histoKey][plotKey][1].SetTitle(';;ratio')
            Xhistos[histoKey][plotKey][1].GetYaxis().SetTitleSize(0.04)
            Xhistos[histoKey][plotKey][1].GetYaxis().SetLabelSize(0.035)
            Xhistos[histoKey][plotKey][1].GetYaxis().SetTitleOffset(1)
            Xhistos[histoKey][plotKey][1].SetLineWidth(2)
            Xhistos[histoKey][plotKey][1].SetLineColor(color1)
            Xhistos[histoKey][plotKey][1].SetMarkerSize(0.)
            Xhistos[histoKey][plotKey][1].SetMarkerColor(color1)
            Xhistos[histoKey][plotKey][1].SetStats(0)
            if histoKey == 'XSections_4FS_stat':
              canvas.cd()
              pad1.cd()
              #Xhistos[histoKey][plotKey][0].SetFillColorAlpha(color2, 0.4)
              Xhistos[histoKey][plotKey][0].Draw('hist,e0')
              canvas.cd()
              pad2.cd()
              #Xhistos[histoKey][plotKey][1].SetFillColorAlpha(color2, 0.4)
              Xhistos[histoKey][plotKey][1].Draw('hist,e0')
              Xhistos[histoKey][plotKey][0].GetXaxis().SetLabelSize(0.027)
              Xhistos[histoKey][plotKey][0].GetXaxis().SetLabelOffset(0.005)
              Xhistos[histoKey][plotKey][0].GetYaxis().SetRangeUser(plotRanges[1], plotRanges[3])
              Xhistos[histoKey][plotKey][1].GetXaxis().SetLabelSize(0.057)
              Xhistos[histoKey][plotKey][1].GetXaxis().SetLabelOffset(0.005)
              Xhistos[histoKey][plotKey][1].GetXaxis().LabelsOption('v')
              Xhistos[histoKey][plotKey][1].GetYaxis().SetRangeUser(0, 3)
              leg.AddEntry(Xhistos[histoKey][plotKey][0], legendDict[histoKey], 'le')
            else:
              
              if 'XSections_4FS_stat' != histoKey and 'XSections_3FS_stat' != histoKey:
                canvas.cd()
                pad1.cd()
                Xhistos[histoKey][plotKey][0].SetFillColorAlpha(color2, 0.4)
                Xhistos[histoKey][plotKey][0].Draw('e3,same')
                canvas.cd()
                pad2.cd()
                Xhistos[histoKey][plotKey][1].SetFillColorAlpha(color2, 0.4)
                Xhistos[histoKey][plotKey][1].Draw('e3,same')
                leg.AddEntry(Xhistos[histoKey][plotKey][0], legendDict[histoKey], 'f')
              else:
                canvas.cd()
                pad1.cd()
                Xhistos[histoKey][plotKey][0].Draw('hist,e0,same')
                canvas.cd()
                pad2.cd()
                Xhistos[histoKey][plotKey][1].Draw('hist,e0,same')
                leg.AddEntry(Xhistos[histoKey][plotKey][0], legendDict[histoKey], 'le')
            canvas.cd()
            pad1.cd()
            l = ROOT.TLine(6, plotRanges[1], 6, plotRanges[3])
            lu2 = ROOT.TLine(2, plotRanges[1], 2, plotRanges[3])
            lu3 = ROOT.TLine(3, plotRanges[1], 3, plotRanges[3])
            lu2.SetLineStyle(9)
            lu3.SetLineStyle(9)
            l.Draw('same')
            lu2.Draw('same')
            lu3.Draw('same')
            canvas.cd()
            pad2.cd()
            l2 = ROOT.TLine(6, 0, 6, 3)
            l3 = ROOT.TLine(2, 0, 2, 3)
            l4 = ROOT.TLine(3, 0, 3, 3)
            l3.SetLineStyle(9)
            l4.SetLineStyle(9)
            l2.Draw('same')
            l3.Draw('same')
            l4.Draw('same')
  
       elif '3over4FS' in plotType:
        SAVE = True
       
        for (histoKey1, histoKey2, color1, color2, color3, color4) in plotTypeDict[plotType]:
          Rplot_scale[histoKey1][plotKey] = histos_scale[histoKey1][plotKey].Clone('ratio_scale2_'+histoKey1+plotKey+plotType)
          Rplot_stat [histoKey1][plotKey] = histos_stat[histoKey1][plotKey].Clone('ratio_stat2_'+histoKey1+plotKey+plotType)
          tmpHistSc1_  = histos_scale[histoKey1][plotKey].Clone('tmpsc_')
          tmpHistSt1_  = histos_stat [histoKey1][plotKey].Clone('tmpst_')
          tmpHistSc2_  = histos_scale[histoKey2][plotKey].Clone('tmpsc_')
          tmpHistSt2_  = histos_stat [histoKey2][plotKey].Clone('tmpst_')
          for Rplot in Rplots:
            if 'HiggsPt' in plotKey or 'JetPt' in plotKey:  
              Rplot[histoKey1][plotKey].Rebin(2)
              Rplot[histoKey2][plotKey].Rebin(2)
          if 'HiggsPt' in plotKey or 'JetPt' in plotKey:    
            tmpHistSc1_.Rebin(2)
            tmpHistSt1_.Rebin(2)
            tmpHistSc2_.Rebin(2)
            tmpHistSt2_.Rebin(2)

          Rplot_scale[histoKey1][plotKey].Divide(tmpHistSc2_)
          Rplot_stat [histoKey1][plotKey].Divide(tmpHistSc2_)
          for binIdx in range (2+Rplot_scale[histoKey1][plotKey].GetNbinsX()):
              binErr = tmpHistSc1_.GetBinError(binIdx) 
              scale  = tmpHistSc2_.GetBinContent(binIdx)
              Rplot_scale[histoKey1][plotKey].SetBinError(binIdx, binErr/scale if scale != 0 else 0)
              binErr = tmpHistSt1_.GetBinError(binIdx) 
              scale  = tmpHistSt2_.GetBinContent(binIdx)
              Rplot_stat [histoKey1][plotKey].SetBinError(binIdx, binErr/scale if scale != 0 else 0)
          for Rplot in Rplots:
            Rplot[histoKey1][plotKey].SetLineWidth(2)
            Rplot[histoKey1][plotKey].SetLineColor(color1)
            Rplot[histoKey1][plotKey].SetMarkerSize(0.)
            Rplot[histoKey1][plotKey].SetMarkerColor(color1)
            Rplot[histoKey1][plotKey].SetStats(0)
          
            Rplot[histoKey1][plotKey].SetTitle(plotTitle)
            Rplot[histoKey1][plotKey].GetYaxis().SetTitle('ratio') 
            Rplot[histoKey1][plotKey].GetXaxis().SetTitleSize(0.04)
            Rplot[histoKey1][plotKey].GetXaxis().SetLabelSize(0.03)
            Rplot[histoKey1][plotKey].GetYaxis().SetLabelSize(0.03)
            Rplot[histoKey1][plotKey].GetXaxis().SetTitleOffset(1.1)
            Rplot[histoKey1][plotKey].GetYaxis().SetTitleSize(0.04)
            Rplot[histoKey1][plotKey].GetYaxis().SetTitleOffset(0.9)
            Rplot[histoKey1][plotKey].GetYaxis().SetRangeUser(0, 3)
            Rplot[histoKey1][plotKey].GetYaxis().SetLimits(0, 3)
            Rplot[histoKey1][plotKey].GetXaxis().SetRangeUser(plotRanges[0], plotRanges[2])
            Rplot[histoKey1][plotKey].GetXaxis().SetLimits(plotRanges[0], plotRanges[2])
          canvas.cd()
          pad1.cd()
          Rplot_scale[histoKey1][plotKey].Draw('hist,e0,same')
          Rplot_stat [histoKey1][plotKey].SetFillColorAlpha(color2,0.35)
          Rplot_stat [histoKey1][plotKey].Draw('e3,same')

          l = ROOT.TLine(plotRanges[0], 1, plotRanges[2], 1)
          l.Draw('same')
          leg.AddEntry(Rplot_scale[histoKey1][plotKey], legendDict[histoKey1+'_ratio'], 'le')
          #leg.AddEntry(histos_scale[histoKey1][plotKey], legendDict[histoKey], 'le')

#       hmin, hmax = 1e6, 0.0001
#       for histoIdx, htmp in enumerate(histo_ls):
#         hmin, hmax = min(hmin, htmp.GetMinimum()), max(hmax, htmp.GetMaximum())
#       hmin = max(hmin, 0.1)
#       h0.GetYaxis().SetRangeUser(0.8*hmin, 1.2*hmax)
       canvas.cd()
       pad1.cd()
       leg.Draw('same')

       #label1 = get_pavetext(0.15, 0.91, 0.50, 0.99, 0.05, '')#'MC: H(#gamma#gamma)+c')
       #label1.SetFillColor(0)
       #label1.SetTextAlign(12)
       #label1.Draw('same')

       label2 = get_pavetext(0.6, 0.91, 0.95, 0.99, 0.05, str(int(LUMI/1e3))+' fb^{-1} (13 TeV)' if not XSEC else '')
       label2.SetFillColor(0)
       label2.SetTextAlign(32)
       if plotType != '3over4FS_Comparison':
         label2.Draw('same')

       if firstPlot:
         MKDIRP(OUTPUT_DIR)
         firstPlot = False

       canvas.SetLogx(0)
       canvas.SetLogy(0)
       for _tmpExt in EXTS:
         if SAVE:
           canvas.SaveAs(os.path.join(OUTPUT_DIR, plotKey+'_'+plotType+'.'+_tmpExt))
           
       if '3over4FS' not in plotType:
         pad1.SetLogx(0)
         pad1.SetLogy(1)
         #pad1.SetRangeUser(0.01, 5.*plotRanges[3])
         for _tmpExt in EXTS:
           if SAVE:
             canvas.SaveAs(os.path.join(OUTPUT_DIR, plotKey+'_'+plotType+'_logY.'+_tmpExt))

       canvas.Close()
