import ROOT

from ROOT import TGraph2D

from XPlusCharmAnalysis.Core.utils.analysis.efficiency import get_efficiency_graph

from array import array

inFile = ROOT.TFile('/work/adoinaki/msc_thesis/test_210917/CMSSW_10_6_18/src/tmp9.root')

inTree = inFile.Get('Events')

for parameter in ['pt'] :

 inHisto_N_C_DeepC = inFile.Get('C_RecoJet_{}_num_DeepC'.format(parameter))

 inHisto_D_C = inFile.Get('C_RecoJet_{}'.format(parameter))

 theEffGraph_DeepC = get_efficiency_graph(inHisto_N_C_DeepC, inHisto_D_C)

 inHisto_N_B_DeepC = inFile.Get('B_RecoJet_{}_num_DeepC'.format(parameter))

 inHisto_D_B = inFile.Get('B_RecoJet_{}'.format(parameter))

 theMisGraph_B_DeepC = get_efficiency_graph(inHisto_N_B_DeepC, inHisto_D_B)

 inHisto_N_L_DeepC = inFile.Get('L_RecoJet_{}_num_DeepC'.format(parameter))

 inHisto_D_L = inFile.Get('L_RecoJet_{}'.format(parameter))

 theMisGraph_L_DeepC = get_efficiency_graph(inHisto_N_L_DeepC, inHisto_D_L)
 
 inHisto_N_C_DeepFlavC = inFile.Get('C_RecoJet_{}_num_DeepFlavC'.format(parameter))

 theEffGraph_DeepFlavC = get_efficiency_graph(inHisto_N_C_DeepFlavC, inHisto_D_C)

 inHisto_N_B_DeepFlavC = inFile.Get('B_RecoJet_{}_num_DeepFlavC'.format(parameter))

 theMisGraph_B_DeepFlavC = get_efficiency_graph(inHisto_N_B_DeepFlavC, inHisto_D_B)

 inHisto_N_L_DeepFlavC = inFile.Get('L_RecoJet_{}_num_DeepFlavC'.format(parameter))

 theMisGraph_L_DeepFlavC = get_efficiency_graph(inHisto_N_L_DeepFlavC, inHisto_D_L)
 
 inHisto_D_CvB = inFile.Get('All_RecoJet_btagDeepFlavCvB')
 
 inHisto_B_D_CvB = inFile.Get('B_RecoJet_btagDeepFlavCvB')

 inHisto_C_D_CvB = inFile.Get('C_RecoJet_btagDeepFlavCvB')

 inHisto_L_D_CvB = inFile.Get('L_RecoJet_btagDeepFlavCvB')

 inHisto_D_CvL = inFile.Get('All_RecoJet_btagDeepFlavCvL')
 
 inHisto_B_D_CvL = inFile.Get('B_RecoJet_btagDeepFlavCvL')

 inHisto_C_D_CvL = inFile.Get('C_RecoJet_btagDeepFlavCvL')

 inHisto_L_D_CvL = inFile.Get('L_RecoJet_btagDeepFlavCvL')
 
 inHisto_D_CvL_B = inFile.Get('All_RecoJet_btagDeepFlavCvL_B')
 
 inHisto_B_D_CvL_B = inFile.Get('B_RecoJet_btagDeepFlavCvL_B')
 
 inHisto_C_D_CvL_B = inFile.Get('C_RecoJet_btagDeepFlavCvL_B') 
 
 inHisto_L_D_CvL_B = inFile.Get('L_RecoJet_btagDeepFlavCvL_B') 
 
 

 canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
 canvas.cd()

 inHisto_L_D_CvL.SetMarkerColor(ROOT.kOrange)
 inHisto_L_D_CvL.SetLineColor(ROOT.kOrange)
 inHisto_L_D_CvL.SetLineWidth(2)
 inHisto_L_D_CvL.SetMarkerSize(1.2)
 factor = 1.
 # inHisto_L_D_CvL.Scale(factor/inHisto_L_D_CvL.GetEntries())                                                                                                                                              
