#include <iostream>
#include <chrono>

#include <TFile.h>
#include <TTreeReader.h>
#include <TTreeReaderArray.h>

int main(int argc, char** argv){
  auto t1(std::chrono::steady_clock::now());
  auto* inputFile = TFile::Open("root://cms-xrd-global.cern.ch//store/data/Run2016D/SingleMuon/NANOAOD/Nano1June2019-v1/40000/09A9474C-D502-7446-940B-129D9F56B01B.root");
  if (!inputFile || inputFile->IsZombie()) {
    std::cout << "[exitcode = 1] -- input file could not be opened (null address, or IsZombie)" << std::endl;
    return 1;
  }

  TTreeReader treeReader("Events", inputFile);
  TTreeReaderValue<uint> nMuon(treeReader, "nMuon");
  TTreeReaderArray<float> Muon_pt(treeReader, "Muon_pt");
  TTreeReaderArray<float> Muon_eta(treeReader, "Muon_eta");
  TTreeReaderArray<float> Muon_phi(treeReader, "Muon_phi");
  TTreeReaderArray<float> Muon_mass(treeReader, "Muon_mass");

  auto t2(std::chrono::steady_clock::now());
  long long eventsProcessed(0);
  while (treeReader.Next()) {
    assert(*nMuon == Muon_pt.GetSize());
    assert(*nMuon == Muon_eta.GetSize());
    assert(*nMuon == Muon_phi.GetSize());
    assert(*nMuon == Muon_mass.GetSize());
    ++eventsProcessed;
  }

  auto t3(std::chrono::steady_clock::now());
  std::chrono::duration<double> time_diff1(t2-t1);
  std::chrono::duration<double> time_diff2(t3-t2);
  std::chrono::duration<double> time_diff3(t3-t1);

  std::cout << "Time - Setup and Remote Data Access = " << time_diff1.count() << "s\n";
  std::cout << "Time - Analysis of " << eventsProcessed << " Events = " << time_diff2.count() << "s\n";
  std::cout << "Time - Total = " << time_diff3.count() << "s\n";

  return 0;
}
