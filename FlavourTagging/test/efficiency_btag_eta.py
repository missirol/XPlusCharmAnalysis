import ROOT

from XPlusCharmAnalysis.Core.utils.analysis.efficiency import get_efficiency_graph

inFile = ROOT.TFile('/work/adoinaki/msc_thesis/test_210917/CMSSW_10_6_18/src/tmp2.root')

inTree = inFile.Get('Events')

inHisto_N_B_CSVV2 = inFile.Get('B_RecoJet_eta_num_CSVV2')

inHisto_D_B = inFile.Get('B_RecoJet_eta')

theEffGraph_CSVV2 = get_efficiency_graph(inHisto_N_B_CSVV2, inHisto_D_B)

inHisto_N_B_DeepB = inFile.Get('B_RecoJet_eta_num_DeepB')

theEffGraph_DeepB = get_efficiency_graph(inHisto_N_B_DeepB, inHisto_D_B)

inHisto_N_B_DeepFlavB = inFile.Get('B_RecoJet_eta_num_DeepFlavB')

theEffGraph_DeepFlavB = get_efficiency_graph(inHisto_N_B_DeepFlavB, inHisto_D_B)

canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
canvas.cd()
theEffGraph_CSVV2.SetLineColor(ROOT.kRed)
theEffGraph_CSVV2.SetMarkerColor(ROOT.kRed)
theEffGraph_CSVV2.SetLineWidth(2)
theEffGraph_CSVV2.SetMarkerSize(1.2)                                                        

theEffGraph_DeepB.SetLineColor(ROOT.kBlue)
theEffGraph_DeepB.SetMarkerColor(ROOT.kBlue)
theEffGraph_DeepB.SetLineWidth(2)
theEffGraph_DeepB.SetMarkerSize(1.2)

theEffGraph_DeepFlavB.SetLineColor(ROOT.kOrange)
theEffGraph_DeepFlavB.SetMarkerColor(ROOT.kOrange)
theEffGraph_DeepFlavB.SetLineWidth(2)
theEffGraph_DeepFlavB.SetMarkerSize(1.2)
                                                      
mg =ROOT.TMultiGraph()
mg.SetTitle("B-tagging Efficiency;\eta;Efficiency")
mg.Add(theEffGraph_CSVV2)
mg.Add(theEffGraph_DeepB)
mg.Add(theEffGraph_DeepFlavB)
mg.Draw('alp')

leg =ROOT.TLegend(0.2,0.2,0.37,0.37)
leg.SetHeader("B-tagging algorithms")
leg.AddEntry(theEffGraph_CSVV2,"CSVV2 algorithm")
leg.AddEntry(theEffGraph_DeepB,"DeepB algorithm")
leg.AddEntry(theEffGraph_DeepFlavB,"DeepFlavB algorithm")
leg.Draw()

canvas.SaveAs('B_Eta_Efficiency.pdf')
canvas.Close()

outFile = ROOT.TFile('B_Eta_Efficiency.root', 'recreate')

outFile.cd()
inHisto_N_B_CSVV2.Write()
inHisto_D_B.Write()
inHisto_N_B_DeepB.Write()
inHisto_N_B_DeepFlavB.Write()
theEffGraph_CSVV2.Write()
theEffGraph_DeepB.Write()
theEffGraph_DeepFlavB.Write()
mg.Write()
outFile.Close()
