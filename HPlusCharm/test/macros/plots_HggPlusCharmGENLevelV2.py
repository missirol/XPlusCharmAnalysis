#!/usr/bin/env python
import argparse
import os
import ROOT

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

def get_GENHistos(tfilepath, xsecTimesLumi, normToOne=False):

   tfile = ROOT.TFile.Open(tfilepath)

   sampleHistos = {}

   # 1-bin histogram with yields before cuts
   sampleHistos['NoCuts_norm'] = get_histo_withTheoryUnc(tfile, 'NoCuts_Yield')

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

   # conversion factor: MC-events -> expected events in Data
   yieldFactor = xsecTimesLumi / h_normFactors.GetBinContent(1)

   # normalise all histograms to target luminosity
   for _tmp in sampleHistos:
     sampleHistos[_tmp].Scale(yieldFactor)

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

   mcLabels = [
     '3FS_ScaleDynam',
     '3FS_ScaleDynam_PSScale0p50',
     '3FS_ScaleDynam_PSScale0p25',

     '3FS_ScaleFixed',
     '3FS_ScaleFixed_PSScaleFixed',

     '4FS_ScaleDynam',
     '4FS_ScaleDynam_FXFX',
     '4FS_ScaleDynam_FXFX_PSScale0p50',
     '4FS_ScaleDynam_FXFX_PSScale0p25',

     '4FS_ScaleFixed',
     '4FS_ScaleFixed_FXFX',
     '4FS_ScaleFixed_FXFX_PSScaleFixed',
   ]

   histos = {}
   for mcLabel in mcLabels:
     mcXSec = None
     xsecLogFilePath = os.path.join(INPUT_DIR, 'hc_'+mcLabel+'_genXSecAn.txt')
     with open(xsecLogFilePath, 'r') as xsecLogFile:
       for logFileLine in xsecLogFile.readlines():
         if 'After matching: total cross section =' in logFileLine:
           mcXSec = float(logFileLine[len('After matching: total cross section ='):].split()[0])
           break

     if mcXSec == None:
       KILL(log_prx+'failed to find cross-section value in .txt file: '+xsecLogFilePath)

     histos[mcLabel] = get_GENHistos(os.path.join(INPUT_DIR, 'hc_'+mcLabel+'_hggPlusCharmGENLevelV2.root'), mcXSec * BR * LUMI, normToOne=NORM_TO_ONE)

   legendDict = {
     '3FS_ScaleDynam': '3FS (#mu=H_{T}/4, R_{sh}=H_{T}/2)',
     '3FS_ScaleDynam_PSScale0p50': '3FS (#mu=H_{T}/4, R_{sh}=H_{T}/4)',
     '3FS_ScaleDynam_PSScale0p25': '3FS (#mu=H_{T}/4, R_{sh}=H_{T}/8)',

     '3FS_ScaleFixed': '3FS (#mu=Fixed, R_{sh}=H_{T}/2)',
     '3FS_ScaleFixed_PSScaleFixed': '3FS (#mu=Fixed=R_{sh})',

     '4FS_ScaleDynam': '4FS (#mu=H_{T}/4, R_{sh}=H_{T}/2)',
     '4FS_ScaleDynam_FXFX': '4FS FXFX (#mu=H_{T}/4, R_{sh}=H_{T}/2)',
     '4FS_ScaleDynam_FXFX_PSScale0p50': '4FS FXFX (#mu=H_{T}/4, R_{sh}=H_{T}/4)',
     '4FS_ScaleDynam_FXFX_PSScale0p25': '4FS FXFX (#mu=H_{T}/4, R_{sh}=H_{T}/8)',

     '4FS_ScaleFixed': '4FS (#mu=Fixed, R_{sh}=H_{T}/2)',
     '4FS_ScaleFixed_FXFX': '4FS FXFX (#mu=Fixed, R_{sh}=H_{T}/2)',
     '4FS_ScaleFixed_FXFX_PSScaleFixed': '4FS FXFX (#mu=Fixed=R_{sh})',
   }

   print '-'*150
   print ' {:45} | {:17} | {:17} | {:17} | {:17}'.format('Event Yields (100/fb)', 'No GEN Cuts', '2 Photons ("H(gg)")', 'H(gg) + 1 C-Jet (10 GeV)', 'H(gg) + 1 C-Jet (25 GeV)')
   print '-'*150
   for mcLabel in mcLabels:
     NoCuts_val = histos[mcLabel]['NoCuts_norm'].GetBinContent(1)
     NoCuts_err = histos[mcLabel]['NoCuts_norm'].GetBinError(1)

     GoodDiphoton_val = histos[mcLabel]['GoodDiphoton_norm'].GetBinContent(1)
     GoodDiphoton_err = histos[mcLabel]['GoodDiphoton_norm'].GetBinError(1)

     GoodDiphotonPlusCharmPt10_val = histos[mcLabel]['GoodDiphotonPlusCharmPt10_norm'].GetBinContent(1)
     GoodDiphotonPlusCharmPt10_err = histos[mcLabel]['GoodDiphotonPlusCharmPt10_norm'].GetBinError(1)

     GoodDiphotonPlusCharmPt25_val = histos[mcLabel]['GoodDiphotonPlusCharmPt25_norm'].GetBinContent(1)
     GoodDiphotonPlusCharmPt25_err = histos[mcLabel]['GoodDiphotonPlusCharmPt25_norm'].GetBinError(1)

     print ' {:45} | {: >6.1f} +/- {: >6.1f} |  {: >6.2f} +/- {: >6.2f}  |    {: >6.2f} +/- {: >6.2f}     |    {: >6.2f} +/- {: >6.2f}'.format(
       legendDict[mcLabel],
       NoCuts_val, NoCuts_err,
       GoodDiphoton_val, GoodDiphoton_err,
       GoodDiphotonPlusCharmPt10_val, GoodDiphotonPlusCharmPt10_err,
       GoodDiphotonPlusCharmPt25_val, GoodDiphotonPlusCharmPt25_err,
     )
   print '-'*150

   titleY = 'Fraction of Events' if NORM_TO_ONE else 'Events'

   plotKeyDict = {
     'GoodDiphoton_HiggsPt': [';GEN Higgs p_{T} [GeV];'+titleY, [0, 0.001, 200, 3.5]],
     'GoodDiphoton_HiggsEta': [';GEN Higgs #eta;'+titleY, [-6, 0.001, 6, 1.5]],
     'GoodDiphoton_nGenJets': [';Number of GEN Jets;'+titleY, [0, 0.001, 10, 8]],
     'GoodDiphoton_nCharmGenJets': [';Number of GEN Charm Jets;'+titleY, [0, 0.001, 10, 15]],

     'GoodDiphotonPlusCharmPt10_HiggsPt': [';GEN Higgs p_{T} [GeV];'+titleY, [0, 0.001, 200, 1.0]],
     'GoodDiphotonPlusCharmPt10_HiggsEta': [';GEN Higgs #eta;'+titleY, [-6, 0.001, 6, 1.0]],
     'GoodDiphotonPlusCharmPt10_CharmGenJetPt': [';Charm GenJet p_{T} [GeV];'+titleY, [0, 0.001, 200, 1.8]],
     'GoodDiphotonPlusCharmPt10_CharmGenJetEta': [';Charm GenJet #eta;'+titleY, [-6, 0.001, 6, 1.0]],

     'GoodDiphotonPlusCharmPt25_HiggsPt': [';GEN Higgs p_{T} [GeV];'+titleY, [0, 0.001, 200, 0.4]],
     'GoodDiphotonPlusCharmPt25_HiggsEta': [';GEN Higgs #eta;'+titleY, [-6, 0.001, 6, 0.4]],
     'GoodDiphotonPlusCharmPt25_CharmGenJetPt': [';Charm GenJet p_{T} [GeV];'+titleY, [0, 0.001, 200, 0.6]],
     'GoodDiphotonPlusCharmPt25_CharmGenJetEta': [';Charm GenJet #eta;'+titleY, [-6, 0.001, 6, 0.4]],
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
     '3FS': [
       ('3FS_ScaleDynam', ROOT.kOrange+1, ROOT.kOrange-9),
       ('3FS_ScaleFixed', ROOT.kBlue, ROOT.kAzure-8),
     ],

     '4FS': [
       ('4FS_ScaleDynam', ROOT.kGreen+1, ROOT.kGreen-8),
       ('4FS_ScaleDynam_FXFX', ROOT.kViolet-4, ROOT.kMagenta-10),
       ('4FS_ScaleFixed', ROOT.kBlack, ROOT.kGray-2),
       ('4FS_ScaleFixed_FXFX', ROOT.kRed, ROOT.kRed-2),
     ],

     ## Comparisons for FS choice (for a given mu_R/F choice)
     'Fixed': [
       ('3FS_ScaleFixed', ROOT.kBlue, ROOT.kAzure-8),
       ('4FS_ScaleFixed', ROOT.kBlack, ROOT.kGray-2),
       ('4FS_ScaleFixed_FXFX', ROOT.kRed, ROOT.kRed-2),
     ],

     'Dynam': [
       ('3FS_ScaleDynam', ROOT.kOrange+1, ROOT.kOrange-9),
       ('4FS_ScaleDynam', ROOT.kGreen+1, ROOT.kGreen-8),
       ('4FS_ScaleDynam_FXFX', ROOT.kViolet-4, ROOT.kMagenta-10),
     ],

     ## Comparisons for PS Reference Scale (for a given FS and choice of mu_R/F)
     '3FS_ScaleDynam': [
       ('3FS_ScaleDynam', ROOT.kBlack, ROOT.kGray-2),
       ('3FS_ScaleDynam_PSScale0p50', ROOT.kRed, ROOT.kRed-2),
       ('3FS_ScaleDynam_PSScale0p25', ROOT.kBlue, ROOT.kAzure-8),
     ],

     '3FS_ScaleFixed': [
       ('3FS_ScaleFixed', ROOT.kBlack, ROOT.kGray-2),
       ('3FS_ScaleFixed_PSScaleFixed', ROOT.kRed, ROOT.kRed-2),
     ],

     '4FS_ScaleDynam': [
       ('4FS_ScaleDynam', ROOT.kGray, ROOT.kGray-2),
       ('4FS_ScaleDynam_FXFX', ROOT.kBlack, ROOT.kGray-2),
       ('4FS_ScaleDynam_FXFX_PSScale0p50', ROOT.kRed, ROOT.kRed-2),
       ('4FS_ScaleDynam_FXFX_PSScale0p25', ROOT.kBlue, ROOT.kAzure-8),
     ],

     '4FS_ScaleFixed': [
       ('4FS_ScaleFixed', ROOT.kGray, ROOT.kGray-2),
       ('4FS_ScaleFixed_FXFX', ROOT.kBlack, ROOT.kGray-2),
       ('4FS_ScaleFixed_FXFX_PSScaleFixed', ROOT.kRed, ROOT.kRed-2),
     ],

     ## Comparisons mu_R/F set equal to PS-RefScale
     'muRFEqualToPSRef': [
       ('3FS_ScaleFixed_PSScaleFixed', ROOT.kGray, ROOT.kGray-2),
       ('3FS_ScaleDynam_PSScale0p50', ROOT.kBlack, ROOT.kGray-2),
       ('4FS_ScaleFixed_FXFX_PSScaleFixed', ROOT.kRed, ROOT.kRed-2),
       ('4FS_ScaleDynam_FXFX_PSScale0p50', ROOT.kBlue, ROOT.kAzure-8),
     ],
   }

   ROOT.gROOT.SetBatch()
   ROOT.TGaxis.SetMaxDigits(4)

   firstPlot = True

   for plotKey in plotKeyDict:
     plotTitle = plotKeyDict[plotKey][0]
     plotRanges = plotKeyDict[plotKey][1]

     for plotType in plotTypeDict:

       canvas = ROOT.TCanvas('canvas', 'canvas', 750, 750)
       canvas.cd()
       canvas.SetGrid(1,1)

       canvas.SetTopMargin(0.10)
       canvas.SetBottomMargin(0.15)
       canvas.SetRightMargin(0.05)
       canvas.SetLeftMargin(0.15)

       h0 = canvas.DrawFrame(plotRanges[0], plotRanges[1], plotRanges[2], plotRanges[3])
       h0.SetTitle(plotTitle)
       h0.GetXaxis().SetTitleSize(0.05)
       h0.GetXaxis().SetTitleOffset(1.2)
       h0.GetYaxis().SetTitleSize(0.05)
       h0.GetYaxis().SetTitleOffset(1.4)

       leg = ROOT.TLegend(0.5, 0.7, 0.95, 0.9)
       leg.SetFillColor(0)

       for (histoKey, color1, color2) in plotTypeDict[plotType]:
         histos[histoKey][plotKey].SetLineWidth(2)
         histos[histoKey][plotKey].SetLineColor(color1)
         histos[histoKey][plotKey].SetMarkerSize(0.)
         histos[histoKey][plotKey].SetMarkerColor(color1)
         histos[histoKey][plotKey].SetFillStyle(0)
         histos[histoKey][plotKey].SetFillColor(color2)
         histos[histoKey][plotKey].SetStats(0)
         histos[histoKey][plotKey].Draw('hist,e0,same')
         leg.AddEntry(histos[histoKey][plotKey], legendDict[histoKey], 'le')