# inHisto_L_D_CvL.Scale(factor/inHisto_L_D_CvL.Integral())
 inHisto_L_D_CvL.SetTitle("All RecoJets, DeepJet algorithm, CvL discriminator;CvL;Number of Events")
 inHisto_L_D_CvL.Draw('samehist')
 inHisto_L_D_CvL.SetStats(0)


 inHisto_C_D_CvL.SetMarkerColor(ROOT.kBlue)
 inHisto_C_D_CvL.SetLineColor(ROOT.kBlue)
 inHisto_C_D_CvL.SetLineWidth(2)
 inHisto_C_D_CvL.SetMarkerSize(1.2)
 factor = 1.
 #inHisto_C_D_CvL.Scale(factor/inHisto_C_D_CvL.Integral())                                                                                                                                                 
 #inHisto_C_D_CvB.Scale(factor/inHisto_C_D_CvB.GetEntries())                                                                                                                                               
 inHisto_C_D_CvL.Draw('samehist')
 inHisto_C_D_CvL.SetStats(0)


 inHisto_B_D_CvL.SetMarkerColor(ROOT.kRed)
 inHisto_B_D_CvL.SetLineColor(ROOT.kRed)
 inHisto_B_D_CvL.SetLineWidth(2)
 inHisto_B_D_CvL.SetMarkerSize(1.2)
 factor = 1.
 #inHisto_B_D_CvL.Scale(factor/inHisto_B_D_CvL.Integral())
 #inHisto_B_D_CvL.Scale(factor/inHisto_B_D_CvL.GetEntries())                                                                                                                                               
 inHisto_B_D_CvL.Draw("samehist")
 inHisto_B_D_CvL.SetStats(0)


 leg =ROOT.TLegend(0.4,0.4,0.6,0.6)
 leg.SetHeader("Type of Recojets")
 leg.AddEntry(inHisto_L_D_CvL,"L Recojets")
 leg.AddEntry(inHisto_C_D_CvL,"C Recojets")
 leg.AddEntry(inHisto_B_D_CvL,"B Recojets")

 leg.Draw('same')

 outFile = ROOT.TFile('Reco_DeepJet_CvB.root', 'recreate')
 outFile.cd()
 inHisto_B_D_CvB.Write("h,same")
 inHisto_C_D_CvB.Write("h,same")
 inHisto_L_D_CvB.Write("h,same")
 outFile.Close()
 canvas.SaveAs('Reco_DeepJet_CvL.pdf')
 canvas.Close()


 canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
 canvas.cd()
 canvas.SetRightMargin(0.09)
 canvas.SetLeftMargin(0.15)
 canvas.SetBottomMargin(0.15)

 inHisto_D_CvL_B.SetTitle("All RecoJets, DeepJet algorithm, discriminators CvB vs CvL;CvL;CvB")
 inHisto_D_CvL_B.Draw("colz")
 
 outFile = ROOT.TFile('All_DeepJet_denominators.root', 'recreate')
 outFile.cd()
 inHisto_D_CvL.Write()
 inHisto_D_CvB.Write()
 inHisto_D_CvL_B.Write()
 outFile.Close()
# canvas.SaveAs('All_DeepJet_denominators.pdf')
 canvas.Close()


 canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
 canvas.cd()
 canvas.SetRightMargin(0.09)
 canvas.SetLeftMargin(0.15)
 canvas.SetBottomMargin(0.15)

 inHisto_B_D_CvL_B.SetTitle("B RecoJets, DeepJet algorithm, discriminators CvB vs CvL;CvL;CvB")
 inHisto_B_D_CvL_B.Draw("colz")

 outFile = ROOT.TFile('B_DeepJet_denominators.root', 'recreate')
 outFile.cd()
 inHisto_B_D_CvL_B.Write()
 outFile.Close()
# canvas.SaveAs('B_DeepJet_denominators.pdf')
 canvas.Close()

 canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
 canvas.cd()
 canvas.SetRightMargin(0.09)
 canvas.SetLeftMargin(0.15)
 canvas.SetBottomMargin(0.15)

 inHisto_C_D_CvL_B.SetTitle("C RecoJets, DeepJet algorithm, discriminators CvB vs CvL;CvL;CvB")
 inHisto_C_D_CvL_B.Draw("colz")

 outFile = ROOT.TFile('C_DeepJet_denominators.root', 'recreate')
 outFile.cd()
 inHisto_C_D_CvL_B.Write()
 outFile.Close()
 #canvas.SaveAs('C_DeepJet_denominators.pdf')
 canvas.Close()

 canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
 canvas.cd()
 canvas.SetRightMargin(0.09)
 canvas.SetLeftMargin(0.15)
 canvas.SetBottomMargin(0.15)

 inHisto_L_D_CvL_B.SetTitle("L RecoJets, DeepJet algorithm, discriminators CvB vs CvL;CvL;CvB")
 inHisto_L_D_CvL_B.Draw("colz")

 outFile = ROOT.TFile('L_DeepJet_denominators.root', 'recreate')
 outFile.cd()
 inHisto_L_D_CvL_B.Write()
 outFile.Close()
 #canvas.SaveAs('L_DeepJet_denominators.pdf')
 canvas.Close()


 canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
 canvas.cd()
 canvas.SetRightMargin(0.09)
 canvas.SetLeftMargin(0.15)
 canvas.SetBottomMargin(0.15)
 theEffGraph_DeepC.SetLineColor(ROOT.kRed)
 theEffGraph_DeepC.SetMarkerColor(ROOT.kRed)
 theEffGraph_DeepC.SetLineWidth(2)
 theEffGraph_DeepC.SetMarkerSize(1.2)

 theEffGraph_DeepFlavC.SetLineColor(ROOT.kBlue)
 theEffGraph_DeepFlavC.SetMarkerColor(ROOT.kBlue)
 theEffGraph_DeepFlavC.SetLineWidth(2)
 theEffGraph_DeepFlavC.SetMarkerSize(1.2)

 mg =ROOT.TMultiGraph()
 mg.SetTitle("C-tagging Efficiency;pT;Efficiency".format(parameter))
 mg.Add(theEffGraph_DeepC)
 mg.Add(theEffGraph_DeepFlavC)
 mg.Draw('alp')

 leg =ROOT.TLegend(0.27,0.27,0.4,0.4)
 leg.SetHeader("C-tagging algorithms")
 leg.AddEntry(theEffGraph_DeepC,"DeepC")
 leg.AddEntry(theEffGraph_DeepFlavC,"DeepFlavC")
 leg.Draw()

