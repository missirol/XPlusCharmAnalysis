import ROOT

from XPlusCharmAnalysis.Core.utils.analysis.efficiency import get_efficiency_graph

inFile = ROOT.TFile('/work/adoinaki/msc_thesis/test_210917/CMSSW_10_6_18/src/tmp10.root')

inTree = inFile.Get('Events')

inHisto_GenJetMatched_B_N = inFile.Get('NotMatchedToRecoJet_MatchedToGenJetB_SV_eta_num')
inHisto_GenJetMatched_B = inFile.Get('NotMatchedToRecoJet_MatchedToGenJetB_SV_eta')
#inHisto_GenJetMatched_B = inFile.Get('MatchedToSV_B_GenJet_eta')
inHisto_eff = get_efficiency_graph(inHisto_GenJetMatched_B_N, inHisto_GenJetMatched_B,[-3,3])


inHisto_GenJetMatched_L_N = inFile.Get('NotMatchedToRecoJet_MatchedToGenJetL_SV_eta_num')
inHisto_GenJetMatched_L = inFile.Get('NotMatchedToRecoJet_MatchedToGenJetL_SV_eta')
#inHisto_GenJetMatched_L = inFile.Get('MatchedToSV_L_GenJet_eta')
inHisto_mistag_L = get_efficiency_graph(inHisto_GenJetMatched_L_N, inHisto_GenJetMatched_L,[-3,3])

inHisto_GenJetMatched_C_N = inFile.Get('NotMatchedToRecoJet_MatchedToGenJetC_SV_eta_num')
inHisto_GenJetMatched_C = inFile.Get('NotMatchedToRecoJet_MatchedToGenJetC_SV_eta')
#inHisto_GenJetMatched_C = inFile.Get('MatchedToSV_C_GenJet_eta')
inHisto_mistag_C = get_efficiency_graph(inHisto_GenJetMatched_C_N, inHisto_GenJetMatched_C,[-3,3])

canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
canvas.cd()
canvas.SetRightMargin(0.09)
canvas.SetLeftMargin(0.15)
canvas.SetBottomMargin(0.15)
inHisto_eff.SetLineColor(ROOT.kRed)
inHisto_eff.SetMarkerColor(ROOT.kRed)
inHisto_eff.SetLineWidth(2)
inHisto_eff.SetMarkerSize(1.2)

inHisto_eff.SetTitle("Soft b-tagging Average Efficiency;\eta;Efficiency")
inHisto_eff.Draw('alp')

canvas.SaveAs('SoftB_AvgEfficiency_eta25.pdf')
canvas.Close()

outFile = ROOT.TFile('SoftB_Efficiency_pt.root','recreate')

outFile.cd()
inHisto_GenJetMatched_B_N.Write()
inHisto_GenJetMatched_B.Write()
outFile.Close()

canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
canvas.cd()
canvas.SetRightMargin(0.09)
canvas.SetLeftMargin(0.15)
canvas.SetBottomMargin(0.15)
inHisto_mistag_L.SetLineColor(ROOT.kBlue)
inHisto_mistag_L.SetMarkerColor(ROOT.kBlue)
inHisto_mistag_L.SetLineWidth(2)
inHisto_mistag_L.SetMarkerSize(1.2)

inHisto_mistag_L.SetTitle("Soft b-tagging Average Mistag Rate of L;\eta;Mistag Rate")
inHisto_mistag_L.Draw('alp')

canvas.SaveAs('SoftB_AvgMistagL_eta25.pdf')
canvas.Close()

outFile = ROOT.TFile('SoftB_MistagL_pt.root','recreate')

outFile.cd()
inHisto_GenJetMatched_L_N.Write()
inHisto_GenJetMatched_L.Write()
outFile.Close()

canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
canvas.cd()
canvas.SetRightMargin(0.09)
canvas.SetLeftMargin(0.15)
canvas.SetBottomMargin(0.15)
inHisto_mistag_C.SetLineColor(ROOT.kBlue)
inHisto_mistag_C.SetMarkerColor(ROOT.kBlue)
inHisto_mistag_C.SetLineWidth(2)
inHisto_mistag_C.SetMarkerSize(1.2)

inHisto_mistag_C.SetTitle("Soft b-tagging Average Mistag Rate of C;\eta;Mistag Rate")
inHisto_mistag_C.Draw('alp')

canvas.SaveAs('SoftB_AvgMistagC_eta25.pdf')
canvas.Close()

outFile = ROOT.TFile('SoftB_MistagC_pt.root','recreate')

outFile.cd()
inHisto_GenJetMatched_C_N.Write()
inHisto_GenJetMatched_C.Write()
outFile.Close()


canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
canvas.cd()

canvas.SetRightMargin(0.09)
canvas.SetLeftMargin(0.15)
canvas.SetBottomMargin(0.15)

inHisto_GenJetMatched_L.SetMarkerColor(ROOT.kOrange)
inHisto_GenJetMatched_L.SetLineColor(ROOT.kOrange)
inHisto_GenJetMatched_L.SetLineWidth(2)
inHisto_GenJetMatched_L.SetMarkerSize(1.2)
factor = 1.
#inHisto_GenJetMatched_L.Scale(factor/inHisto_GenJetMatched_L.Integral())                                                                                                                                                   
inHisto_GenJetMatched_L.SetTitle("SVs Matched To GenJets;Hadron Flavour;Number of SVs")
inHisto_GenJetMatched_L.Draw('samehist')
#inHisto_GenJetMatched_L.SetStats(0)
#inHisto_GenJetMatched_L.GetXaxis().SetRangeUser(10,140)
#inHisto_GenJetMatched_L.GetYaxis().SetRangeUser(0,120000) 
inHisto_GenJetMatched_C.SetMarkerColor(ROOT.kBlue)
inHisto_GenJetMatched_C.SetLineColor(ROOT.kBlue)
inHisto_GenJetMatched_C.SetLineWidth(2)
inHisto_GenJetMatched_C.SetMarkerSize(1.2)
factor = 1.
#inHisto_GenJetMatched_C.Scale(factor/inHisto_GenJetMatched_C.Integral())                                                                                                                                  
inHisto_GenJetMatched_C.Draw('samehist')
#inHisto_GenJetMatched_C.SetStats(0)
#inHisto_GenJetMatched_C.GetXaxis().SetRangeUser(0,20)

inHisto_GenJetMatched_B.SetMarkerColor(ROOT.kRed)
inHisto_GenJetMatched_B.SetLineColor(ROOT.kRed)
inHisto_GenJetMatched_B.SetLineWidth(2)
inHisto_GenJetMatched_B.SetMarkerSize(1.2)
factor = 1.
#inHisto_GenJetMatched_B.Scale(factor/inHisto_GenJetMatched_B.Integral())                                                                                                                                 
inHisto_GenJetMatched_B.Draw("samehist")
#inHisto_GenJetMatched_B.SetStats(0)
#inHisto_GenJetMatched_B.GetXaxis().SetRangeUser(0,20)

leg =ROOT.TLegend(0.6,0.6,0.8,0.8)
leg.SetHeader("Type of GenJets")
leg.AddEntry(inHisto_GenJetMatched_L,"L GenJets")
leg.AddEntry(inHisto_GenJetMatched_C,"C GenJets")
leg.AddEntry(inHisto_GenJetMatched_B,"B GenJets")

leg.Draw('same')

outFile = ROOT.TFile('SVsMatchedToGenJets_dxy.root', 'recreate')
outFile.cd()
inHisto_GenJetMatched_B.Write("h,same")
inHisto_GenJetMatched_C.Write("h,same")
inHisto_GenJetMatched_L.Write("h,same")
outFile.Close()
#canvas.SaveAs('SVsMatchedToGenJets_dxy.pdf')
canvas.Close()
