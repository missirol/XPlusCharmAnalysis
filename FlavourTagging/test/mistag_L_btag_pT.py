import ROOT

from XPlusCharmAnalysis.Core.utils.analysis.efficiency import get_efficiency_graph

inFile = ROOT.TFile('/work/adoinaki/msc_thesis/test_210917/CMSSW_10_6_18/src/tmp2.root')

inTree = inFile.Get('Events')

inHisto_N_L_CSVV2 = inFile.Get('L_RecoJet_pt_num_CSVV2')

inHisto_D_L = inFile.Get('L_RecoJet_pt')

theMisGraph_L_CSVV2 = get_efficiency_graph(inHisto_N_L_CSVV2, inHisto_D_L)

inHisto_N_L_DeepB = inFile.Get('L_RecoJet_pt_num_DeepB')

theMisGraph_L_DeepB = get_efficiency_graph(inHisto_N_L_DeepB, inHisto_D_L)

inHisto_N_L_DeepFlavB = inFile.Get('L_RecoJet_pt_num_DeepFlavB')

theMisGraph_L_DeepFlavB = get_efficiency_graph(inHisto_N_L_DeepFlavB, inHisto_D_L)

canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
canvas.cd()
theMisGraph_L_CSVV2.SetLineColor(ROOT.kRed)
theMisGraph_L_CSVV2.SetMarkerColor(ROOT.kRed)
theMisGraph_L_CSVV2.SetLineWidth(2)
theMisGraph_L_CSVV2.SetMarkerSize(1.2)

theMisGraph_L_DeepB.SetLineColor(ROOT.kBlue)
theMisGraph_L_DeepB.SetMarkerColor(ROOT.kBlue)
theMisGraph_L_DeepB.SetLineWidth(2)
theMisGraph_L_DeepB.SetMarkerSize(1.2)

theMisGraph_L_DeepFlavB.SetLineColor(ROOT.kOrange)
theMisGraph_L_DeepFlavB.SetMarkerColor(ROOT.kOrange)
theMisGraph_L_DeepFlavB.SetLineWidth(2)
theMisGraph_L_DeepFlavB.SetMarkerSize(1.2)

mg =ROOT.TMultiGraph()
mg.SetTitle("B-tagging mistag L;pT")
mg.Add(theMisGraph_L_CSVV2)                                                                                                                                                                                
mg.Add(theMisGraph_L_DeepB)
mg.Add(theMisGraph_L_DeepFlavB)
mg.Draw('alp')

leg =ROOT.TLegend(0.25,0.25,0.4,0.4)
leg.AddEntry(theMisGraph_L_CSVV2,"CSVV2 algorithm")                                                                                                                                                        
leg.AddEntry(theMisGraph_L_DeepB,"DeepB algorithm")
leg.AddEntry(theMisGraph_L_DeepFlavB,"DeepFlavB algorithm")
leg.Draw()

canvas.SaveAs('B_pT_Mistag_L.pdf')
canvas.Close()

outFile = ROOT.TFile('B_pT_Mistag_L.root', 'recreate')

outFile.cd()
inHisto_N_L_CSVV2.Write()
inHisto_D_L.Write()
inHisto_N_L_DeepB.Write()
inHisto_N_L_DeepFlavB.Write()
theMisGraph_L_CSVV2.Write()
theMisGraph_L_DeepB.Write()
theMisGraph_L_DeepFlavB.Write()
mg.Write()
outFile.Close()
