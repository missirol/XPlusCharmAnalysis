import ROOT
from ROOT import TFile, TBrowser, TTree
import cppyy.ll

f = TFile("nanoAOD_MC_testFile.root")
myTree = f.Get("Events")

reader = ROOT.TTreeReader("Events", f)
nTrueInt = ROOT.TTreeReaderValue(ROOT.Float_t)(reader, "Pileup_nTrueInt")



c = ROOT.TCanvas("c")
#myTree.Draw("Pileup_nTrueInt")
histo = ROOT.TH1F("histo", "nTrueInt", 100, 0, 100)
#nTrueInt = myTree.GetBranch("Pileup_nTrueInt")
#nentries = nTrueInt.GetEntries()
#nTrueInt.Draw()
#for entry in range(nentries):
#  histo.Fill(nTrueInt.GetEvent(entry))
while reader.Next() :
  value = nTrueInt.Get()
  print(type(*value))
  #histo.Fill(*value)
histo.Draw()
c.Update()
f.Close()
input("close")
