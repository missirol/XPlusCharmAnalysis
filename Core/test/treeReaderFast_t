#include <iostream>
#include <chrono>

#include <TFile.h>
#include <ROOT/TTreeReaderFast.hxx>
#include <ROOT/TTreeReaderValueFast.hxx>

int main(int argc, char** argv){
  auto t1(std::chrono::steady_clock::now());
  auto* inputFile = TFile::Open("/nfs/dust/cms/user/missirol/test/xPlusCharm/test01/CMSSW_11_1_0_patch1/src/XPlusCharmAnalysis/Core/test/nanoAOD_testFile.root");
  if (!inputFile || inputFile->IsZombie()) {
    std::cout << "[exitcode = 1] -- input file could not be opened (null address, or IsZombie)" << std::endl;
    return 1;
  }

  ROOT::Experimental::TTreeReaderFast treeReader("Events", inputFile);
  ROOT::Experimental::TTreeReaderValueFast<uint> nMuon(treeReader, "nMuon");
  ROOT::Experimental::TTreeReaderValueFast<float> Muon_pt(treeReader, "Muon_pt");
  ROOT::Experimental::TTreeReaderValueFast<float> Muon_eta(treeReader, "Muon_eta");
  ROOT::Experimental::TTreeReaderValueFast<float> Muon_phi(treeReader, "Muon_phi");
  ROOT::Experimental::TTreeReaderValueFast<float> Muon_mass(treeReader, "Muon_mass");
  treeReader.SetEntry(0);

  auto t2(std::chrono::steady_clock::now());
  long long eventsProcessed(0);
  for (auto reader_idx : treeReader) {
    assert(reader_idx == eventsProcessed);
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
