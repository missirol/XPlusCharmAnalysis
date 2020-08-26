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
  pt_cut_ = 20.;
  eta_cut_ = 2.4;
 
  // create vectors for histogram bins
  std::vector<float> Jet_mass_binEdges;
  for(int i=0; i<101; ++i){
     Jet_mass_binEdges.push_back((float)i);
  }

  std::vector<float> muon_muon_mass_binEdges;
  for(int j=0; j<101; ++j){
     muon_muon_mass_binEdges.push_back((float)j);
  }

  // histogram: events counter
  addTH1D("eventsProcessed", {0, 1});
  //addTH1D("Jet_mass", Jet_mass_binEdges);
  //std::cout << "number of bins in Jet mass histogram: " << H1("Jet_mass")->GetSize() << std::endl;

  std::cout << "add muon histogram" << std::endl;
  addTH1D("muon_muon_mass", muon_muon_mass_binEdges);
  std::cout << "\033[32m" << "number of entries in muon muon mass historgram: " << H1("muon_muon_mass")->GetEntries() << "\033[0m" << std::endl;
  std::cout << "added muon histogram" << std::endl;
  H1("muon_muon_mass")->SetTitle("Mass of two muons of opposite charge");
  H1("muon_muon_mass")->GetXaxis()->SetTitle("Mass /(GeV/c^2)");
  H1("muon_muon_mass")->GetYaxis()->SetTitle("Entries");
  H1("muon_muon_mass")->SetMarkerStyle(7);
  
  std::cout << "add muon histogram with isolation requirement" << std::endl;
  addTH1D("muon_muon_mass_iso", muon_muon_mass_binEdges);
  std::cout << "\033[32m" << "number of entries in muon muon mass with iso historgram: " << H1("muon_muon_mass_iso")->GetEntries() << "\033[0m" << std::endl;
  std::cout << "added muon histogram" << std::endl;
  H1("muon_muon_mass")->SetTitle("Mass of two isolated muons of opposite charge");
  H1("muon_muon_mass")->GetXaxis()->SetTitle("Mass /(GeV/c^2)");
  H1("muon_muon_mass")->GetYaxis()->SetTitle("Entries");
  H1("muon_muon_mass")->SetMarkerStyle(7);

  std::cout << "add muon histogram with isolation requirement" << std::endl;
  addTH1D("muon_muon_mass_not_iso", muon_muon_mass_binEdges);
  std::cout << "\033[32m" << "number of entries in muon muon mass with not iso historgram: " << H1("muon_muon_mass_not_iso")->GetEntries() << "\033[0m" << std::endl;
  std::cout << "added muon histogram" << std::endl;
  H1("muon_muon_mass")->SetTitle("Mass of two muons of opposite charge, at least one muon is not isolated");
  H1("muon_muon_mass")->GetXaxis()->SetTitle("Mass /(GeV/c^2)");
  H1("muon_muon_mass")->GetYaxis()->SetTitle("Entries");
  H1("muon_muon_mass")->SetMarkerStyle(7);
}

// event analysis: function executed inside the event loop
void AnalysisDriverTest01::analyze() {
  std::ostringstream oss;
  oss << "starting event loop" << std::endl;
  H1("eventsProcessed")->Fill(0.5, 1.);

  std::cout << oss.str();

  // printMuons("Muon", muonPt_min_);
  // jet_mass("Jet");
  di_muon_mass("Muon", pt_cut_, eta_cut_);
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



void AnalysisDriverTest01::di_muon_mass(const std::string& collectionName, const float pt_cut, const float eta_cut) {
  std::ostringstream oss;
  // # plot mass distribution of two muons
  // ## requirements muon1:
  //    * pt > 20 and eta < 2.1
  // ## requirements muon2:
  //    * muon2 is not muon1
  //    * muon2 charge must be opposite to muon1 charge
  //    * pt > 20 and eta < 2.1
  // ## get four-momenta of both muon
  // ## sum these four-momenta
  // ## get the mass of this sum
  // ## fill the histogram with this mass
  //oss << "loading branches" << std::endl;
  auto const di_nMuon(*value_ptr<uint>("n" + collectionName, true));
  //oss << "loaded nMuon" << std::endl;
  if(di_nMuon > 1) { // skip if there are not at least two muons in this event
    auto const* di_Muon_pt(array_ptr<float>(collectionName + "_pt", true));
    //oss << "loaded Muon_pt array" << std::endl;
    auto const* di_Muon_eta(array_ptr<float>(collectionName + "_eta", true));
    //oss << "loaded Muon_eta array" << std::endl;
    auto const* di_Muon_phi(array_ptr<float>(collectionName + "_phi", true));
    //oss << "loaded Muon_phi array" << std::endl;
    auto const* di_Muon_charge(array_ptr<int>(collectionName + "_charge", true));
    //oss << "loaded Muon_charge array" << std::endl;
    auto const* di_Muon_pfRelIso04(array_ptr<float>(collectionName + "_pfRelIso04_all", true));
    //oss << "branches loaded" << std::endl;
    //oss << "start muon selection" << std::endl;
    for (size_t muon1_Idx = 0; muon1_Idx < di_nMuon; ++muon1_Idx) {
      if(di_Muon_pt->At(muon1_Idx) > pt_cut && di_Muon_eta->At(muon1_Idx) < eta_cut) { // pt and eta cut on muon1
        for (size_t muon2_Idx = muon1_Idx + 1; muon2_Idx < di_nMuon; ++muon2_Idx) { // prevent double counting
          if(di_Muon_charge->At(muon1_Idx) * di_Muon_charge->At(muon2_Idx) < 0) { // opposite charge
            if(di_Muon_pt->At(muon2_Idx) > pt_cut && di_Muon_eta->At(muon2_Idx) < eta_cut) { // pt and eta cut on muon2
              float invariant_mass_squared = 2 * di_Muon_pt->At(muon1_Idx) * di_Muon_pt->At(muon2_Idx) * (cosh(di_Muon_eta->At(muon1_Idx) - di_Muon_eta->At(muon2_Idx)) - cos(di_Muon_phi->At(muon1_Idx) - di_Muon_phi->At(muon2_Idx)));
              H1("muon_muon_mass")->Fill(sqrt(invariant_mass_squared));
              oss << "\033[32m" << "found muon muon event with mass: " << sqrt(invariant_mass_squared) << "\033[0m" << std::endl;
              if(di_Muon_pfRelIso04->At(muon1_Idx) < (di_Muon_pt->At(muon1_Idx))*0.25 && di_Muon_pfRelIso04->At(muon2_Idx) < (di_Muon_pt->At(muon2_Idx))*0.25) { // isolation check for both muons
              H1("muon_muon_mass_iso")->Fill(sqrt(invariant_mass_squared));
              } else {
              H1("muon_muon_mass_not_iso")->Fill(sqrt(invariant_mass_squared));
              }
            }
          }
        }
      }
    }
  } else {
    //oss << "not an event with at least two muons" << std::endl;
  }

  std::cout << oss.str();
}
