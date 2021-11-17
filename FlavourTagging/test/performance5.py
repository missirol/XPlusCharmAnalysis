import ROOT
import math
from XPlusCharmAnalysis.Core.utils.analysis.efficiency import get_efficiency_graph

inFile = ROOT.TFile('/work/adoinaki/msc_thesis/test_210917/CMSSW_10_6_18/src/tmp14.root')

inTree = inFile.Get('Events')

inHisto_GenPartMatched_B_N = inFile.Get('MatchedToGenPartB_SV_mass_num')
inHisto_GenPartMatched_B = inFile.Get('MatchedToGenPartB_SV_phi')
inHisto_eff = get_efficiency_graph(inHisto_GenPartMatched_B_N, inHisto_GenPartMatched_B)


inHisto_GenPartMatched_L_N = inFile.Get('MatchedToGenPartL_SV_pt_num')
inHisto_GenPartMatched_L = inFile.Get('MatchedToGenPartL_SV_phi')
inHisto_mistag_L = get_efficiency_graph(inHisto_GenPartMatched_L_N, inHisto_GenPartMatched_L)

inHisto_GenPartMatched_C_N = inFile.Get('MatchedToGenPartC_SV_pt_num')
inHisto_GenPartMatched_C = inFile.Get('MatchedToGenPartC_SV_phi')
#inHisto_GenPartMatched_C_N.Rebin(2)
#inHisto_GenPartMatched_C.Rebin(2)
inHisto_mistag_C = get_efficiency_graph(inHisto_GenPartMatched_C_N, inHisto_GenPartMatched_C)

canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
canvas.cd()
canvas.SetRightMargin(0.09)
canvas.SetLeftMargin(0.15)
canvas.SetBottomMargin(0.15)
inHisto_eff.SetLineColor(ROOT.kRed)
inHisto_eff.SetMarkerColor(ROOT.kRed)
inHisto_eff.SetLineWidth(2)
inHisto_eff.SetMarkerSize(1.2)

inHisto_eff.SetTitle("Soft b-tagging Average Efficiency;\eta;Average Efficiency")
inHisto_eff.Draw('alp')
#inHisto_eff.GetXaxis().SetRangeUser(0,25)

#canvas.SaveAs('SoftB_AvgEfficiency_eta.pdf')
canvas.Close()

outFile = ROOT.TFile('SoftB_AvgEfficiency_eta.root','recreate')

outFile.cd()
inHisto_GenPartMatched_B_N.Write()
inHisto_GenPartMatched_B.Write()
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

inHisto_mistag_L.SetTitle("Soft b-tagging Average Mistag Rate of L;\eta;Average Mistag Rate")
inHisto_mistag_L.Draw('alp')
#inHisto_mistag_L.GetXaxis().SetRangeUser(0,25)

#canvas.SaveAs('SoftB_AvgMistagL_eta.pdf')
canvas.Close()

outFile = ROOT.TFile('SoftB_AvgMistagL_eta.root','recreate')

outFile.cd()
inHisto_GenPartMatched_L_N.Write()
inHisto_GenPartMatched_L.Write()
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

inHisto_mistag_C.SetTitle("Soft b-tagging Average Mistag Rate of C;\eta;Average Mistag Rate")
inHisto_mistag_C.Draw('alp')
#inHisto_mistag_C.GetXaxis().SetRangeUser(0,25)

#canvas.SaveAs('SoftB_AvgMistagC_eta.pdf')
canvas.Close()

outFile = ROOT.TFile('SoftB_AvgMistagC_eta.root','recreate')

outFile.cd()
inHisto_GenPartMatched_C_N.Write()
inHisto_GenPartMatched_C.Write()
outFile.Close()


canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
canvas.cd()

canvas.SetRightMargin(0.09)
canvas.SetLeftMargin(0.15)
canvas.SetBottomMargin(0.15)

inHisto_GenPartMatched_L.SetMarkerColor(ROOT.kOrange)
inHisto_GenPartMatched_L.SetLineColor(ROOT.kOrange)
inHisto_GenPartMatched_L.SetLineWidth(2)
inHisto_GenPartMatched_L.SetMarkerSize(1.2)
factor = 1.
inHisto_GenPartMatched_L.Scale(factor/inHisto_GenPartMatched_L.Integral())                                                                                                                                                   
inHisto_GenPartMatched_L.SetTitle("SVs Matched to GenParticle;\phi;Number of SVs")
inHisto_GenPartMatched_L.Draw('samehist')
inHisto_GenPartMatched_L.SetStats(0)
inHisto_GenPartMatched_L.GetXaxis().SetRangeUser(-3,3)
inHisto_GenPartMatched_L.GetYaxis().SetRangeUser(0.012,0.018) 
inHisto_GenPartMatched_C.SetMarkerColor(ROOT.kBlue)
inHisto_GenPartMatched_C.SetLineColor(ROOT.kBlue)
inHisto_GenPartMatched_C.SetLineWidth(2)
inHisto_GenPartMatched_C.SetMarkerSize(1.2)
factor = 1.
inHisto_GenPartMatched_C.Scale(factor/inHisto_GenPartMatched_C.Integral())                                                                                                                             
inHisto_GenPartMatched_C.Draw('samehist')
inHisto_GenPartMatched_C.SetStats(0)
#inHisto_GenPartMatched_C.GetXaxis().SetRangeUser(0,20)

inHisto_GenPartMatched_B.SetMarkerColor(ROOT.kRed)
inHisto_GenPartMatched_B.SetLineColor(ROOT.kRed)
inHisto_GenPartMatched_B.SetLineWidth(2)
inHisto_GenPartMatched_B.SetMarkerSize(1.2)
factor = 1.
inHisto_GenPartMatched_B.Scale(factor/inHisto_GenPartMatched_B.Integral())                                                                                                                              
inHisto_GenPartMatched_B.Draw("samehist")
inHisto_GenPartMatched_B.SetStats(0)
#inHisto_GenPartMatched_B.GetXaxis().SetRangeUser(0,20)

leg =ROOT.TLegend(0.2,0.2,0.4,0.4)
leg.SetHeader("Type of GenParts")
leg.AddEntry(inHisto_GenPartMatched_L,"L GenParts")
leg.AddEntry(inHisto_GenPartMatched_C,"C GenParts")
leg.AddEntry(inHisto_GenPartMatched_B,"B GenParts")

leg.Draw('same')

outFile = ROOT.TFile('SVsMatchedtoGenParts_phi.root', 'recreate')
outFile.cd()
inHisto_GenPartMatched_B.Write("h,same")
inHisto_GenPartMatched_C.Write("h,same")
inHisto_GenPartMatched_L.Write("h,same")
#outFile.Close()
canvas.SaveAs('SVsMatchedtoGenParts_phi_norm.pdf')
canvas.Close()
