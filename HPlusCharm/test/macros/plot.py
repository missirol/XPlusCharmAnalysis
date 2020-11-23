#!/usr/bin/env python
import os
import ROOT
from common.plot import *

if __name__ == '__main__':

   ROOT.gROOT.SetBatch()
   ROOT.TGaxis.SetMaxDigits(4)

#   ## 1
#   for AN_TAG in [
#     'PuppiMod0_v01',
#     'PuppiMod1_v01',
#     'PuppiMod2_v01',
#   ]:
#     INPUT_DIR = '/nfs/dust/cms/user/missirol/test/jmeTrigger/phase2/area_01/CMSSW_11_1_2_PuppiMod2/src/NTupleAnalysis/JMETrigger/test/output_hltPhase2_200717_'+AN_TAG+'/harvesting'
#
#     OUT_DIR = 'plots2_hltPhase2_200717/'+AN_TAG
#
#     os.makedirs(OUT_DIR)
#  
#     for reco_label in [
#       'HLT_TRKv06',
#       'HLT_TRKv06_TICL',
#     ]:
#       _file0 = ROOT.TFile.Open(INPUT_DIR+'/'+reco_label+'/Phase2HLTTDR_QCD_Pt_15to3000_Flat_14TeV_PU200.root')
#       if not _file0: continue
#
#       for [algoName_i, algoTitle_i] in [
#         ['PF', 'PF'],
#         ['Puppi', 'Puppi'],
#       ]:
#         h0 = _file0.Get('NoSelection/offline'+algoName_i+'MET_Raw_pt')
#         h0.Scale(1., 'width')
#         h0.SetLineColor(1)
#         h0.SetLineWidth(2)
#         h0.SetStats(0)
#    
#         h1 = _file0.Get('NoSelection/l1t'+algoName_i+'MET_pt')
#         h1.Scale(1., 'width')
#         h1.SetLineColor(2)
#         h1.SetLineWidth(2)
#       
#         h2 = _file0.Get('NoSelection/hlt'+algoName_i+'MET_pt')
#         h2.Scale(1., 'width')
#         h2.SetLineColor(4)
#         h2.SetLineWidth(2)
#       
#         canvas = ROOT.TCanvas('canvas', 'canvas', 750, 750)
#         canvas.cd()
#         canvas.SetGrid(1,1)
#    
#         canvas.SetTopMargin(0.10)
#         canvas.SetBottomMargin(0.15)
#         canvas.SetRightMargin(0.05)
#         canvas.SetLeftMargin(0.15)
#    
#         h0.Draw('hist,e0')
#         h1.Draw('hist,e0,same')
#         h2.Draw('hist,e0,same')
#    
#         h0.SetTitle(';MET [GeV];Events / Bin width')
#         h0.GetXaxis().SetRangeUser(0, 500.)
#         h0.GetXaxis().SetTitleSize(0.05)
#         h0.GetXaxis().SetTitleOffset(1.2)
#         h0.GetYaxis().SetTitleSize(0.05)
#         h0.GetYaxis().SetTitleOffset(1.4)
#    
#         leg = ROOT.TLegend(0.6, 0.6, 0.95, 0.9)
#         leg.SetFillColor(0)
#         leg.AddEntry(h0, 'Offline ('+algoTitle_i+')', 'le')
#         leg.AddEntry(h1, 'L1T ('+algoTitle_i+')', 'le')
#         leg.AddEntry(h2, 'HLT ('+algoTitle_i+')', 'le')
#         leg.Draw('same')
#       
#         label1 = get_pavetext(0.6, 0.91, 0.95, 0.99, 0.035, reco_label)
#         label1.SetFillColor(0)
#         label1.Draw('same')
#    
#         label2 = get_pavetext(0.1, 0.91, 0.50, 0.99, 0.035, 'QCD Pt-Flat [PU200]')
#         label2.SetFillColor(0)
#         label2.Draw('same')
#    
#         canvas.SaveAs(OUT_DIR+'/FakeMET_'+algoName_i+'_pt_'+reco_label+'.pdf')
#         canvas.SetLogy(1)
#         canvas.SaveAs(OUT_DIR+'/FakeMET_'+algoName_i+'_pt_'+reco_label+'_logY.pdf')
#         canvas.Close()
#
#       _file0.Close()
#
#     # MET resolution
#     for reco_label in [
#       'HLT_TRKv06',
#       'HLT_TRKv06_TICL',
#     ]:
#       _file1 = ROOT.TFile.Open(INPUT_DIR+'/'+reco_label+'/Phase2HLTTDR_VBF_HToInvisible_14TeV_PU200.root')
#       if not _file1: continue
#
#       for [algoName_i, algoTitle_i] in [
#         ['PF', 'PF'],
#         ['Puppi', 'Puppi'],
#       ]:
#         for [varName_i, varTitle_i] in [
#           ['pt_overGEN_Mean_wrt_GEN_pt', ';GEN MET [GeV];<p_{T} / p^{GEN}_{T}>'],
#           ['pt_paraToGENMinusGEN_RMSOverMean_wrt_GEN_pt', ';GEN MET [GeV];#sigma(#Deltap^{#parallel}_{T}) / <p_{T} / p^{GEN}_{T}>'],
#           ['pt_perpToGEN_RMSOverMean_wrt_GEN_pt', ';GEN MET [GeV];#sigma(p^{#perp}_{T}) / <p_{T} / p^{GEN}_{T}>'],
#         ]:       
#           h0 = _file1.Get('NoSelection/offline'+algoName_i+'MET_Raw_'+varName_i)
#           h0.SetLineColor(1)
#           h0.SetLineWidth(2)
#           h0.SetMarkerSize(1)
#           h0.SetMarkerStyle(20)
#           h0.SetMarkerColor(1)
#           h0.SetStats(0)
#
#           h1 = _file1.Get('NoSelection/l1t'+algoName_i+'MET_'+varName_i)
#           h1.SetLineColor(2)
#           h1.SetLineWidth(2)
#           h1.SetMarkerSize(1)
#           h1.SetMarkerStyle(20)
#           h1.SetMarkerColor(2)
#      
#           h2 = _file1.Get('NoSelection/hlt'+algoName_i+'MET_'+varName_i)
#           h2.SetLineColor(4)
#           h2.SetLineWidth(2)
#           h2.SetMarkerSize(1)
#           h2.SetMarkerStyle(20)
#           h2.SetMarkerColor(4)
#  
#           canvas = ROOT.TCanvas('canvas', 'canvas', 750, 750)
#           canvas.cd()
#           canvas.SetGrid(1,1)
#      
#           canvas.SetTopMargin(0.10)
#           canvas.SetBottomMargin(0.15)
#           canvas.SetRightMargin(0.05)
#           canvas.SetLeftMargin(0.15)
#    
#           h0.Draw('lp,e0')
#           h1.Draw('lp,e0,same')
#           h2.Draw('lp,e0,same')
#    
#           h0.SetTitle(varTitle_i)
#           h0.GetXaxis().SetRangeUser(0, 500.)
#           if 'RMSOverMean' in varName_i:
#              h0.GetYaxis().SetRangeUser(0.1, 100.)
#           else:
#              h0.GetYaxis().SetRangeUser(0.001, 5.)
#           h0.GetXaxis().SetTitleSize(0.05)
#           h0.GetXaxis().SetTitleOffset(1.2)
#           h0.GetYaxis().SetTitleSize(0.05)
#           h0.GetYaxis().SetTitleOffset(1.4)
#  
#           if 'RMSOverMean' in varName_i:
#              leg = ROOT.TLegend(0.6, 0.2, 0.95, 0.5)
#           else:
#              leg = ROOT.TLegend(0.6, 0.6, 0.95, 0.9)
#           leg.SetFillColor(0)
#           leg.AddEntry(h0, 'Offline ('+algoTitle_i+')', 'lep')
#           leg.AddEntry(h1, 'L1T ('+algoTitle_i+')', 'lep')
#           leg.AddEntry(h2, 'HLT ('+algoTitle_i+')', 'lep')
#           leg.Draw('same')
#
#           label1 = get_pavetext(0.6, 0.91, 0.95, 0.99, 0.035, reco_label)
#           label1.SetFillColor(0)
#           label1.Draw('same')
#      
#           label2 = get_pavetext(0.1, 0.91, 0.50, 0.99, 0.035, 'VBF H#rightarrowInv [PU200]')
#           label2.SetFillColor(0)
#           label2.Draw('same')
#    
#           canvas.SaveAs(OUT_DIR+'/RealMET_'+algoName_i+'_'+varName_i+'_'+reco_label+'.pdf')
#           canvas.SetLogy(1)
#           canvas.SaveAs(OUT_DIR+'/RealMET_'+algoName_i+'_'+varName_i+'_'+reco_label+'_logY.pdf')
#           canvas.Close()
#
#       _file1.Close()
#
#   ## 2
#   AN_TAG0 = 'PuppiMod0_v01'
#   AN_TAG1 = 'PuppiMod1_v01'
#   AN_TAG2 = 'PuppiMod2_v01'
#
#   INPUT_DIR0 = '/nfs/dust/cms/user/missirol/test/jmeTrigger/phase2/area_01/CMSSW_11_1_2_PuppiMod2/src/NTupleAnalysis/JMETrigger/test/output_hltPhase2_200717_'+AN_TAG0+'/harvesting'
#   INPUT_DIR1 = '/nfs/dust/cms/user/missirol/test/jmeTrigger/phase2/area_01/CMSSW_11_1_2_PuppiMod2/src/NTupleAnalysis/JMETrigger/test/output_hltPhase2_200717_'+AN_TAG1+'/harvesting'
#   INPUT_DIR2 = '/nfs/dust/cms/user/missirol/test/jmeTrigger/phase2/area_01/CMSSW_11_1_2_PuppiMod2/src/NTupleAnalysis/JMETrigger/test/output_hltPhase2_200717_'+AN_TAG2+'/harvesting'
#
#   OUT_DIR = 'plots2_hltPhase2_200717/compare'
#   os.makedirs(OUT_DIR)
#
#   for reco_label in [
#     'HLT_TRKv06',
#     'HLT_TRKv06_TICL',
#   ]:
#     _file0 = ROOT.TFile.Open(INPUT_DIR0+'/'+reco_label+'/Phase2HLTTDR_QCD_Pt_15to3000_Flat_14TeV_PU200.root')
#     _file1 = ROOT.TFile.Open(INPUT_DIR1+'/'+reco_label+'/Phase2HLTTDR_QCD_Pt_15to3000_Flat_14TeV_PU200.root')
#     _file2 = ROOT.TFile.Open(INPUT_DIR2+'/'+reco_label+'/Phase2HLTTDR_QCD_Pt_15to3000_Flat_14TeV_PU200.root')
#
#     if not _file0: continue
#     if not _file1: continue
#     if not _file2: continue
#
#     for [algoName_i, algoTitle_i] in [
#       ['PF', 'PF'],
#       ['Puppi', 'Puppi'],
#     ]:
#       h0 = _file0.Get('NoSelection/hlt'+algoName_i+'MET_pt')
#       h0.Scale(1., 'width')
#       h0.SetLineColor(1)
#       h0.SetLineWidth(2)
#       h0.SetStats(0)
#  
#       h1 = _file1.Get('NoSelection/hlt'+algoName_i+'MET_pt')
#       h1.Scale(1., 'width')
#       h1.SetLineColor(2)
#       h1.SetLineWidth(2)
#
#       h2 = _file2.Get('NoSelection/hlt'+algoName_i+'MET_pt')
#       h2.Scale(1., 'width')
#       h2.SetLineColor(4)
#       h2.SetLineWidth(2)
#
#       canvas = ROOT.TCanvas('canvas', 'canvas', 750, 750)
#       canvas.cd()
#       canvas.SetGrid(1,1)
#  
#       canvas.SetTopMargin(0.10)
#       canvas.SetBottomMargin(0.15)
#       canvas.SetRightMargin(0.05)
#       canvas.SetLeftMargin(0.15)
#  
#       h0.Draw('hist,e0')
#       h1.Draw('hist,e0,same')
#       h2.Draw('hist,e0,same')
#  
#       h0.SetTitle(';MET [GeV];Events / Bin width')
#       h0.GetXaxis().SetRangeUser(0, 500.)
#       h0.GetXaxis().SetTitleSize(0.05)
#       h0.GetXaxis().SetTitleOffset(1.2)
#       h0.GetYaxis().SetTitleSize(0.05)
#       h0.GetYaxis().SetTitleOffset(1.4)
#  
#       leg = ROOT.TLegend(0.6, 0.6, 0.95, 0.9)
#       leg.SetFillColor(0)
#       leg.AddEntry(h0, '11_1_2', 'le')
#       leg.AddEntry(h1, '+ Puppi B-Tuned', 'le')
#       leg.AddEntry(h2, '+ Puppi "PU12"', 'le')
#       leg.Draw('same')
#     
#       label1 = get_pavetext(0.6, 0.91, 0.95, 0.99, 0.035, reco_label)
#       label1.SetFillColor(0)
#       label1.Draw('same')
#  
#       label2 = get_pavetext(0.1, 0.91, 0.50, 0.99, 0.035, 'QCD Pt-Flat [PU200]')
#       label2.SetFillColor(0)
#       label2.Draw('same')
#  
#       canvas.SaveAs(OUT_DIR+'/FakeMET_'+algoName_i+'_pt_'+reco_label+'.pdf')
#       canvas.SetLogy(1)
#       canvas.SaveAs(OUT_DIR+'/FakeMET_'+algoName_i+'_pt_'+reco_label+'_logY.pdf')
#       canvas.Close()
#
#     _file0.Close()
#     _file1.Close()
#     _file2.Close()
#
#   # MET resolution
#   for reco_label in [
#     'HLT_TRKv06',
#     'HLT_TRKv06_TICL',
#   ]:
#     _file0 = ROOT.TFile.Open(INPUT_DIR0+'/'+reco_label+'/Phase2HLTTDR_VBF_HToInvisible_14TeV_PU200.root')
#     _file1 = ROOT.TFile.Open(INPUT_DIR1+'/'+reco_label+'/Phase2HLTTDR_VBF_HToInvisible_14TeV_PU200.root')
#     _file2 = ROOT.TFile.Open(INPUT_DIR2+'/'+reco_label+'/Phase2HLTTDR_VBF_HToInvisible_14TeV_PU200.root')
#
#     if not _file0: continue
#     if not _file1: continue
#     if not _file2: continue
#
#     for [algoName_i, algoTitle_i] in [
#       ['PF', 'PF'],
#       ['Puppi', 'Puppi'],
#     ]:
#       for [varName_i, varTitle_i] in [
#         ['pt_overGEN_Mean_wrt_GEN_pt', ';GEN MET [GeV];<p_{T} / p^{GEN}_{T}>'],
#         ['pt_paraToGENMinusGEN_RMSOverMean_wrt_GEN_pt', ';GEN MET [GeV];#sigma(#Deltap^{#parallel}_{T}) / <p_{T} / p^{GEN}_{T}>'],
#         ['pt_perpToGEN_RMSOverMean_wrt_GEN_pt', ';GEN MET [GeV];#sigma(p^{#perp}_{T}) / <p_{T} / p^{GEN}_{T}>'],
#       ]:
#         h0 = _file0.Get('NoSelection/hlt'+algoName_i+'MET_'+varName_i)
#         h0.SetLineColor(1)
#         h0.SetLineWidth(2)
#         h0.SetMarkerSize(1)
#         h0.SetMarkerStyle(20)
#         h0.SetMarkerColor(1)
#         h0.SetStats(0)
#
#         h1 = _file1.Get('NoSelection/hlt'+algoName_i+'MET_'+varName_i)
#         h1.SetLineColor(2)
#         h1.SetLineWidth(2)
#         h1.SetMarkerSize(1)
#         h1.SetMarkerStyle(20)
#         h1.SetMarkerColor(2)
#
#         h2 = _file2.Get('NoSelection/hlt'+algoName_i+'MET_'+varName_i)
#         h2.SetLineColor(4)
#         h2.SetLineWidth(2)
#         h2.SetMarkerSize(1)
#         h2.SetMarkerStyle(20)
#         h2.SetMarkerColor(4)
#
#         canvas = ROOT.TCanvas('canvas', 'canvas', 750, 750)
#         canvas.cd()
#         canvas.SetGrid(1,1)
#    
#         canvas.SetTopMargin(0.10)
#         canvas.SetBottomMargin(0.15)
#         canvas.SetRightMargin(0.05)
#         canvas.SetLeftMargin(0.15)
#  
#         h0.Draw('lp,e0')
#         h1.Draw('lp,e0,same')
#         h2.Draw('lp,e0,same')
#  
#         h0.SetTitle(varTitle_i)
#         h0.GetXaxis().SetRangeUser(0, 500.)
#         if 'RMSOverMean' in varName_i:
#            h0.GetYaxis().SetRangeUser(0.1, 100.)
#         else:
#            h0.GetYaxis().SetRangeUser(0.001, 5.)
#         h0.GetXaxis().SetTitleSize(0.05)
#         h0.GetXaxis().SetTitleOffset(1.2)
#         h0.GetYaxis().SetTitleSize(0.05)
#         h0.GetYaxis().SetTitleOffset(1.4)
#
#         if 'RMSOverMean' in varName_i:
#            leg = ROOT.TLegend(0.6, 0.2, 0.95, 0.5)
#         else:
#            leg = ROOT.TLegend(0.6, 0.6, 0.95, 0.9)
#         leg.SetFillColor(0)
#         leg.AddEntry(h0, '11_1_2', 'lep')
#         leg.AddEntry(h1, '+ Puppi B-Tuned', 'lep')
#         leg.AddEntry(h2, '+ Puppi "PU12"', 'lep')
#         leg.Draw('same')
#
#         label1 = get_pavetext(0.6, 0.91, 0.95, 0.99, 0.035, reco_label)
#         label1.SetFillColor(0)
#         label1.Draw('same')
#    
#         label2 = get_pavetext(0.1, 0.91, 0.50, 0.99, 0.035, 'VBF H#rightarrowInv [PU200]')
#         label2.SetFillColor(0)
#         label2.Draw('same')
#  
#         canvas.SaveAs(OUT_DIR+'/RealMET_'+algoName_i+'_'+varName_i+'_'+reco_label+'.pdf')
#         canvas.SetLogy(1)
#         canvas.SaveAs(OUT_DIR+'/RealMET_'+algoName_i+'_'+varName_i+'_'+reco_label+'_logY.pdf')
#         canvas.Close()
#
#     _file0.Close()
#     _file1.Close()
#     _file2.Close()





   ## 1
   INPUT_DIR = '.'

   OUT_DIR = 'tmptmptmp'
   os.makedirs(OUT_DIR)

   fileTo = ROOT.TFile.Open(INPUT_DIR+'/output_HggPlusCharm.root')
   fileS0 = ROOT.TFile.Open(INPUT_DIR+'/output_HggPlusCharm_S0.root')
   fileS1 = ROOT.TFile.Open(INPUT_DIR+'/output_HggPlusCharm_S1.root')
   fileS2 = ROOT.TFile.Open(INPUT_DIR+'/output_HggPlusCharm_S2.root')

   yieldFac = 100. * 1055. * 0.0023 / 100000.

   for [_tmpKey, _tmpTitle] in [
     ['passesHLT_photon1_pt', ';photon1 p_{T} [GeV];Events'],
     ['passesHLT_photon1_eta', ';photon1 #eta;Events'],
     ['passesHLT_photon2_pt', ';photon2 p_{T} [GeV];Events'],
     ['passesHLT_photon2_eta', ';photon2 #eta;Events'],
     ['passesHLT_diphoton_pt', ';diphoton p_{T} [GeV];Events'],
     ['passesHLT_diphoton_mass', ';diphoton mass [GeV];Events'],
     ['passesHLT_charmGenPart_pt', ';GEN-charm p_{T} [GeV];Events'],
     ['passesHLT_charmGenPart_eta', ';GEN-charm #eta;Events'],
     ['passesHLT_charmGenJet_pt', ';charm GenJet p_{T} [GeV];Events'],
     ['passesHLT_charmGenJet_eta', ';charm GenJet #eta;Events'],
     ['passesHLT_charmJet_pt', ';charm RecoJet p_{T} [GeV];Events'],
     ['passesHLT_charmJet_eta', ';charm RecoJet #eta;Events'],
   ]:
         hS0 = fileS0.Get(_tmpKey)
         hS0.SetLineColor(1)
         hS0.SetMarkerColor(1)
         hS0.SetLineWidth(2)
         if hS0.InheritsFrom('TH1'):
            hS0.SetStats(0)

         hS1 = fileS1.Get(_tmpKey)
         hS1.Add(hS0)
         hS1.SetLineColor(2)
         hS1.SetMarkerColor(2)
         hS1.SetLineWidth(2)

         hS2 = fileS2.Get(_tmpKey)
         hS2.Add(hS1)
         hS2.SetLineColor(4)
         hS2.SetMarkerColor(4)
         hS2.SetLineWidth(2)

         hS0.Scale(yieldFac)
         hS1.Scale(yieldFac)
         hS2.Scale(yieldFac)

         if not hS0.InheritsFrom('TH1'):
            hS0.SetMarkerSize(1.5)
            hS1.SetMarkerSize(1.5)
            hS2.SetMarkerSize(1.5)

         canvas = ROOT.TCanvas('canvas', 'canvas', 750, 750)
         canvas.cd()
         canvas.SetGrid(1,1)

         canvas.SetTopMargin(0.10)
         canvas.SetBottomMargin(0.15)
         canvas.SetRightMargin(0.05)
         canvas.SetLeftMargin(0.15)

         draw_opt1, draw_opt2, draw_optLeg = 'epa', 'ep', 'ep'
         if hS0.InheritsFrom('TH1'):
           draw_opt1, draw_opt2, draw_optLeg = 'hist,e0', 'hist,e0,same', 'lep'

         hS0.Draw(draw_opt1)
         hS1.Draw(draw_opt2)
         hS2.Draw(draw_opt2)

         hmin, hmax = 1e6, 0.0001

         hmin, hmax = min(hmin, hS0.GetMinimum()), max(hmax, hS0.GetMaximum())
         hmin, hmax = min(hmin, hS1.GetMinimum()), max(hmax, hS1.GetMaximum())
         hmin, hmax = min(hmin, hS2.GetMinimum()), max(hmax, hS2.GetMaximum())
         hmin = max(hmin, 0.1)

         print hmin, hmax

         hS0.SetTitle(_tmpTitle)
