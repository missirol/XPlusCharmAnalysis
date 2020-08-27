#include <XPlusCharmAnalysis/TestAnalysis/interface/AnalysisDriverTest01.h>
#include <XPlusCharmAnalysis/Core/interface/Utils.h>
#include <cmath>

AnalysisDriverTest01::AnalysisDriverTest01(const std::string& tfile,
                                           const std::string& ttree,
                                           const std::string& outputFilePath,
                                           const std::string& outputFileMode)
    : AnalysisDriverTest01(outputFilePath, outputFileMode) {
  setInputTTree(tfile, ttree);
}

AnalysisDriverTest01::AnalysisDriverTest01(const std::string& outputFilePath, const std::string& outputFileMode)
    : AnalysisDriverBase(outputFilePath, outputFileMode) {}

// pre-event-loop initialization
//   - actions prior to event loop, e.g.
//     creation of output histograms/trees,
//     configuration of global parameters
void AnalysisDriverTest01::init() {
  muonPt_min_ = 20.;
  pt_cut_ = 26.;
  eta_cut_ = 2.4;
/* 
  // create vectors for histogram bins
  std::vector<float> Jet_mass_binEdges;
  for(int i=0; i<101; ++i){
     Jet_mass_binEdges.push_back((float)i);
  }
*/
  std::vector<float> muon_muon_mass_binEdges;
  for(int j=0; j<111; ++j){
     muon_muon_mass_binEdges.push_back((float)j);
  }

  // histogram: events counter
  addTH1D("eventsProcessed", {0, 1});
  //addTH1D("Jet_mass", Jet_mass_binEdges);
  //std::cout << "number of bins in Jet mass histogram: " << H1("Jet_mass")->GetSize() << std::endl;
  //
  // histograms: muons and electrons
  const unsigned num_histos = 6;
  std::string lept_histo_list[num_histos] = { "Muon_Muon_mass", "Muon_Muon_mass_iso", "Muon_Muon_mass_not_iso", "Electron_Electron_mass", "Electron_Electron_mass_iso", "Electron_Electron_mass_not_iso" };
  for(size_t histo = 0 ; histo < num_histos; ++histo) {
    addTH1D(lept_histo_list[histo], muon_muon_mass_binEdges);
    //H1(lept_histo_list[histo])->SetTitle(lept_histo_list[histo]);
    //H1(lept_histo_list[histo])->SetTitle("Mass of two leptons of opposite charge (" + lept_histo_list[histo] + ")");
    H1(lept_histo_list[histo])->GetXaxis()->SetTitle("Mass /(GeV/c^2)");
    H1(lept_histo_list[histo])->GetYaxis()->SetTitle("Entries");
    H1(lept_histo_list[histo])->SetMarkerStyle(7);
  }
}

// event analysis: function executed inside the event loop
void AnalysisDriverTest01::analyze() {
  std::ostringstream oss;
  //oss << "starting event loop" << std::endl;
  H1("eventsProcessed")->Fill(0.5, 1.);

  std::cout << oss.str();

  // printMuons("Muon", muonPt_min_);
  // printMuons("Electron", muonPt_min_);
  // jet_mass("Jet");
  di_lepton_mass("Muon", pt_cut_, eta_cut_);
  di_lepton_mass("Electron", pt_cut_, eta_cut_);
}

void AnalysisDriverTest01::printMuons(const std::string& collectionName, const float minPt) {
  auto const nMuon(*value_ptr<uint>("n" + collectionName, true));
  auto const* Muon_pt(array_ptr<float>(collectionName + "_pt", true));
  auto const* Muon_eta(array_ptr<float>(collectionName + "_eta", true));
  auto const* Muon_phi(array_ptr<float>(collectionName + "_phi", true));
  auto const* Muon_mass(array_ptr<float>(collectionName + "_mass", true));

  auto const run(*value_ptr<uint>("run", true));
  auto const luminosityBlock(*value_ptr<uint>("luminosityBlock", true));
  auto const event(*value_ptr<unsigned long long>("event", true));

  std::ostringstream oss;
  oss << "----- Run:LuminosityBlock:Event = " << run << ":" << luminosityBlock << ":" << event << std::endl;
  for (size_t muonIdx = 0; muonIdx < nMuon; ++muonIdx) {
    if (Muon_pt->At(muonIdx) > muonPt_min_) {
      oss << "Muon #" << muonIdx << ": pt=" << Muon_pt->At(muonIdx) << ", eta=" << Muon_eta->At(muonIdx)
          << ", phi=" << Muon_phi->At(muonIdx) << ", mass=" << Muon_mass->At(muonIdx) << std::endl;
    }
  }
  oss << "------------------------------------------------" << std::endl;
  std::cout << oss.str();
}


