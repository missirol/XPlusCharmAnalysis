import ROOT

from XPlusCharmAnalysis.Core.utils.analysis.efficiency import get_efficiency_graph

inFile = ROOT.TFile('/work/adoinaki/msc_thesis/test_210917/CMSSW_10_6_18/src/tmp2.root')

inTree = inFile.Get('Events')

for parameter in ['eta', 'pt'] :
 
 for algorithm in ['CSVV2', 'DeepB', 'DeepFlavB']:
 
  inHisto_N_B = inFile.Get('B_RecoJet_{}_num_{}'.format(parameter,algorithm))

  inHisto_D_B = inFile.Get('B_RecoJet_{}'.format(parameter))

  theEffGraph = get_efficiency_graph(inHisto_N_B, inHisto_D_B)

  inHisto_N_L = inFile.Get('L_RecoJet_{}_num_{}'.format(parameter,algorithm))

  inHisto_D_L = inFile.Get('L_RecoJet_{}'.format(parameter))

  theMistGraph = get_efficiency_graph(inHisto_N_L, inHisto_D_L)
 
  inHisto_N_C = inFile.Get('C_RecoJet_{}_num_{}'.format(parameter,algorithm))

  inHisto_D_C = inFile.Get('C_RecoJet_{}'.format(parameter))
 
  theMistGraph2 = get_efficiency_graph(inHisto_N_C, inHisto_D_C)
 
  canvas = ROOT.TCanvas('c1', 'c1',1200, 1000)
  canvas.cd()
  theEffGraph.SetLineColor(ROOT.kRed)
  theEffGraph.SetMarkerColor(ROOT.kRed)
  theEffGraph.SetLineWidth(2)
  theEffGraph.SetMarkerSize(1.2)                                                                                                                                    

  theMistGraph.SetLineColor(ROOT.kBlue)
  theMistGraph.SetMarkerColor(ROOT.kBlue)
  theMistGraph.SetLineWidth(2)
  theMistGraph.SetMarkerSize(1.2)                                                                                                                                   

  theMistGraph2.SetLineColor(ROOT.kOrange)
  theMistGraph2.SetMarkerColor(ROOT.kOrange)
  theMistGraph2.SetLineWidth(2)
  theMistGraph2.SetMarkerSize(1.2)

  mg =ROOT.TMultiGraph()
  mg.SetTitle("B-tagging {};{}".format(algorithm,parameter))
  mg.Add(theEffGraph)
  mg.Add(theMistGraph)
  mg.Add(theMistGraph2)
  mg.Draw('alp')

  leg =ROOT.TLegend(0.25,0.25,0.4,0.4)
  leg.AddEntry(theEffGraph,"B-tagging Efficiency")
  leg.AddEntry(theMistGraph,"Mistagging Rate,L")
  leg.AddEntry(theMistGraph2,"Mistagging Rate,C")
  leg.Draw()
  canvas.SaveAs('Efficiency_{}_{}.pdf'.format(algorithm, parameter))
  canvas.Close()
  
  
  outFile = ROOT.TFile('Efficiency_{}_{}.root'.format(algorithm, parameter), 'recreate')

  outFile.cd()
  inHisto_N_B.Write()
  inHisto_D_B.Write()
  inHisto_N_L.Write()
  inHisto_D_L.Write()
  inHisto_N_C.Write()
  inHisto_D_C.Write()
  theEffGraph.Write()
  theMistGraph.Write()
  theMistGraph2.Write()
  mg.Write()
  outFile.Close()

