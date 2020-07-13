#include <iostream>
#include <chrono>
#include <memory>
#include <string>

#include <TFile.h>
#include <TTreeReader.h>
#include <TTreeReaderArray.h>

int main(int argc, char** argv) {
  if (argc == 2) {
    std::string const str(argv[1]);
    if ((str == "-h") or (str == "--help")) {
      std::cout << "treeReader2_t";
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

  TTreeReader treeReader("Events", inputFile);

  std::map<std::string, std::unique_ptr<ROOT::Internal::TTreeReaderValueBase>> mapTRV;
  mapTRV.insert(std::make_pair("nMuon", std::make_unique<TTreeReaderValue<uint>>(treeReader, "nMuon")));
  mapTRV.insert(std::make_pair("nJet", std::make_unique<TTreeReaderValue<uint>>(treeReader, "nJet")));

  std::map<std::string, std::unique_ptr<ROOT::Internal::TTreeReaderArrayBase>> mapTRA;
  mapTRA.insert(std::make_pair("Muon_pt", std::make_unique<TTreeReaderArray<float>>(treeReader, "Muon_pt")));
  mapTRA.insert(std::make_pair("Muon_eta", std::make_unique<TTreeReaderArray<float>>(treeReader, "Muon_eta")));
  mapTRA.insert(std::make_pair("Muon_phi", std::make_unique<TTreeReaderArray<float>>(treeReader, "Muon_phi")));
  mapTRA.insert(std::make_pair("Muon_mass", std::make_unique<TTreeReaderArray<float>>(treeReader, "Muon_mass")));
  mapTRA.insert(std::make_pair("Jet_pt", std::make_unique<TTreeReaderArray<float>>(treeReader, "Jet_pt")));
  mapTRA.insert(std::make_pair("Jet_eta", std::make_unique<TTreeReaderArray<float>>(treeReader, "Jet_eta")));
  mapTRA.insert(std::make_pair("Jet_phi", std::make_unique<TTreeReaderArray<float>>(treeReader, "Jet_phi")));
  mapTRA.insert(std::make_pair("Jet_mass", std::make_unique<TTreeReaderArray<float>>(treeReader, "Jet_mass")));

  std::cout << "--------------------------------\n";

  auto t2(std::chrono::steady_clock::now());
  long long eventsProcessed(0);
  while (treeReader.Next()) {
    if ((maxEvents >= 0) and (maxEvents < eventsProcessed)) {
      break;
    }
    ++eventsProcessed;

    auto* const nMuon_p = dynamic_cast<TTreeReaderValue<uint>*>(mapTRV.at("nMuon").get());
    auto* const Muon_pt = dynamic_cast<TTreeReaderArray<float>*>(mapTRA.at("Muon_pt").get());
    auto* const Muon_eta = dynamic_cast<TTreeReaderArray<float>*>(mapTRA.at("Muon_eta").get());
    auto* const Muon_phi = dynamic_cast<TTreeReaderArray<float>*>(mapTRA.at("Muon_phi").get());
    auto* const Muon_mass = dynamic_cast<TTreeReaderArray<float>*>(mapTRA.at("Muon_mass").get());

    if (not(nMuon_p and Muon_pt and Muon_eta and Muon_phi and Muon_mass)) {
      throw;
    }

    uint const nMuons(*(nMuon_p->Get()));

    for (size_t muonIdx = 0; muonIdx < nMuons; ++muonIdx) {
      assert(Muon_pt->At(muonIdx) > -100.);
      assert(Muon_eta->At(muonIdx) > -100.);
      assert(Muon_phi->At(muonIdx) > -100.);
      assert(Muon_mass->At(muonIdx) > -100.);
      //    std::cout << muonIdx << " " << Muon_pt->At(muonIdx) << std::endl;
    }

    auto* const nJet_p = dynamic_cast<TTreeReaderValue<uint>*>(mapTRV.at("nJet").get());
    auto* const Jet_pt = dynamic_cast<TTreeReaderArray<float>*>(mapTRA.at("Jet_pt").get());
    auto* const Jet_eta = dynamic_cast<TTreeReaderArray<float>*>(mapTRA.at("Jet_eta").get());
    auto* const Jet_phi = dynamic_cast<TTreeReaderArray<float>*>(mapTRA.at("Jet_phi").get());
    auto* const Jet_mass = dynamic_cast<TTreeReaderArray<float>*>(mapTRA.at("Jet_mass").get());

    if (not(nJet_p and Jet_pt and Jet_eta and Jet_phi and Jet_mass)) {
      throw;
    }

    uint const nJets(*(nJet_p->Get()));

    for (size_t jetIdx = 0; jetIdx < nJets; ++jetIdx) {
      assert(Jet_pt->At(jetIdx) > -100.);
      assert(Jet_eta->At(jetIdx) > -100.);
      assert(Jet_phi->At(jetIdx) > -100.);
      assert(Jet_mass->At(jetIdx) > -100.);
      //    std::cout << jetIdx << " " << Jet_pt->At(jetIdx) << std::endl;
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