void AnalysisDriverTest01::jet_mass(const std::string& collectionName) {
  std::ostringstream oss;
  // plot Jet mass distribution
  auto const nJet(*value_ptr<uint>("n" + collectionName, true));
  auto const* Jet_mass(array_ptr<float>(collectionName + "_mass", true)); 
  // oss << "nJet: " << nJet << std::endl;
  for (size_t JetIdx = 0; JetIdx < nJet; ++JetIdx) {
    // oss << "Fill Jet_mass with " << Jet_mass->At(JetIdx) << std::endl;
    H1("Jet_mass")->Fill(Jet_mass->At(JetIdx));    
  }
  // oss << "number of bins in Jet mass Histo: " << H1("Jet_mass")->GetSize() << std::endl;
  std::cout << oss.str();
}



void AnalysisDriverTest01::di_lepton_mass(const std::string& collectionName, const float pt_cut, const float eta_cut) {
  std::ostringstream oss;
  // # plot mass distribution of two muons
  // ## requirements muon1:
  //    * pt > pt_cut and eta < eta_cut
  // ## requirements muon2:
  //    * muon2 is not muon1
  //    * muon2 charge must be opposite to muon1 charge
  //    * pt > pt_cut and eta < eta_cut
  // ## calc the invatiant mass of these leptons
  // ## fill the histogram with this mass
  // ## add isolation criteria to both leptons
  //oss << "loading branches" << std::endl;
  auto const di_nLept(*value_ptr<uint>("n" + collectionName, true));
  if(di_nLept > 1) { // skip if there are not at least two muons in this event
    //oss << "number leptons in event > 1" << std::endl;
    auto const* di_Lept_pt(array_ptr<float>(collectionName + "_pt", true));
    auto const* di_Lept_eta(array_ptr<float>(collectionName + "_eta", true));
    auto const* di_Lept_phi(array_ptr<float>(collectionName + "_phi", true));
    auto const* di_Lept_charge(array_ptr<int>(collectionName + "_charge", true));
    std::string dRxX; 
    if(collectionName == "Muon") {
      dRxX = "4"; // use dR=0.4
    } else {
      dRxX = "3"; // use dR=0.3
    }
    auto const* di_Lept_pfRelIso(array_ptr<float>(collectionName + "_pfRelIso0" + dRxX + "_all", true)); // WARNING: dR is variable
    for (size_t lept1_Idx = 0; lept1_Idx < di_nLept; ++lept1_Idx) {
      for (size_t lept2_Idx = lept1_Idx + 1; lept2_Idx < di_nLept; ++lept2_Idx) { // prevent double counting
        bool pt_cut_lept1 = abs(di_Lept_pt->At(lept1_Idx)) > pt_cut;
        bool pt_cut_lept2 = abs(di_Lept_pt->At(lept2_Idx)) > pt_cut;
        bool eta_cut_lept1 = abs(di_Lept_eta->At(lept1_Idx)) < eta_cut;
        bool eta_cut_lept2 = abs(di_Lept_eta->At(lept2_Idx)) < eta_cut;
        bool opposite_charge = di_Lept_charge->At(lept1_Idx) * di_Lept_charge->At(lept2_Idx) < 0;
        bool isolation_lept1 = abs(di_Lept_pfRelIso->At(lept1_Idx)) < (abs(di_Lept_pt->At(lept1_Idx)))*0.25;
        bool isolation_lept2 = abs(di_Lept_pfRelIso->At(lept2_Idx)) < (abs(di_Lept_pt->At(lept2_Idx)))*0.25;
        if(pt_cut_lept1 && eta_cut_lept1 && pt_cut_lept2 && eta_cut_lept2 && opposite_charge) {
          float invariant_mass_squared = 2 * di_Lept_pt->At(lept1_Idx) * di_Lept_pt->At(lept2_Idx) * (cosh(di_Lept_eta->At(lept1_Idx) - di_Lept_eta->At(lept2_Idx)) - cos(di_Lept_phi->At(lept1_Idx) - di_Lept_phi->At(lept2_Idx)));
          H1(collectionName + "_" + collectionName + "_mass")->Fill(sqrt(invariant_mass_squared)); // requires a histogram with this name beeing added
          oss << "\033[32m" << "found " + collectionName + " " + collectionName + " event with mass: " << sqrt(invariant_mass_squared) << "\033[0m" << std::endl;
          if(isolation_lept1 && isolation_lept2) { // isolation check for both muons
            H1(collectionName + "_" + collectionName + "_mass_iso")->Fill(sqrt(invariant_mass_squared));
          } else {
            H1(collectionName + "_" + collectionName + "_mass_not_iso")->Fill(sqrt(invariant_mass_squared));
          }
        }
      }
    }
  }
  //oss << "number leptons in event < 1" << std::endl;
  std::cout << oss.str(); 
}
