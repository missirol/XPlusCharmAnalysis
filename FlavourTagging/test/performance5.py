import ROOT
import math
from XPlusCharmAnalysis.Core.utils.analysis.efficiency import get_efficiency_graph

inFile1 = ROOT.TFile('/work/adoinaki/msc_thesis/test_210917/CMSSW_10_6_18/src/tmp16.root')
inFile2 = ROOT.TFile('/work/adoinaki/msc_thesis/test_210917/CMSSW_10_6_18/src/tmp17.root')

inTree1 = inFile1.Get('Events')
inTree2 = inFile2.Get('Events')

inHisto_GenJetMatched_B_N = inFile1.Get('NotMatchedToRecoJet_MatchedToGenJetB_SV_eta_num')
inHisto_GenJetMatched_B = inFile1.Get('NotMatchedToRecoJet_MatchedToGenJetB_SV_eta')
inHisto_GenPartMatched_B = inFile1.Get('NotMatchedToRecoJet_MatchedToGenJetB_SV_mass')
inHisto_eff1 = get_efficiency_graph(inHisto_GenJetMatched_B_N, inHisto_GenJetMatched_B,[-3,3])

inHisto_GenPartMatched_B_N = inFile2.Get('MatchedToGenPartB_SV_eta_num')
#inHisto_GenPartMatched_B = inFile2.Get('MatchedToGenPartB_SV_phi')
inHisto_eff2 = get_efficiency_graph(inHisto_GenPartMatched_B_N, inHisto_GenPartMatched_B,[-3,3])

inHisto_GenJetMatched_L_N = inFile1.Get('NotMatchedToRecoJet_MatchedToGenJetL_SV_eta_num')
inHisto_GenJetMatched_L = inFile1.Get('NotMatchedToRecoJet_MatchedToGenJetL_SV_phi')
inHisto_GenPartMatched_L = inFile1.Get('NotMatchedToRecoJet_MatchedToGenJetL_SV_mass')                                                                                                                    
inHisto_mistag_L1 = get_efficiency_graph(inHisto_GenJetMatched_L_N, inHisto_GenJetMatched_L,[-3,3])

inHisto_GenPartMatched_L_N = inFile2.Get('MatchedToGenPartL_SV_eta_num')
#inHisto_GenPartMatched_L = inFile2.Get('MatchedToGenPartL_SV_phi')
inHisto_mistag_L2 = get_efficiency_graph(inHisto_GenPartMatched_L_N, inHisto_GenPartMatched_L,[-3,3])

inHisto_GenJetMatched_C_N = inFile1.Get('NotMatchedToRecoJet_MatchedToGenJetC_SV_eta_num')
inHisto_GenJetMatched_C = inFile1.Get('NotMatchedToRecoJet_MatchedToGenJetC_SV_eta')
inHisto_GenPartMatched_C = inFile1.Get('NotMatchedToRecoJet_MatchedToGenJetC_SV_mass')
inHisto_mistag_C1 = get_efficiency_graph(inHisto_GenJetMatched_C_N, inHisto_GenJetMatched_C,[-3,3])

inHisto_GenPartMatched_C_N = inFile2.Get('MatchedToGenPartC_SV_eta_num')
#inHisto_GenPartMatched_C = inFile2.Get('MatchedToGenPartC_SV_phi')
inHisto_mistag_C2 = get_efficiency_graph(inHisto_GenPartMatched_C_N, inHisto_GenPartMatched_C,[-3,3])

canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
canvas.cd()
canvas.SetRightMargin(0.09)
canvas.SetLeftMargin(0.15)
canvas.SetBottomMargin(0.15)

inHisto_eff1.SetLineColor(ROOT.kOrange+4)
inHisto_eff1.SetMarkerColor(ROOT.kOrange+4)
inHisto_eff1.SetLineWidth(2)
inHisto_eff1.SetMarkerSize(1.2)

inHisto_eff1.SetTitle("Soft b-tagging Average Efficiency;\eta;Efficiency")
inHisto_eff1.GetXaxis().SetRangeUser(-4,4)
inHisto_eff1.GetYaxis().SetRangeUser(0.25, 0.3)
inHisto_eff1.Draw('alp')

