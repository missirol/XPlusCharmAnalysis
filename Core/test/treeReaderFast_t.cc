#include <iostream>
#include <chrono>
#include <string>

#include <TFile.h>
#include <ROOT/TTreeReaderFast.hxx>
#include <ROOT/TTreeReaderValueFast.hxx>

int main(int argc, char** argv) {
  if (argc == 2) {
    std::string const str(argv[1]);
    if ((str == "-h") or (str == "--help")) {
      std::cout << "treeReaderFast_t";
      std::cout << " [maxEvents=10]";
      std::cout << " [inputFilePath=root://cms-xrd-global.cern.ch//store/data/Run2016D/SingleMuon/NANOAOD/"
                   "Nano1June2019-v1/40000/09A9474C-D502-7446-940B-129D9F56B01B.root]";
      std::cout << std::endl;
      return 0;
    }
  }

  auto t1(std::chrono::steady_clock::now());

  long long const maxEvents(argc > 1 ? std::stoll(argv[1]) : 10);
  std::string const inputFilePath(argc > 2 ? std::string(argv[2])
                                           : "root://cms-xrd-global.cern.ch//store/data/Run2016D/SingleMuon/NANOAOD/"
                                             "Nano1June2019-v1/40000/09A9474C-D502-7446-940B-129D9F56B01B.root");

  auto* inputFile = TFile::Open(inputFilePath.c_str());
  if ((not inputFile) || inputFile->IsZombie()) {
    std::cout << "[exitcode = 1] -- input file could not be opened (null address, or IsZombie)" << std::endl;
    return 1;
  }

  ROOT::Experimental::TTreeReaderFast treeReader("Events", inputFile);
  ROOT::Experimental::TTreeReaderValueFast<uint> nMuon(treeReader, "nMuon");
  ROOT::Experimental::TTreeReaderValueFast<float> Muon_pt(treeReader, "Muon_pt");
  ROOT::Experimental::TTreeReaderValueFast<float> Muon_eta(treeReader, "Muon_eta");
  ROOT::Experimental::TTreeReaderValueFast<float> Muon_phi(treeReader, "Muon_phi");
  ROOT::Experimental::TTreeReaderValueFast<float> Muon_mass(treeReader, "Muon_mass");
  ROOT::Experimental::TTreeReaderValueFast<uint> nJet(treeReader, "nJet");
  ROOT::Experimental::TTreeReaderValueFast<float> Jet_pt(treeReader, "Jet_pt");
  ROOT::Experimental::TTreeReaderValueFast<float> Jet_eta(treeReader, "Jet_eta");
  ROOT::Experimental::TTreeReaderValueFast<float> Jet_phi(treeReader, "Jet_phi");
  ROOT::Experimental::TTreeReaderValueFast<float> Jet_mass(treeReader, "Jet_mass");
  treeReader.SetEntry(0);

  std::cout << "--------------------------------\n";

  auto t2(std::chrono::steady_clock::now());
  long long eventsProcessed(0);
  for (auto readerIdx : treeReader) {
    if ((maxEvents >= 0) and (maxEvents < eventsProcessed)) {
      break;
    }
    ++eventsProcessed;

    auto const nMuons(*nMuon);
    auto const* muon_pt(Muon_pt.Get());
    auto const* muon_eta(Muon_eta.Get());
    auto const* muon_phi(Muon_phi.Get());
    auto const* muon_mass(Muon_mass.Get());

    for (size_t muonIdx = 0; muonIdx < nMuons; ++muonIdx) {
      assert(muon_pt[muonIdx] > -100.);
      assert(muon_eta[muonIdx] > -100.);
      assert(muon_phi[muonIdx] > -100.);
      assert(muon_mass[muonIdx] > -100.);
      //    std::cout << muonIdx << " " << muon_pt[muonIdx] << std::endl;
    }

    auto const nJets(*nJet);
    auto const* jet_pt(Jet_pt.Get());
    auto const* jet_eta(Jet_eta.Get());
    auto const* jet_phi(Jet_phi.Get());
    auto const* jet_mass(Jet_mass.Get());

    for (size_t jetIdx = 0; jetIdx < nJets; ++jetIdx) {
      assert(jet_pt[jetIdx] > -100.);
      assert(jet_eta[jetIdx] > -100.);
      assert(jet_phi[jetIdx] > -100.);
      assert(jet_mass[jetIdx] > -100.);
      //    std::cout << jetIdx << " " << jet_pt[jetIdx] << std::endl;
    }
  }

  std::cout << "--------------------------------\n";

  auto t3(std::chrono::steady_clock::now());
  std::chrono::duration<double> time_diff1(t2 - t1);
  std::chrono::duration<double> time_diff2(t3 - t2);
  std::chrono::duration<double> time_diff3(t3 - t1);

  std::cout << "Time - Setup and Remote Data Access = " << time_diff1.count() << "s\n";
  std::cout << "Time - Analysis of " << eventsProcessed << " Events = " << time_diff2.count() << "s\n";
  std::cout << "Time - Total = " << time_diff3.count() << "s\n";

  std::cout << "--------------------------------\n";

  return 0;
}
