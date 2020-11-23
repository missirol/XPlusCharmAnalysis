#!/usr/bin/env python
import os
import ROOT

from common.plot import *

if __name__ == '__main__':

   ROOT.gROOT.SetBatch()
   ROOT.TGaxis.SetMaxDigits(4)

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
