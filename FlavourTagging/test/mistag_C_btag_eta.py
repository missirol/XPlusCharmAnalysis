import ROOT

from XPlusCharmAnalysis.Core.utils.analysis.efficiency import get_efficiency_graph

inFile = ROOT.TFile('/work/adoinaki/msc_thesis/test_210917/CMSSW_10_6_18/src/tmp3.root')

inTree = inFile.Get('Events')

inHisto_N_C_CSVV2 = inFile.Get('C_RecoJet_eta_num_CSVV2')

inHisto_D_C = inFile.Get('C_RecoJet_eta')

theMisGraph_C_CSVV2 = get_efficiency_graph(inHisto_N_C_CSVV2, inHisto_D_C,[-3,3])

inHisto_N_C_DeepB = inFile.Get('C_RecoJet_eta_num_DeepB')

theMisGraph_C_DeepB = get_efficiency_graph(inHisto_N_C_DeepB, inHisto_D_C,[-3,3])

inHisto_N_C_DeepFlavB = inFile.Get('C_RecoJet_eta_num_DeepFlavB')

theMisGraph_C_DeepFlavB = get_efficiency_graph(inHisto_N_C_DeepFlavB, inHisto_D_C,[-3,3])

canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
canvas.cd()
canvas.SetRightMargin(0.09)
canvas.SetLeftMargin(0.15)
canvas.SetBottomMargin(0.15)

theMisGraph_C_CSVV2.SetLineColor(ROOT.kRed)
theMisGraph_C_CSVV2.SetMarkerColor(ROOT.kRed)
theMisGraph_C_CSVV2.SetLineWidth(2)
theMisGraph_C_CSVV2.SetMarkerSize(1.2)

theMisGraph_C_DeepB.SetLineColor(ROOT.kBlue)
theMisGraph_C_DeepB.SetMarkerColor(ROOT.kBlue)
theMisGraph_C_DeepB.SetLineWidth(2)
theMisGraph_C_DeepB.SetMarkerSize(1.2)

theMisGraph_C_DeepFlavB.SetLineColor(ROOT.kOrange)
theMisGraph_C_DeepFlavB.SetMarkerColor(ROOT.kOrange)
theMisGraph_C_DeepFlavB.SetLineWidth(2)
theMisGraph_C_DeepFlavB.SetMarkerSize(1.2)

mg =ROOT.TMultiGraph()
mg.SetTitle("Average Mistag Rate of C;\eta;Mistag Rate")
mg.Add(theMisGraph_C_CSVV2)
mg.Add(theMisGraph_C_DeepB)
mg.Add(theMisGraph_C_DeepFlavB)
mg.Draw('alp')

leg =ROOT.TLegend(0.4,0.4,0.6,0.6)
leg.SetHeader("B-tagging algorithms")
leg.AddEntry(theMisGraph_C_CSVV2,"CSVV2 algorithm")
leg.AddEntry(theMisGraph_C_DeepB,"DeepB algorithm")
leg.AddEntry(theMisGraph_C_DeepFlavB,"DeepFlavB algorithm")
leg.Draw()

canvas.SaveAs('Average_Mistag_C_twiki.pdf')
canvas.Close()

outFile = ROOT.TFile('B_Eta_Mistag_C_reb.root', 'recreate')

outFile.cd()
inHisto_N_C_CSVV2.Write()
inHisto_D_C.Write()
inHisto_N_C_DeepB.Write()
inHisto_N_C_DeepFlavB.Write()
theMisGraph_C_CSVV2.Write()
theMisGraph_C_DeepB.Write()
theMisGraph_C_DeepFlavB.Write()
mg.Write()
outFile.Close()