#        hS0.GetXaxis().SetRangeUser(30., 1000.)
         hS0.GetYaxis().SetRangeUser(0.8*hmin, 1.2*hmax)
         hS0.GetXaxis().SetTitleSize(0.05)
         hS0.GetXaxis().SetTitleOffset(1.2)
         hS0.GetYaxis().SetTitleSize(0.05)
         hS0.GetYaxis().SetTitleOffset(1.4)

         leg = ROOT.TLegend(0.7, 0.7, 0.95, 0.9)
         leg.SetFillColor(0)
         leg.AddEntry(hS0, 'S0', draw_optLeg)
         leg.AddEntry(hS1, 'S0+S1', draw_optLeg)
         leg.AddEntry(hS2, 'S0+S1+S2', draw_optLeg)
         leg.Draw('same')

         label1 = get_pavetext(0.15, 0.91, 0.50, 0.99, 0.05, 'MC: H(#gamma#gamma)+c')
         label1.SetFillColor(0)
         label1.SetTextAlign(12)
         label1.Draw('same')

         label2 = get_pavetext(0.6, 0.91, 0.95, 0.99, 0.05, '100 fb^{-1} (13 TeV)')
         label2.SetFillColor(0)
         label2.SetTextAlign(32)
         label2.Draw('same')

         canvas.SetLogx(0)
         canvas.SetLogy(_tmpKey == 'passesHLT_charmGenPart_pt')

         canvas.SaveAs(OUT_DIR+'/'+_tmpKey+'.pdf')
