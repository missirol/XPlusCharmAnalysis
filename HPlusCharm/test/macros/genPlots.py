#!/usr/bin/env python
import os
import ROOT
import ctypes

from XPlusCharmAnalysis.Core.utils.common import *
from XPlusCharmAnalysis.Core.utils.analysis.th1 import *
from XPlusCharmAnalysis.Core.utils.analysis.plot import *

def get_histo_withTheoryUnc(theTFile, theHistoKey, theBinEdges=[]):
   h0 = get_histo_from_rootfile(theTFile, theHistoKey, theBinEdges)

   systHistos = {}
   for systPostfix in ['5_5', '5_1', '1_5', '1_2', '2_1', '2_2']:
     systHistos[systPostfix] = get_histo_from_rootfile(theTFile, theHistoKey+'_'+systPostfix, theBinEdges)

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

   sampleHistos['GoodDiphoton_norm'] = get_histo_withTheoryUnc(tfile, 'H_gg_eta', [-1])
   sampleHistos['GoodDiphoton_HiggsPt'] = get_histo_withTheoryUnc(tfile, 'H_gg_pt', [10])
   sampleHistos['GoodDiphoton_HiggsEta'] = get_histo_withTheoryUnc(tfile, 'H_gg_eta', [5])
   sampleHistos['GoodDiphoton_nGenJets'] = get_histo_withTheoryUnc(tfile, 'nGENj', [])
   sampleHistos['GoodDiphoton_nCharmGenJets'] = get_histo_withTheoryUnc(tfile, 'nCj', [])

   sampleHistos['GoodDiphotonPlusCharm_norm'] = get_histo_withTheoryUnc(tfile, 'H_c_eta', [-1])
   sampleHistos['GoodDiphotonPlusCharm_HiggsPt'] = get_histo_withTheoryUnc(tfile, 'H_c_pt', [10])
   sampleHistos['GoodDiphotonPlusCharm_HiggsEta'] = get_histo_withTheoryUnc(tfile, 'H_c_eta', [5])
   sampleHistos['GoodDiphotonPlusCharm_CharmGenJetPt'] = get_histo_withTheoryUnc(tfile, 'hst_CJ_pt', [10])
   sampleHistos['GoodDiphotonPlusCharm_CharmGenJetEta'] = get_histo_withTheoryUnc(tfile, 'hst_CJ_eta', [5])

   # sum-of-weights (assuming input file accounts for the full MC sample)
   h_normFactors = get_histo_from_rootfile(tfile, 'eventsProcessedWeighted')

   # 1-bin histogram with yields before cuts
   sampleHistos['NoCuts_norm'] = get_histo_from_rootfile(tfile, 'eventsProcessed')
   sampleHistos['NoCuts_norm'].Reset()
   sampleHistos['NoCuts_norm'].SetBinContent(1, h_normFactors.GetBinContent(1))
   norm_err = -1.
   for binIdx in range(2, h_normFactors.GetNbinsX()+1):
     norm_err = max(norm_err, abs(sampleHistos['NoCuts_norm'].GetBinContent(1) - h_normFactors.GetBinContent(binIdx)))
   sampleHistos['NoCuts_norm'].SetBinError(1, norm_err)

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

   EXTS = [
     'pdf',
     'png',
     'root',
   ]

   INPUT_DIR = '.'

   BR = 0.00227 # BR: HiggsToGammaGamma

   LUMI = 1e5 # 100/fb

   NORM_TO_ONE = True

   histos = {}
   for (mcLabel, mcXSec) in [
     ('3FS_ScaleDynam'        , 5.054e-02), # +- 3.279e-04 pb
     ('3FS_ScaleFixed'        , 5.540e-02), # +- 4.400e-04 pb
#     ('4FS_ScaleDynam_FXFX'   , 8.875e-02), # +- 3.751e-04 pb
     ('4FS_ScaleDynam_FXFX_v2', 8.807e-02), # +- 3.713e-04 pb
     ('4FS_ScaleDynam'        , 7.781e-02), # +- 1.056e-04 pb
     ('4FS_ScaleFixed_FXFX'   , 8.797e-02), # +- 2.732e-04 pb
     ('4FS_ScaleFixed'        , 7.988e-02), # +- 1.066e-04 pb
   ]:
     histos[mcLabel] = get_GENHistos(INPUT_DIR+'/hc_'+mcLabel+'_hggPlusCharmGENLevel.root', mcXSec * BR * LUMI, normToOne=NORM_TO_ONE)

   OUT_DIR = 'tmptmptmp'
   MKDIRP(OUT_DIR)

   legendDict = {
     '3FS_ScaleFixed'        : '3FS (#mu=Fixed)',
     '4FS_ScaleFixed'        : '4FS (#mu=Fixed)',
     '4FS_ScaleFixed_FXFX'   : '4FS FXFX (#mu=Fixed)',

     '3FS_ScaleDynam'        : '3FS (#mu=H_T/4)',
     '4FS_ScaleDynam'        : '4FS (#mu=H_T/4)',
#     '4FS_ScaleDynam_FXFX'   : '4FS FXFX (#mu=H_T/4)',
     '4FS_ScaleDynam_FXFX_v2': '4FS FXFX (#mu=H_T/4)',
   }

   print '-'*90
   print ' {:25} | {:17} | {:17} | {:17}'.format('Event Yields (100/fb)', 'No GEN Cuts', '2 Photons', '2 Photons + 1 C-Jet')
   print '-'*90
   for mcLabel in [
     '3FS_ScaleFixed',
     '3FS_ScaleDynam',

     '4FS_ScaleFixed',
     '4FS_ScaleDynam',

     '4FS_ScaleFixed_FXFX',
#     '4FS_ScaleDynam_FXFX',
     '4FS_ScaleDynam_FXFX_v2',
   ]:
     NoCuts_val = histos[mcLabel]['NoCuts_norm'].GetBinContent(1)
     NoCuts_err = histos[mcLabel]['NoCuts_norm'].GetBinError(1)

     GoodDiphoton_val = histos[mcLabel]['GoodDiphoton_norm'].GetBinContent(1)
     GoodDiphoton_err = histos[mcLabel]['GoodDiphoton_norm'].GetBinError(1)

     GoodDiphotonPlusCharm_val = histos[mcLabel]['GoodDiphotonPlusCharm_norm'].GetBinContent(1)
     GoodDiphotonPlusCharm_err = histos[mcLabel]['GoodDiphotonPlusCharm_norm'].GetBinError(1)

     print ' {:25} | {: >6.1f} +/- {: >6.1f} | {: >6.2f} +/- {: >6.2f} | {: >6.2f} +/- {: >6.2f}'.format(
       legendDict[mcLabel],
       NoCuts_val, NoCuts_err,
       GoodDiphoton_val, GoodDiphoton_err,
       GoodDiphotonPlusCharm_val, GoodDiphotonPlusCharm_err,
     )
   print '-'*90

   for (mcLabel, color1, color2) in [
     ('3FS_ScaleDynam'        , ROOT.kOrange+1, ROOT.kOrange-9),
     ('3FS_ScaleFixed'        , ROOT.kBlue, ROOT.kAzure-8),
#     ('4FS_ScaleDynam_FXFX'   , ROOT.kPink+1, ROOT.kPink-3),
     ('4FS_ScaleDynam_FXFX_v2', ROOT.kViolet-4, ROOT.kMagenta-10),
     ('4FS_ScaleDynam'        , ROOT.kGreen+1, ROOT.kGreen-8),
     ('4FS_ScaleFixed_FXFX'   , ROOT.kRed, ROOT.kRed-2),
     ('4FS_ScaleFixed'        , ROOT.kBlack, ROOT.kGray-2),
   ]:
     for histoKey in histos[mcLabel]:
       histos[mcLabel][histoKey].SetLineWidth(2)
       histos[mcLabel][histoKey].SetLineColor(color1)
       histos[mcLabel][histoKey].SetMarkerSize(0.)
       histos[mcLabel][histoKey].SetMarkerColor(color1)
       histos[mcLabel][histoKey].SetFillStyle(0)
       histos[mcLabel][histoKey].SetFillColor(color2)
       histos[mcLabel][histoKey].SetStats(0)

   titleY = 'Fraction of Events' if NORM_TO_ONE else 'Events'

   plotKeyDict = {
     'GoodDiphoton_HiggsPt': [';GEN Higgs p_{T} [GeV];'+titleY, [0, 0.001, 200, 3.5]],
     'GoodDiphoton_HiggsEta': [';GEN Higgs #eta;'+titleY, [-6, 0.001, 6, 1.5]],
     'GoodDiphoton_nGenJets': [';Number of GEN Jets;'+titleY, [0, 0.001, 10, 7]],
     'GoodDiphoton_nCharmGenJets': [';Number of GEN Charm Jets;'+titleY, [0, 0.001, 10, 15]],

     'GoodDiphotonPlusCharm_HiggsPt': [';GEN Higgs p_{T} [GeV];'+titleY, [0, 0.001, 200, 0.4]],
     'GoodDiphotonPlusCharm_HiggsEta': [';GEN Higgs #eta;'+titleY, [-6, 0.001, 6, 0.4]],
     'GoodDiphotonPlusCharm_CharmGenJetPt': [';Charm GenJet p_{T} [GeV];'+titleY, [0, 0.001, 200, 0.6]],
     'GoodDiphotonPlusCharm_CharmGenJetEta': [';Charm GenJet #eta;'+titleY, [-6, 0.001, 6, 0.4]],
   }

   if NORM_TO_ONE:
     plotKeyDict['GoodDiphoton_HiggsPt'][1] = [0, 0.001, 200, 0.25]
     plotKeyDict['GoodDiphoton_HiggsEta'][1] = [-6, 0.001, 6, 0.15]
     plotKeyDict['GoodDiphoton_nGenJets'][1] = [0, 0.001, 10, 0.5]
     plotKeyDict['GoodDiphoton_nCharmGenJets'][1] = [0, 0.001, 10, 1.3]
     plotKeyDict['GoodDiphotonPlusCharm_HiggsPt'][1] = [0, 0.001, 200, 0.15]
     plotKeyDict['GoodDiphotonPlusCharm_HiggsEta'][1] = [-6, 0.001, 6, 0.2]
     plotKeyDict['GoodDiphotonPlusCharm_CharmGenJetPt'][1] = [0, 0.001, 200, 0.4]
     plotKeyDict['GoodDiphotonPlusCharm_CharmGenJetEta'][1] = [-6, 0.001, 6, 0.2]

   plotTypeDict = {
     '3FS': ['3FS_ScaleDynam', '3FS_ScaleFixed'],
     '4FS': ['4FS_ScaleDynam', '4FS_ScaleDynam_FXFX_v2', '4FS_ScaleFixed', '4FS_ScaleFixed_FXFX'],

     'Fixed': ['3FS_ScaleFixed', '4FS_ScaleFixed', '4FS_ScaleFixed_FXFX'],
     'Dynam': ['3FS_ScaleDynam', '4FS_ScaleDynam', '4FS_ScaleDynam_FXFX_v2'],
   }

   ROOT.gROOT.SetBatch()
   ROOT.TGaxis.SetMaxDigits(4)

   for plotType in plotTypeDict:
     for plotKey in plotKeyDict:
         plotTitle = plotKeyDict[plotKey][0]
         plotRanges = plotKeyDict[plotKey][1]

         canvas = ROOT.TCanvas('canvas', 'canvas', 750, 750)
         canvas.cd()
         canvas.SetGrid(1,1)

         canvas.SetTopMargin(0.10)
         canvas.SetBottomMargin(0.15)
         canvas.SetRightMargin(0.05)
         canvas.SetLeftMargin(0.15)

         h0 = canvas.DrawFrame(plotRanges[0], plotRanges[1], plotRanges[2], plotRanges[3])

         histo_ls = []
         mcSampleKeys = plotTypeDict[plotType]
         for mcLabel in mcSampleKeys:
           htmp = histos[mcLabel][plotKey].Clone()
           histo_ls.append(htmp)

         for histoIdx, htmp in enumerate(histo_ls):
           htmp.Draw('hist,e0,same')

         h0.SetTitle(plotTitle)
         h0.GetXaxis().SetTitleSize(0.05)
         h0.GetXaxis().SetTitleOffset(1.2)
         h0.GetYaxis().SetTitleSize(0.05)
         h0.GetYaxis().SetTitleOffset(1.4)