#       hmin, hmax = 1e6, 0.0001
#       for histoIdx, htmp in enumerate(histo_ls):
#         hmin, hmax = min(hmin, htmp.GetMinimum()), max(hmax, htmp.GetMaximum())
#       hmin = max(hmin, 0.1)
#       h0.GetYaxis().SetRangeUser(0.8*hmin, 1.2*hmax)

       leg.Draw('same')

       label1 = get_pavetext(0.15, 0.91, 0.50, 0.99, 0.05, '')#'MC: H(#gamma#gamma)+c')
       label1.SetFillColor(0)
       label1.SetTextAlign(12)
       label1.Draw('same')

       label2 = get_pavetext(0.6, 0.91, 0.95, 0.99, 0.05, str(int(LUMI/1e3))+' fb^{-1} (13 TeV)' if not NORM_TO_ONE else '')
       label2.SetFillColor(0)
       label2.SetTextAlign(32)
       label2.Draw('same')

       if firstPlot:
         MKDIRP(OUTPUT_DIR)
         firstPlot = False

       canvas.SetLogx(0)
       canvas.SetLogy(0)
       for _tmpExt in EXTS:
         canvas.SaveAs(os.path.join(OUTPUT_DIR, plotKey+'_'+plotType+'.'+_tmpExt))

       canvas.SetLogx(0)
       canvas.SetLogy(1)
       h0.GetYaxis().SetRangeUser(0.01, 5.*plotRanges[3])
       for _tmpExt in EXTS:
         canvas.SaveAs(os.path.join(OUTPUT_DIR, plotKey+'_'+plotType+'_logY.'+_tmpExt))

       canvas.Close()
