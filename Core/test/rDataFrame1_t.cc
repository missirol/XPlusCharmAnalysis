#include <iostream>
#include <chrono>
#include <string>

#include <ROOT/RDataFrame.hxx>

int main(int argc, char** argv) {
  if (argc == 2) {
    std::string const str(argv[1]);
    if ((str == "-h") or (str == "--help")) {
      std::cout << "rDataFrame1_t";
      std::cout << " [maxEvents=10]";
      std::cout << " [inputFilePath=root://cms-xrd-global.cern.ch//store/data/Run2016D/SingleMuon/NANOAOD/"
                   "Nano1June2019-v1/40000/09A9474C-D502-7446-940B-129D9F56B01B.root]";
      std::cout << std::endl;
      return 0;
    }
  }

  auto t1(std::chrono::steady_clock::now());

//  long long const maxEvents(argc > 1 ? std::stoll(argv[1]) : 10);
//  std::string const inputFilePath(argc > 2 ? std::string(argv[2])
//                                           : "root://cms-xrd-global.cern.ch//store/data/Run2016D/SingleMuon/NANOAOD/"
//                                             "Nano1June2019-v1/40000/09A9474C-D502-7446-940B-129D9F56B01B.root");
//
//  auto* inputFile = TFile::Open(inputFilePath.c_str());
//  if ((not inputFile) || inputFile->IsZombie()) {
//    std::cout << "[exitcode = 1] -- input file could not be opened (null address, or IsZombie)" << std::endl;
//    return 1;
//  }
//
//  TTreeReader treeReader("Events", inputFile);
//  TTreeReaderValue<uint> nMuon(treeReader, "nMuon");
//  TTreeReaderArray<float> Muon_pt(treeReader, "Muon_pt");
//  TTreeReaderArray<float> Muon_eta(treeReader, "Muon_eta");
//  TTreeReaderArray<float> Muon_phi(treeReader, "Muon_phi");
//  TTreeReaderArray<float> Muon_mass(treeReader, "Muon_mass");
//  TTreeReaderValue<uint> nJet(treeReader, "nJet");
//  TTreeReaderArray<float> Jet_pt(treeReader, "Jet_pt");
//  TTreeReaderArray<float> Jet_eta(treeReader, "Jet_eta");
//  TTreeReaderArray<float> Jet_phi(treeReader, "Jet_phi");
//  TTreeReaderArray<float> Jet_mass(treeReader, "Jet_mass");

  ROOT::EnableImplicitMT(4);

  std::string filename = "/pnfs/psi.ch/cms/trivcat/store/user/missiroli_m/test2/phys/xpluscharm/prod/220130/output_HPlusCharmGENVal_4FS_MuRFScaleDynX0p50_PSScaleDynX0p50_HToGG_M125_TuneCP5_13TeV_amcatnloFXFX_pythia8/job_0001/NANOGEN.root";

  ROOT::RDataFrame d("Events", filename);
  auto h1 = d.Filter("nGenJet >= 0").Histo1D("nGenJet");
  auto h2 = d.Histo1D("GenJet_pt");
//  h1->Draw();       // event loop is run once here
//  h2->Draw("SAME"); // no need to run the event loop again

  TFile outf("tmpout.root", "recreate");
  outf.cd();
  h1->Write();
  h2->Write();
  outf.Close();

  std::cout << "--------------------------------\n";

  auto t2(std::chrono::steady_clock::now());
  long long eventsProcessed(0);
//  while (treeReader.Next()) {
//    if ((maxEvents >= 0) and (maxEvents < eventsProcessed)) {
//      break;
//    }
//    ++eventsProcessed;
//
//    auto const nMuons(*nMuon);
//
//    for (size_t muonIdx = 0; muonIdx < nMuons; ++muonIdx) {
//      assert(Muon_pt.At(muonIdx) > -100.);
//      assert(Muon_eta.At(muonIdx) > -100.);
//      assert(Muon_phi.At(muonIdx) > -100.);
//      assert(Muon_mass.At(muonIdx) > -100.);
//    }
//
//    auto const nJets(*nJet);
//
//    for (size_t jetIdx = 0; jetIdx < nJets; ++jetIdx) {
//      assert(Jet_pt.At(jetIdx) > -100.);
//      assert(Jet_eta.At(jetIdx) > -100.);
//      assert(Jet_phi.At(jetIdx) > -100.);
//      assert(Jet_mass.At(jetIdx) > -100.);
//    }
//  }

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
