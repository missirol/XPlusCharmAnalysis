import ROOT

from XPlusCharmAnalysis.Core.utils.analysis.efficiency import get_efficiency_graph

inFile = ROOT.TFile('/work/adoinaki/msc_thesis/test_210917/CMSSW_10_6_18/src/tmp1.root')

inTree = inFile.Get('Events')

for parameter in ['eta'] :
  
 inHisto_N_B_CSVV2 = inFile.Get('B_RecoJet_{}_num_CSVV2'.format(parameter))

 inHisto_D_B = inFile.Get('B_RecoJet_{}'.format(parameter))

 theEffGraph_CSVV2 = get_efficiency_graph(inHisto_N_B_CSVV2, inHisto_D_B)#,[0,5,10,15,20,25,30,35,40,45,50,55,60,65,70,75,80,85,90,95,100,105,110,115,120,125,130,135,140,145,150,170,190,210,230,250])

 inHisto_N_B_DeepB = inFile.Get('B_RecoJet_{}_num_DeepB'.format(parameter))

 theEffGraph_DeepB = get_efficiency_graph(inHisto_N_B_DeepB, inHisto_D_B)#,[0,5,10,15,20,25,30,35,40,45,50,55,60,65,70,75,80,85,90,95,100,105,110,115,120,125,130,135,140,145,150,170,190,210,230,250])

 inHisto_N_B_DeepFlavB = inFile.Get('B_RecoJet_{}_num_DeepFlavB'.format(parameter))

 theEffGraph_DeepFlavB = get_efficiency_graph(inHisto_N_B_DeepFlavB, inHisto_D_B)#,[0,5,10,15,20,25,30,35,40,45,50,55,60,65,70,75,80,85,90,95,100,105,110,115,120,125,130,135,140,145,150,170,190,210,230,250])

 inHisto_N_C_CSVV2 = inFile.Get('C_RecoJet_{}_num_CSVV2'.format(parameter))

 inHisto_D_C = inFile.Get('C_RecoJet_{}'.format(parameter))

 theMisGraph_C_CSVV2 = get_efficiency_graph(inHisto_N_C_CSVV2, inHisto_D_C)

 inHisto_N_C_DeepB = inFile.Get('C_RecoJet_{}_num_DeepB'.format(parameter))

 theMisGraph_C_DeepB = get_efficiency_graph(inHisto_N_C_DeepB, inHisto_D_C)

 inHisto_N_C_DeepFlavB = inFile.Get('C_RecoJet_{}_num_DeepFlavB'.format(parameter))

 theMisGraph_C_DeepFlavB = get_efficiency_graph(inHisto_N_C_DeepFlavB, inHisto_D_C)

 inHisto_N_L_CSVV2 = inFile.Get('L_RecoJet_{}_num_CSVV2'.format(parameter))

 inHisto_D_L = inFile.Get('L_RecoJet_{}'.format(parameter))

 theMisGraph_L_CSVV2 = get_efficiency_graph(inHisto_N_L_CSVV2, inHisto_D_L,[-3,3])

 inHisto_N_L_DeepB = inFile.Get('L_RecoJet_{}_num_DeepB'.format(parameter))

 theMisGraph_L_DeepB = get_efficiency_graph(inHisto_N_L_DeepB, inHisto_D_L,[-3,3])

 inHisto_N_L_DeepFlavB = inFile.Get('L_RecoJet_{}_num_DeepFlavB'.format(parameter))

 theMisGraph_L_DeepFlavB = get_efficiency_graph(inHisto_N_L_DeepFlavB, inHisto_D_L,[-3,3])

 canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
 canvas.cd()
 canvas.SetRightMargin(0.09)
 canvas.SetLeftMargin(0.15)
 canvas.SetBottomMargin(0.15)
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
 mg.SetTitle("B-tagging Efficiency;\eta;Efficiency".format(parameter))
 mg.Add(theEffGraph_CSVV2)
 mg.Add(theEffGraph_DeepB)
 mg.Add(theEffGraph_DeepFlavB)
 mg.SetMaximum(0.90)
 mg.SetMinimum(0.45)
 mg.Draw('alp')

 leg =ROOT.TLegend(0.27,0.27,0.4,0.4)
 leg.SetHeader("B-tagging algorithms")
 leg.AddEntry(theEffGraph_CSVV2,"CSVV2 algorithm")
 leg.AddEntry(theEffGraph_DeepB,"DeepB algorithm")
 leg.AddEntry(theEffGraph_DeepFlavB,"DeepFlavB algorithm")
 leg.Draw()

 canvas.SaveAs('Efficiency_{}_twiki.pdf'.format(parameter))
 canvas.Close()
 

 outFile = ROOT.TFile('Efficiency_{}.root'.format(parameter), 'recreate')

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
 mg.SetTitle("Mistag rate of both C and L;pT;Mistag Rate".format(parameter))
 mg.Add(theMisGraph_C_CSVV2)
 mg.Add(theMisGraph_C_DeepB)
 mg.Add(theMisGraph_C_DeepFlavB)
 mg.Draw('alp')

 leg =ROOT.TLegend(0.27,0.27,0.4,0.4)
 leg.AddEntry(theMisGraph_C_CSVV2,"CSVV2 algorithm")
 leg.AddEntry(theMisGraph_C_DeepB,"DeepB algorithm")
 leg.AddEntry(theMisGraph_C_DeepFlavB,"DeepFlavB algorithm")
 leg.Draw()
 
 canvas.SaveAs('Mistag_L_C_{}_twiki.pdf'.format(parameter))
 canvas.Close()
 
 outFile = ROOT.TFile('Mistag_C_{}.root'.format(parameter), 'recreate')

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
 
 canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
 canvas.cd()
 canvas.SetRightMargin(0.09)
 canvas.SetLeftMargin(0.15)
 canvas.SetBottomMargin(0.15)
 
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
 mg.SetTitle("Average Mistag Rate of L;\eta;Mistag Rate".format(parameter))
 mg.Add(theMisGraph_L_CSVV2)
 mg.Add(theMisGraph_L_DeepB)
 mg.Add(theMisGraph_L_DeepFlavB)
 mg.Draw('alp')

 leg =ROOT.TLegend(0.27,0.27,0.4,0.4)
 leg.SetHeader("B-tagging algorithms")
 leg.AddEntry(theMisGraph_L_CSVV2,"CSVV2 algorithm")
 leg.AddEntry(theMisGraph_L_DeepB,"DeepB algorithm")
 leg.AddEntry(theMisGraph_L_DeepFlavB,"DeepFlavB algorithm")
 leg.Draw()

 canvas.SaveAs('Mistag_L_{}_arbitaryWP.pdf'.format(parameter))
 canvas.Close()

 outFile = ROOT.TFile('Mistag_L{}.root'.format(parameter), 'recreate')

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