#        canvas.SetLogy(1)
#        canvas.SaveAs(OUT_DIR+'/AK4'+algoName_i+varName+'_logY.pdf')
         canvas.Close()

   for [_tmpKey, _tmpTitle] in [
     ['passesHLT_charmJet_deepCSVCvsB_vs_deepCSVCvsL', ';DeepCSV CvsB;DeepCSV CvsL;Events'],
     ['passesHLT_charmJet_deepJetCvsB_vs_deepJetCvsL', ';DeepJet CvsB;DeepJet CvsL;Events'],
   ]:
         hTo = fileTo.Get(_tmpKey)
#         hTo.SetLineColor(1)
#         hTo.SetMarkerColor(1)
#         hTo.SetLineWidth(2)
         if hTo.InheritsFrom('TH2'):
            hTo.SetStats(0)

         hTo.Scale(yieldFac)

         canvas = ROOT.TCanvas('canvas', 'canvas', 750, 750)
         canvas.cd()
         canvas.SetGrid(1,1)

         canvas.SetTopMargin(0.10)
         canvas.SetBottomMargin(0.15)
         canvas.SetRightMargin(0.15)
         canvas.SetLeftMargin(0.15)

         draw_opt1, draw_opt2, draw_optLeg = 'epa', 'ep', 'ep'
         if hTo.InheritsFrom('TH2'):
           draw_opt1, draw_opt2, draw_optLeg = 'colz', 'colz,same', 'lep'

         hTo.Draw(draw_opt1)

         hTo.SetTitle(_tmpTitle)
#        hTo.GetXaxis().SetRangeUser(30., 1000.)
#         hTo.GetYaxis().SetRangeUser(0.8*hmin, 1.2*hmax)
         hTo.GetXaxis().SetTitleSize(0.05)
         hTo.GetXaxis().SetTitleOffset(1.2)
         hTo.GetYaxis().SetTitleSize(0.05)
         hTo.GetYaxis().SetTitleOffset(1.4)
         hTo.GetZaxis().SetTitleOffset(1.3)

         label1 = get_pavetext(0.15, 0.91, 0.50, 0.99, 0.05, 'MC: H(#gamma#gamma)+c')
         label1.SetFillColor(0)
         label1.SetTextAlign(12)
         label1.Draw('same')

         label2 = get_pavetext(0.6, 0.91, 0.95, 0.99, 0.05, '100 fb^{-1} (13 TeV)')
         label2.SetFillColor(0)
         label2.SetTextAlign(32)
         label2.Draw('same')

         canvas.SetLogx(0)
         canvas.SetLogy(0)

         canvas.SaveAs(OUT_DIR+'/'+_tmpKey+'.pdf')
         canvas.Close()

   fileTo.Close()
   fileS0.Close()
   fileS1.Close()
   fileS2.Close()