#         hmin, hmax = 1e6, 0.0001
#         for histoIdx, htmp in enumerate(histo_ls):
#           hmin, hmax = min(hmin, htmp.GetMinimum()), max(hmax, htmp.GetMaximum())
#         hmin = max(hmin, 0.1)
#         h0.GetYaxis().SetRangeUser(0.8*hmin, 1.2*hmax)

         leg = ROOT.TLegend(0.7, 0.7, 0.95, 0.9)
         leg.SetFillColor(0)
         for hIdx in range(len(histo_ls)):
           leg.AddEntry(histo_ls[hIdx], legendDict[mcSampleKeys[hIdx]], 'le')
         leg.Draw('same')

         label1 = get_pavetext(0.15, 0.91, 0.50, 0.99, 0.05, '')#'MC: H(#gamma#gamma)+c')
         label1.SetFillColor(0)
         label1.SetTextAlign(12)
         label1.Draw('same')

         label2 = get_pavetext(0.6, 0.91, 0.95, 0.99, 0.05, str(int(LUMI/1e3))+' fb^{-1} (13 TeV)' if not NORM_TO_ONE else '')
         label2.SetFillColor(0)
         label2.SetTextAlign(32)
         label2.Draw('same')

         canvas.SetLogx(0)
         canvas.SetLogy(0)
         for _tmpExt in EXTS:
           canvas.SaveAs(OUT_DIR+'/'+plotKey+'_'+plotType+'.'+_tmpExt)

         canvas.SetLogx(0)
         canvas.SetLogy(1)
         h0.GetYaxis().SetRangeUser(0.01, 5.*plotRanges[3])
         for _tmpExt in EXTS:
           canvas.SaveAs(OUT_DIR+'/'+plotKey+'_'+plotType+'_logY.'+_tmpExt)

         canvas.Close()