# canvas.SaveAs('C_Efficiency_{}_tight.pdf'.format(parameter))
 canvas.Close()
 
 
 canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
 canvas.cd()
 canvas.SetRightMargin(0.09)
 canvas.SetLeftMargin(0.15)
 canvas.SetBottomMargin(0.15)
 theMisGraph_B_DeepC.SetLineColor(ROOT.kRed)
 theMisGraph_B_DeepC.SetMarkerColor(ROOT.kRed)
 theMisGraph_B_DeepC.SetLineWidth(2)
 theMisGraph_B_DeepC.SetMarkerSize(1.2)

 theMisGraph_B_DeepFlavC.SetLineColor(ROOT.kBlue)
 theMisGraph_B_DeepFlavC.SetMarkerColor(ROOT.kBlue)
 theMisGraph_B_DeepFlavC.SetLineWidth(2)
 theMisGraph_B_DeepFlavC.SetMarkerSize(1.2)

 mg =ROOT.TMultiGraph()
 mg.SetTitle("Mistag rate of B;pT;Mistag Rate".format(parameter))
 mg.Add(theMisGraph_B_DeepC)
 mg.Add(theMisGraph_B_DeepFlavC)
 mg.Draw('alp')

 leg =ROOT.TLegend(0.27,0.27,0.4,0.4)
 leg.SetHeader("C-tagging algorithms")
 leg.AddEntry(theMisGraph_B_DeepC,"DeepC algorithm")
 leg.AddEntry(theMisGraph_B_DeepFlavC,"DeepFlavC algorithm")
 leg.Draw()

# canvas.SaveAs('Mistag_B_{}_tight.pdf'.format(parameter))
 canvas.Close()

 canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
 canvas.cd()
 canvas.SetRightMargin(0.09)
 canvas.SetLeftMargin(0.15)
 canvas.SetBottomMargin(0.15)
 theMisGraph_L_DeepC.SetLineColor(ROOT.kRed)
 theMisGraph_L_DeepC.SetMarkerColor(ROOT.kRed)
 theMisGraph_L_DeepC.SetLineWidth(2)
 theMisGraph_L_DeepC.SetMarkerSize(1.2)

 theMisGraph_L_DeepFlavC.SetLineColor(ROOT.kBlue)
 theMisGraph_L_DeepFlavC.SetMarkerColor(ROOT.kBlue)
 theMisGraph_L_DeepFlavC.SetLineWidth(2)
 theMisGraph_L_DeepFlavC.SetMarkerSize(1.2)

 mg =ROOT.TMultiGraph()
 mg.SetTitle("Mistag Rate of L;pT;Mistag Rate".format(parameter))
 mg.Add(theMisGraph_L_DeepC)
 mg.Add(theMisGraph_L_DeepFlavC)
 mg.Draw('alp')

 leg =ROOT.TLegend(0.27,0.27,0.4,0.4)
 leg.SetHeader("C-tagging algorithms")
 leg.AddEntry(theMisGraph_L_DeepC,"DeepC algorithm")
 leg.AddEntry(theMisGraph_L_DeepFlavC,"DeepFlavC algorithm")
 leg.Draw()

# canvas.SaveAs('Mistag_L_{}_tight.pdf'.format(parameter))
 canvas.Close()
