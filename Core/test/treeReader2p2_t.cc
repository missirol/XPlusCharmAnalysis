#include <iostream>
#include <chrono>
#include <memory>
#include <limits>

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

  std::map<std::string, std::unique_ptr<ROOT::Internal::TTreeReaderValueBase>> mapTRV;
  mapTRV.insert(std::make_pair("nMuon", std::make_unique<TTreeReaderValue<uint>>(treeReader, "nMuon")));
  mapTRV.insert(std::make_pair("Muon_pt", std::make_unique<TTreeReaderValue<float>>(treeReader, "Muon_pt")));

  auto t2(std::chrono::steady_clock::now());
  long long eventsProcessed(0);
  while (treeReader.Next()) {
    ++eventsProcessed;

    auto* const trvp_nMuon = dynamic_cast<TTreeReaderValue<uint>*>(mapTRV.at("nMuon").get());
    auto* const trvp_Muon_pt = dynamic_cast<TTreeReaderValue<float>*>(mapTRV.at("Muon_pt").get());

    uint const nMuon(*(trvp_nMuon->Get()));
    float const* Muon_pt(trvp_Muon_pt->Get());

    assert(nMuon == nMuon);
    for(size_t iii=0; iii<nMuon; ++iii){
      assert(Muon_pt[iii] > -1.);
    }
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