inHisto_eff2.SetLineColor(ROOT.kOrange+1)
inHisto_eff2.SetMarkerColor(ROOT.kOrange+1)
inHisto_eff2.SetLineWidth(2)
inHisto_eff2.SetMarkerSize(1.2)
inHisto_eff2.GetXaxis().SetRangeUser(-4,4)
#inHisto_eff2.GetYaxis().SetRangeUser(0.250,0.300)
inHisto_eff2.Draw('same')

leg =ROOT.TLegend(0.75,0.75,0.9,0.9)
leg.SetHeader("Soft b-tagging Methods")
leg.AddEntry(inHisto_eff1,"GenJet Method")
leg.AddEntry(inHisto_eff2,"GenPart Method")
leg.Draw('same')

#outFile = ROOT.TFile('SoftB_Efficiency_eta_Methods.root', 'recreate')
#outFile.cd()
#inHisto_eff1.Write("h,same")
#inHisto_eff2.Write("h,same")

#canvas.SaveAs('SoftB_AvgEfficiency_eta_Methods.pdf')
canvas.Close()

canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
canvas.cd()
canvas.SetRightMargin(0.09)
canvas.SetLeftMargin(0.15)
canvas.SetBottomMargin(0.15)

inHisto_mistag_L1.SetLineColor(ROOT.kOrange+4)
inHisto_mistag_L1.SetMarkerColor(ROOT.kOrange+4)
inHisto_mistag_L1.SetLineWidth(2)
inHisto_mistag_L1.SetMarkerSize(1.2)

inHisto_mistag_L1.SetTitle("Soft b-tagging Average Mistag Rate L;Mass(GeV);Mistag Rate")
inHisto_mistag_L1.GetXaxis().SetRangeUser(0,4)
inHisto_mistag_L1.GetYaxis().SetRangeUser(0.,0.11)
inHisto_mistag_L1.Draw('alp')

inHisto_mistag_L2.SetLineColor(ROOT.kOrange+1)
inHisto_mistag_L2.SetMarkerColor(ROOT.kOrange+1)
inHisto_mistag_L2.SetLineWidth(2)
inHisto_mistag_L2.SetMarkerSize(1.2)
inHisto_mistag_L2.GetXaxis().SetRangeUser(-4,4)
#inHisto_mistag_L2.GetYaxis().SetRangeUser(0.100,0.150)
inHisto_mistag_L2.Draw('same')

leg =ROOT.TLegend(0.75,0.75,0.9,0.9)
leg.SetHeader("Soft b-tagging Methods")
leg.AddEntry(inHisto_mistag_L1,"GenJet Method")
leg.AddEntry(inHisto_mistag_L2,"GenPart Method")
leg.Draw('same')

#outFile = ROOT.TFile('SoftB_MistagL_eta_Methods.root', 'recreate')
#outFile.cd()
#inHisto_mistag_L1.Write("h,same")
#inHisto_mistag_L2.Write("h,same")

#canvas.SaveAs('SoftB_AvgMistagL_eta_Methods.pdf')
canvas.Close()

canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
canvas.cd()
canvas.SetRightMargin(0.09)
canvas.SetLeftMargin(0.15)
canvas.SetBottomMargin(0.15)

inHisto_mistag_C1.SetLineColor(ROOT.kOrange+4)
inHisto_mistag_C1.SetMarkerColor(ROOT.kOrange+4)
inHisto_mistag_C1.SetLineWidth(2)
inHisto_mistag_C1.SetMarkerSize(1.2)

inHisto_mistag_C1.SetTitle("Soft b-tagging Average Mistag Rate C;\eta;Mistag Rate")
inHisto_mistag_C1.GetXaxis().SetRangeUser(-4,4)
inHisto_mistag_C1.GetYaxis().SetRangeUser(0.14,0.22)
inHisto_mistag_C1.Draw('alp')

inHisto_mistag_C2.SetLineColor(ROOT.kOrange+1)
inHisto_mistag_C2.SetMarkerColor(ROOT.kOrange+1)
inHisto_mistag_C2.SetLineWidth(2)
inHisto_mistag_C2.SetMarkerSize(1.2)
inHisto_mistag_C2.GetXaxis().SetRangeUser(-4,4)
#inHisto_mistag_C2.GetYaxis().SetRangeUser(0.1,0.4)
inHisto_mistag_C2.Draw('same')

leg =ROOT.TLegend(0.75,0.75,0.9,0.9)
leg.SetHeader("Soft b-tagging Methods")
leg.AddEntry(inHisto_mistag_C1,"GenJet Method")
leg.AddEntry(inHisto_mistag_C2,"GenPart Method")
leg.Draw('same')

#outFile = ROOT.TFile('SoftB_MistagC_eta_Methods.root', 'recreate')
#outFile.cd()
#inHisto_mistag_C1.Write("h,same")
#inHisto_mistag_C2.Write("h,same")

#canvas.SaveAs('SoftB_AvgMistagC_eta_Methods.pdf')
canvas.Close()



canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
canvas.cd()

canvas.SetRightMargin(0.09)
canvas.SetLeftMargin(0.15)
canvas.SetBottomMargin(0.15)

inHisto_GenPartMatched_L.SetMarkerColor(ROOT.kOrange+8)
inHisto_GenPartMatched_L.SetLineColor(ROOT.kOrange+8)
inHisto_GenPartMatched_L.SetLineWidth(2)
inHisto_GenPartMatched_L.SetMarkerSize(1.2)
factor = 1.
inHisto_GenPartMatched_L.Scale(factor/inHisto_GenPartMatched_L.Integral())                                                                                                                                                   
inHisto_GenPartMatched_L.SetTitle("SVs Matched to GenJets;Mass(GeV);Number of SVs")
inHisto_GenPartMatched_L.Draw('samehist')
inHisto_GenPartMatched_L.SetStats(0)
inHisto_GenPartMatched_L.GetXaxis().SetRangeUser(0,4)
inHisto_GenPartMatched_L.GetYaxis().SetRangeUser(0,0.2) 
inHisto_GenPartMatched_C.SetMarkerColor(ROOT.kAzure+1)
inHisto_GenPartMatched_C.SetLineColor(ROOT.kAzure+1)
inHisto_GenPartMatched_C.SetLineWidth(2)
inHisto_GenPartMatched_C.SetMarkerSize(1.2)
factor = 1.
inHisto_GenPartMatched_C.Scale(factor/inHisto_GenPartMatched_C.Integral())                                                                                                                             
inHisto_GenPartMatched_C.Draw('samehist')
inHisto_GenPartMatched_C.SetStats(0)
#inHisto_GenPartMatched_C.GetXaxis().SetRangeUser(0,20)

inHisto_GenPartMatched_B.SetMarkerColor(ROOT.kMagenta+1)
inHisto_GenPartMatched_B.SetLineColor(ROOT.kMagenta+1)
inHisto_GenPartMatched_B.SetLineWidth(2)
inHisto_GenPartMatched_B.SetMarkerSize(1.2)
factor = 1.
inHisto_GenPartMatched_B.Scale(factor/inHisto_GenPartMatched_B.Integral())                                                                                                                              
inHisto_GenPartMatched_B.Draw("samehist")
inHisto_GenPartMatched_B.SetStats(0)
#inHisto_GenPartMatched_B.GetXaxis().SetRangeUser(0,20)

leg =ROOT.TLegend(0.75,0.75,0.9,0.9)
leg.SetHeader("Type of GenJets")
leg.AddEntry(inHisto_GenPartMatched_L,"L GenJets")
leg.AddEntry(inHisto_GenPartMatched_C,"C GenJets")
leg.AddEntry(inHisto_GenPartMatched_B,"B GenJets")

leg.Draw('same')

outFile = ROOT.TFile('SVsMatchedtoGenParts_pt_norm.root', 'recreate')
outFile.cd()
inHisto_GenPartMatched_B.Write("h,same")
inHisto_GenPartMatched_C.Write("h,same")
inHisto_GenPartMatched_L.Write("h,same")
#outFile.Close()
canvas.SaveAs('SVsMatchedtoGenParts_mass_norm.pdf')
canvas.Close()
