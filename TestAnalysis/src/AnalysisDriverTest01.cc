#include <XPlusCharmAnalysis/TestAnalysis/interface/AnalysisDriverTest01.h>
#include <XPlusCharmAnalysis/TestAnalysis/interface/Lepton_pair.h>
#include <XPlusCharmAnalysis/Core/interface/Utils.h>
#define _USE_MATH_DEFINES
#include <cmath>

#include <Math/Vector4Dfwd.h>
#include <Math/GenVector/LorentzVector.h>
#include <Math/GenVector/PtEtaPhiM4D.h>

AnalysisDriverTest01::AnalysisDriverTest01(const std::string& tfile,
                                           const std::string& ttree,
                                           const std::string& outputFilePath,
                                           const std::string& outputFileMode)
    : AnalysisDriverTest01(outputFilePath, outputFileMode) {
  setInputTTree(tfile, ttree);
}

AnalysisDriverTest01::AnalysisDriverTest01(const std::string& outputFilePath, 
                                           const std::string& outputFileMode)
    : AnalysisDriverBase(outputFilePath, outputFileMode) {}


// pre-event-loop initialization
//   - actions prior to event loop, e.g.
//     creation of output histograms/trees,
//     configuration of global parameters
void AnalysisDriverTest01::init() {
  std::ostringstream oss;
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
/*  const unsigned num_histos = 6;
  std::string lept_histo_list[num_histos] = { "Muon_Muon_mass", 
                                              "Muon_Muon_mass_iso", 
                                              "Muon_Muon_mass_not_iso", 
                                              "Electron_Electron_mass", 
                                              "Electron_Electron_mass_iso", 
                                              "Electron_Electron_mass_not_iso" };
  for(size_t histo = 0 ; histo < num_histos; ++histo) {
    addTH1D(lept_histo_list[histo], muon_muon_mass_binEdges);
    //H1(lept_histo_list[histo])->SetTitle(lept_histo_list[histo]);
    //H1(lept_histo_list[histo])->SetTitle("Mass of two leptons of opposite charge (" + lept_histo_list[histo] + ")");
    H1(lept_histo_list[histo])->GetXaxis()->SetTitle("Mass /(GeV/c^2)");
    H1(lept_histo_list[histo])->GetYaxis()->SetTitle("Entries");
    H1(lept_histo_list[histo])->SetMarkerStyle(7);
  }
*/
  // ----- paper requirements ----- //
  muon_iso_tightness_ = 0.15;
  muon_pt_leading_ = 26.;
  muon_pt_subleading_ = 10.;
  muon_eta_ = 2.4;
  muon_Z_margin_ = 20.;
  elec_iso_tightness_ = 0.15;
  elec_pt_leading_ = 28.;
  elec_pt_subleading_ = 10.;
  elec_eta_ = 2.4;
  elec_Z_margin_ = 20.;
  oss << "------ paper analysis requirements applied : ------" << std::endl;
  oss << "muon_iso_tightness_ = " << muon_iso_tightness_  << std::endl;
  oss << "muon_pt_leading_    = " << muon_pt_leading_     << std::endl;
  oss << "muon_pt_subleading_ = " << muon_pt_subleading_  << std::endl;
  oss << "muon_eta_           = " << muon_eta_            << std::endl;
  oss << "muon_Z_margin_      = " << muon_Z_margin_       << std::endl;
  oss << "elec_iso_tightness  = " << elec_iso_tightness_  << std::endl;
  oss << "elec_pt_leading_    = " << elec_pt_leading_     << std::endl;
  oss << "elec_pt_subleading_ = " << elec_pt_subleading_  << std::endl;
  oss << "elec_eta_           = " << elec_eta_            << std::endl;
  oss << "elec_Z_margin_      = " << elec_Z_margin_       << std::endl;
  oss << "---------------------------------------------------" << std::endl;
  // ----- muon cut flow histograms ----- //
  addTH1D("Amount_of_Muons_after_no_cut",                                       linspace(-1, 9, 11));
  addTH1D("Amount_of_Muons_after_HLT_cut",                                      linspace(-1, 9, 11));
  addTH1D("Amount_of_Muons_after_tightID_cut",                                  linspace(-1, 9, 11));
  addTH1D("Amount_of_Muons_after_Global_+_nStations_+_dxy_+_dz_+_nTracker_cut", linspace(-1, 9, 11));
  addTH1D("Amount_of_Muons_after_isolation_cut",                                linspace(-1, 9, 11));
  addTH1D("Amount_of_Muons_after_eta_cut",                                      linspace(-1, 9, 11));
  addTH1D("Amount_of_Muons_after_subleading_pt_cut",                            linspace(-1, 9, 11));
  addTH1D("Amount_of_Muons_after_leading_pt_cut",                               linspace(-1, 9, 11));
  addTH1D("Amount_of_Muons_after_charge_cut",                                   linspace(-1, 9, 11));
  // ----- electron cut flow histograms ----- //
  addTH1D("Amount_of_Electrons_after_no_cut",            linspace(0, 9, 10));
  addTH1D("Amount_of_Electrons_after_HLT_cut",           linspace(0, 9, 10));
  addTH1D("Amount_of_Electrons_after_medium_cutBased",   linspace(0, 9, 10));
  addTH1D("Amount_of_Electrons_after_eta_cut",           linspace(0, 9, 10));
  addTH1D("Amount_of_Electrons_after_subleading_pt_cut", linspace(0, 9, 10));
  addTH1D("Amount_of_Electrons_after_leading_pt_cut",    linspace(0, 9, 10));
  addTH1D("Amount_of_Electrons_after_charge_cut",        linspace(0, 9, 10));
  // ----- paper analysis histograms ----- //
  std::string channel = "Muon";
  for(int i = 0 ; i < 2; ++i) {
    addTH1D(channel + "_channel_lepton1_pt",       linspace(0, 100, 101));
    addTH1D(channel + "_channel_lepton1_eta",      linspace(-2.4, 2.4, 101));
    addTH1D(channel + "_channel_lepton1_phi",      linspace(-4, 4, 101));
    addTH1D(channel + "_channel_lepton2_pt",       linspace(0, 100, 101));
    addTH1D(channel + "_channel_lepton2_eta",      linspace(-2.4, 2.4, 101));
    addTH1D(channel + "_channel_lepton2_phi",      linspace(-4, 4, 101));
    addTH1D(channel + "_channel_lepton_plus_pt",   linspace(0, 100, 101));
    addTH1D(channel + "_channel_lepton_plus_eta",  linspace(-2.4, 2.4, 101));
    addTH1D(channel + "_channel_lepton_plus_phi",  linspace(-4, 4, 101));
    addTH1D(channel + "_channel_lepton_minus_pt",  linspace(0, 100, 101));
    addTH1D(channel + "_channel_lepton_minus_eta", linspace(-2.4, 2.4, 101));
    addTH1D(channel + "_channel_lepton_minus_phi", linspace(-4, 4, 101));
    addTH1D(channel + "_channel_Z_mass",           linspace(70, 110, 101));
    addTH1D(channel + "_channel_Z_pt",             linspace(0, 100, 101));
    addTH1D(channel + "_channel_Z_eta",            linspace(-6, 6, 101));
    addTH1D(channel + "_channel_Z_phi",            linspace(-4, 4, 101));
    channel = "Electron";
  }
  std::cout << oss.str();
}

// event analysis: function executed inside the event loop
void AnalysisDriverTest01::analyze() {
  std::ostringstream oss;
  //oss << "starting event loop" << std::endl;
  H1("eventsProcessed")->Fill(0.5, 1.);


  // printMuons("Muon", muonPt_min_);
  // printMuons("Electron", muonPt_min_);
  // jet_mass("Jet");
/*  di_lepton_mass("Muon", pt_cut_, eta_cut_);
  di_lepton_mass("Electron", pt_cut_, eta_cut_);
*/
  paper_analysis(muon_iso_tightness_,
                 muon_pt_leading_, 
                 muon_pt_subleading_,
                 muon_eta_,
                 muon_Z_margin_, 
                 elec_iso_tightness_,
                 elec_pt_leading_,
                 elec_pt_subleading_,
                 elec_eta_,
                 elec_Z_margin_);
  std::cout << oss.str();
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

std::vector<float> AnalysisDriverTest01::linspace(float start, float end, size_t num_steps) {
  float step_size = (end - start)/(num_steps - 1);
  std::vector<float> return_vec;
  for(size_t i = 0; i < num_steps; ++i) {
    return_vec.push_back(start + i*step_size);
  }
  return return_vec;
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

/*
float AnalysisDriverTest01::invariant_mass_squared( const float pt1, const float pt2, const float eta1, const float eta2, const float phi1 const float phi2) {
  return (2 * pt1 * pt2 * (cosh(eta1 - eta2) - cos(phi1 - phi2)));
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
        bool isolation_lept1 = abs(di_Lept_pfRelIso->At(lept1_Idx)) < 0.25;
        bool isolation_lept2 = abs(di_Lept_pfRelIso->At(lept2_Idx)) < 0.25;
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
*/
void AnalysisDriverTest01::paper_analysis(const float muon_iso_tightness, // 0.25 in the paper and 0.15 in the analysis notes
                                          const float muon_pt_leading, 
                                          const float muon_pt_subleading, 
                                          const float muon_eta_cut, // default 2.4
                                          const float muon_Z_margin, 
                                          const float elec_iso_tightness, // not described in paper
                                          const float elec_pt_leading, 
                                          const float elec_pt_subleading, 
                                          const float elec_eta_cut, // default 2.4
                                          const float elec_Z_margin) {
  std::ostringstream oss;
  auto const di_nMuon   (*value_ptr<uint>("nMuon",                 true));
  auto const di_nElec   (*value_ptr<uint>("nElectron",             true));
  auto const di_HLT_Muon(*value_ptr<bool>("HLT_IsoMu24",           true));
  auto const di_HLT_Elec(*value_ptr<bool>("HLT_Ele27_WPTight_Gsf", true));
  // auto const di_HLT_TkMuon(*value_ptr<uint>("HLT_IsoTkMu24", true)); // mentioned in paper but not in nanoAOD branches 

  auto const* muon_tightId       (array_ptr<bool>( "Muon_tightId",        true));
  auto const* muon_isGlobal      (array_ptr<bool>( "Muon_isGlobal",       true));
  auto const* muon_nStations     (array_ptr<int>(  "Muon_nStations",      true));
  auto const* muon_dxy           (array_ptr<float>("Muon_dxy",            true));
  auto const* muon_dz            (array_ptr<float>("Muon_dz",             true));
  auto const* muon_nTrackerLayers(array_ptr<int>(  "Muon_nTrackerLayers", true));
  auto const* muon_charge        (array_ptr<int>(  "Muon_charge",         true));
  auto const* muon_iso           (array_ptr<float>("Muon_pfRelIso04_all", true));
  auto const* muon_pt            (array_ptr<float>("Muon_pt",             true));
  auto const* muon_eta           (array_ptr<float>("Muon_eta",            true));
  auto const* muon_phi           (array_ptr<float>("Muon_phi",            true));
  auto const* muon_mass          (array_ptr<float>("Muon_mass",           true));

  auto const* elec_cutBased  (array_ptr<int>(  "Electron_cutBased", true));
  auto const* elec_pt        (array_ptr<float>("Electron_pt",       true));
  auto const* elec_eta       (array_ptr<float>("Electron_eta",      true));
  auto const* elec_phi       (array_ptr<float>("Electron_phi",      true));
  auto const* elec_charge    (array_ptr<int>(  "Electron_charge",   true));
  auto const* elec_mass      (array_ptr<float>("Electron_mass",     true));

  // ----- muon cut flow ----- //
  // level     | cut
  // ----------|-------------
  // 0         | none
  // 1         | nMuon>2 + HLT
  // 2         | tightID
  // 3         | Global + nStations + dxy + dz + nTracker
  // 4         | isolation
  // 5         | eta
  // 6         | sub leading pt
  // 7         | leading pt
  // 8         | charge
  //

  std::vector<size_t> vec_muon_level0;
  std::vector<size_t> vec_muon_level1;
  std::vector<size_t> vec_muon_level2;
  std::vector<size_t> vec_muon_level3;
  std::vector<size_t> vec_muon_level4;
  std::vector<size_t> vec_muon_level5;
  std::vector<size_t> vec_muon_level6;
  std::vector<size_t> vec_muon_level7;
  std::vector<size_t> vec_muon_level8;
  

  for (size_t muonIdx = 0; muonIdx < di_nMuon; ++muonIdx) {
    vec_muon_level0.push_back(muonIdx);

    if( di_HLT_Muon == false) continue;
    vec_muon_level1.push_back(muonIdx);

    bool const MuontightId = (muon_tightId->At(muonIdx));
    if(!MuontightId) continue;
    vec_muon_level2.push_back(muonIdx);

    bool  const MuonisGlobal       = (muon_isGlobal      ->At(muonIdx));
    int   const MuonnStations      = (muon_nStations     ->At(muonIdx));
    float const Muondxy            = (muon_dxy           ->At(muonIdx));
    float const Muondz             = (muon_dz            ->At(muonIdx));
    int   const MuonnTrackerLayers = (muon_nTrackerLayers->At(muonIdx));

    bool has_nStations = (MuonnStations > 1);
    bool has_impact_param = (Muondxy < 0.2) && (Muondz < 0.5);
    bool has_nTrackerLayers = (MuonnTrackerLayers >= 6);
    if(!MuonisGlobal || !has_nStations || !has_impact_param || !has_nTrackerLayers) continue;
    vec_muon_level3.push_back(muonIdx);

    double const Muoniso = (muon_iso->At(muonIdx));
    bool has_iso_muon = abs(Muoniso) < muon_iso_tightness;
    if(!has_iso_muon) continue;
    vec_muon_level4.push_back(muonIdx);

    double const Muoneta = (muon_eta->At(muonIdx));
    bool has_eta_cut_muon = (abs(Muoneta) < muon_eta_cut);
    if(!has_eta_cut_muon) continue;
    vec_muon_level5.push_back(muonIdx);

    double const Muonpt = (muon_pt->At(muonIdx));
    bool has_pt_subleading_muon = (abs(Muonpt) > muon_pt_subleading);
    if(!has_pt_subleading_muon) continue;
    vec_muon_level6.push_back(muonIdx);
  }


  for(size_t muonIdx = 0; muonIdx < vec_muon_level6.size(); ++muonIdx) {
    double const Muonpt = (muon_pt->At(muonIdx));
    if(abs(Muonpt) > muon_pt_leading) {
      vec_muon_level7 = vec_muon_level6;
      break;
    }
  }

  if(vec_muon_level7.size() > 1) {
    std::vector<std::vector<double>> tmp_vec_muon_level7;
    for(size_t i = 0; i < vec_muon_level7.size(); ++i) {
      double tmp_muon_Idx = vec_muon_level7.at(i);
      double tmp_muon_pt = muon_pt->At(vec_muon_level7.at(i));
      std::vector tmp_vec {tmp_muon_Idx, tmp_muon_pt};
      tmp_vec_muon_level7.push_back(tmp_vec);
    }
    std::sort(tmp_vec_muon_level7.begin(), 
              tmp_vec_muon_level7.end(), 
              [](std::vector<double> a, std::vector<double> b) {return (a[1] > b[1]);});
    int largest_pt_Idx = tmp_vec_muon_level7[0][0];
    int second_largest_pt_Idx = -1;
    for(size_t muon2 = 1; muon2 < vec_muon_level7.size(); ++muon2) {
      size_t Muon2Idx = tmp_vec_muon_level7[muon2][0];
      double const Muon2charge =       (muon_charge->At(Muon2Idx));
      double const largest_pt_charge = (muon_charge->At(largest_pt_Idx));
      if(largest_pt_charge == Muon2charge) continue;
      second_largest_pt_Idx = tmp_vec_muon_level7[muon2][0];
      break;
    }
    if(second_largest_pt_Idx != -1) {
      vec_muon_level8.push_back(largest_pt_Idx);
      vec_muon_level8.push_back(second_largest_pt_Idx);
    }
  }
/*
  for(size_t muon1 = 0; muon1 < vec_muon_level6.size(); ++muon1) {
    for(size_t muon2 = muon1 + 1; muon2 < vec_muon_level6.size(); ++muon2) {
      double const Muon1pt     = (muon_pt     ->At(muon1));
      int    const Muon1charge = (muon_charge ->At(vec_muon_level6.at(muon1)));
      double const Muon2pt     = (muon_pt     ->At(muon2));
      int    const Muon2charge = (muon_charge ->At(vec_muon_level6.at(muon2)));

      bool has_pt_leading_muon = (abs(Muon1pt) > muon_pt_leading) || (abs(Muon2pt) > muon_pt_leading); // only one needs to meet this requirement
      bool has_opposite_charge = (Muon1charge + Muon2charge == 0);
      
      if(!has_pt_leading_muon) continue;
      std::vector<size_t> vec_pair;
      vec_pair = {vec_muon_level6.at(muon1), vec_muon_level6.at(muon2)};
      vec_muon_level7.push_back(vec_pair);
      if(!has_opposite_charge) continue;
      vec_pair = {vec_muon_level6.at(muon1), vec_muon_level6.at(muon2)};
      vec_muon_level8.push_back(vec_pair);
    }
  }
  */

  if(di_nMuon == 0) {
    H1("Amount_of_Muons_after_no_cut")                                      ->Fill(0);
    H1("Amount_of_Muons_after_HLT_cut")                                     ->Fill(0);
    H1("Amount_of_Muons_after_tightID_cut")                                 ->Fill(0);
    H1("Amount_of_Muons_after_Global_+_nStations_+_dxy_+_dz_+_nTracker_cut")->Fill(0);
    H1("Amount_of_Muons_after_isolation_cut")                               ->Fill(0);
    H1("Amount_of_Muons_after_eta_cut")                                     ->Fill(0);
    H1("Amount_of_Muons_after_subleading_pt_cut")                           ->Fill(0);
    H1("Amount_of_Muons_after_leading_pt_cut")                              ->Fill(0);
    H1("Amount_of_Muons_after_charge_cut")                                  ->Fill(0);
  } else {
    if(vec_muon_level0.size() == 0) H1("Amount_of_Muons_after_no_cut")                                      ->Fill(-1., 1.);
    if(vec_muon_level0.size() != 0) H1("Amount_of_Muons_after_no_cut")                                     ->Fill(vec_muon_level0.size());
    if(vec_muon_level1.size() == 0) H1("Amount_of_Muons_after_HLT_cut")                                     ->Fill(-1., 1.);
    if(vec_muon_level1.size() != 0) H1("Amount_of_Muons_after_HLT_cut")                                     ->Fill(vec_muon_level1.size());
    if(vec_muon_level2.size() == 0) H1("Amount_of_Muons_after_tightID_cut")                                 ->Fill(-1., 1.);
    if(vec_muon_level2.size() != 0) H1("Amount_of_Muons_after_tightID_cut")                                 ->Fill(vec_muon_level2.size());
    if(vec_muon_level3.size() == 0) H1("Amount_of_Muons_after_Global_+_nStations_+_dxy_+_dz_+_nTracker_cut")->Fill(-1., 1.);
    if(vec_muon_level3.size() != 0) H1("Amount_of_Muons_after_Global_+_nStations_+_dxy_+_dz_+_nTracker_cut")->Fill(vec_muon_level3.size());
    if(vec_muon_level4.size() == 0) H1("Amount_of_Muons_after_isolation_cut")                               ->Fill(-1., 1.);
    if(vec_muon_level4.size() != 0) H1("Amount_of_Muons_after_isolation_cut")                               ->Fill(vec_muon_level4.size());
    if(vec_muon_level5.size() == 0) H1("Amount_of_Muons_after_eta_cut")                                     ->Fill(-1., 1.);
    if(vec_muon_level5.size() != 0) H1("Amount_of_Muons_after_eta_cut")                                     ->Fill(vec_muon_level5.size());
    if(vec_muon_level6.size() == 0) H1("Amount_of_Muons_after_subleading_pt_cut")                           ->Fill(-1., 1.);
    if(vec_muon_level6.size() != 0) H1("Amount_of_Muons_after_subleading_pt_cut")                           ->Fill(vec_muon_level6.size());
    if(vec_muon_level7.size() == 0) H1("Amount_of_Muons_after_leading_pt_cut")                              ->Fill(-1., 1.);
    if(vec_muon_level7.size() != 0) H1("Amount_of_Muons_after_leading_pt_cut")                              ->Fill(vec_muon_level7.size());
    if(vec_muon_level8.size() == 0) H1("Amount_of_Muons_after_charge_cut")                                  ->Fill(-1., 1.);
    if(vec_muon_level8.size() != 0) H1("Amount_of_Muons_after_charge_cut")                                  ->Fill(vec_muon_level8.size());
  }

  // ----- electron cut flow ----- //
  // level     | cut
  // ----------|-------------
  // 0         | no cuts
  // 1         | nElec>2 + HLT
  // 2         | medium_cutBased 
  // 3         | eta_cut_elec
  // 4         | pt_subleading_elec
  // 5         | pt_leading_elec
  // 6         | opposite_charge

  std::vector<size_t> vec_elec_level0;
  std::vector<size_t> vec_elec_level1;
  std::vector<size_t> vec_elec_level2;
  std::vector<size_t> vec_elec_level3;
  std::vector<size_t> vec_elec_level4;
  std::vector<std::vector<size_t>> vec_elec_level5;
  std::vector<std::vector<size_t>> vec_elec_level6;

  for (size_t elecIdx = 0; elecIdx < di_nElec; ++elecIdx) {
    vec_elec_level0.push_back(elecIdx);

    if( di_HLT_Elec == false) continue;
    vec_elec_level1.push_back(elecIdx);

    int const EleccutBased = (elec_cutBased->At(elecIdx));
    bool has_medium_cutBased = (EleccutBased == 3);
    if(!has_medium_cutBased) continue;
    vec_elec_level2.push_back(elecIdx);

    double const Eleceta = (elec_eta->At(elecIdx));
    bool has_eta_cut_elec = (abs(Eleceta) < elec_eta_cut);
    if(!has_eta_cut_elec) continue;
    vec_elec_level3.push_back(elecIdx);

    double const Elecpt = (elec_pt->At(elecIdx));
    bool has_pt_subleading_elec = (abs(Elecpt) > elec_pt_subleading);
    if(!has_pt_subleading_elec) continue;
    vec_elec_level4.push_back(elecIdx);
  }

  for(size_t elec1 = 0; elec1 < vec_elec_level6.size(); ++elec1) {
    for(size_t elec2 = elec1 + 1; elec2 < vec_elec_level6.size(); ++elec2) {
      double const Elec1pt     = (elec_pt     ->At(elec1));
      int    const Elec1charge = (elec_charge ->At(vec_elec_level4.at(elec1)));
      double const Elec2pt     = (elec_pt     ->At(elec2));
      int    const Elec2charge = (elec_charge ->At(vec_elec_level4.at(elec2)));

      bool has_pt_leading_elec = (abs(Elec1pt) > elec_pt_leading) || (abs(Elec2pt) > elec_pt_leading); // only one needs to meet this requirement
      bool has_opposite_charge = (Elec1charge + Elec2charge == 0);
      
      if(!has_pt_leading_elec) continue;
      std::vector<size_t> vec_pair;
      vec_pair = {vec_elec_level4.at(elec1), vec_elec_level4.at(elec2)};
      vec_elec_level5.push_back(vec_pair);
      if(!has_opposite_charge) continue;
      vec_pair = {vec_elec_level4.at(elec1), vec_elec_level4.at(elec2)};
      vec_elec_level6.push_back(vec_pair);
    }
  }

  H1("Amount_of_Electrons_after_no_cut")            ->Fill(vec_elec_level0.size());
  H1("Amount_of_Electrons_after_HLT_cut")           ->Fill(vec_elec_level1.size());
  H1("Amount_of_Electrons_after_medium_cutBased")   ->Fill(vec_elec_level2.size());
  H1("Amount_of_Electrons_after_eta_cut")           ->Fill(vec_elec_level3.size());
  H1("Amount_of_Electrons_after_subleading_pt_cut") ->Fill(vec_elec_level4.size());
  H1("Amount_of_Electrons_after_leading_pt_cut")    ->Fill(vec_elec_level5.size()*2);
  H1("Amount_of_Electrons_after_charge_cut")        ->Fill(vec_elec_level6.size()*2);




  if( (!(di_nMuon == 2) || di_HLT_Muon == false) && (!(di_nElec == 2) || di_HLT_Elec == false) ) { // skip this event if no muon or electron pair exists and check the high level triggers
  } else {
    oss << "\033[32m" << " ----- possible candidates in this event ----- " << "\033[0m" << std::endl;
    // ----- muon channel ----- //
    if( di_nMuon > 1 ) {
      for (size_t muon1Idx = 0; muon1Idx < di_nMuon; ++muon1Idx) {
        for (size_t muon2Idx = muon1Idx + 1; muon2Idx < di_nMuon; ++muon2Idx) { // prevent double counting
          bool   const Muon1tightId        = (muon_tightId       ->At(muon1Idx));
          bool   const Muon1isGlobal       = (muon_isGlobal      ->At(muon1Idx));
          int    const Muon1nStations      = (muon_nStations     ->At(muon1Idx));
          float  const Muon1dxy            = (muon_dxy           ->At(muon1Idx));
          float  const Muon1dz             = (muon_dz            ->At(muon1Idx));
          int    const Muon1nTrackerLayers = (muon_nTrackerLayers->At(muon1Idx));
          int    const Muon1charge         = (muon_charge        ->At(muon1Idx));
          double const Muon1iso            = (muon_iso           ->At(muon1Idx));
          double const Muon1pt             = (muon_pt            ->At(muon1Idx));
          double const Muon1eta            = (muon_eta           ->At(muon1Idx));
          double const Muon1phi            = (muon_phi           ->At(muon1Idx));
          double const Muon1mass           = (muon_mass          ->At(muon1Idx));

          bool   const Muon2tightId        = (muon_tightId       ->At(muon2Idx));
          bool   const Muon2isGlobal       = (muon_isGlobal      ->At(muon2Idx));
          int    const Muon2nStations      = (muon_nStations     ->At(muon2Idx));
          float  const Muon2dxy            = (muon_dxy           ->At(muon2Idx));
          float  const Muon2dz             = (muon_dz            ->At(muon2Idx));
          int    const Muon2nTrackerLayers = (muon_nTrackerLayers->At(muon2Idx));
          int    const Muon2charge         = (muon_charge        ->At(muon2Idx));
          double const Muon2iso            = (muon_iso           ->At(muon2Idx));
          double const Muon2pt             = (muon_pt            ->At(muon2Idx));
          double const Muon2eta            = (muon_eta           ->At(muon2Idx));
          double const Muon2phi            = (muon_phi           ->At(muon2Idx));
          double const Muon2mass           = (muon_mass          ->At(muon2Idx));

          ROOT::Math::PtEtaPhiMVector muon1p4(Muon1pt, Muon1eta, Muon1phi, Muon1mass);
          ROOT::Math::PtEtaPhiMVector muon2p4(Muon2pt, Muon2eta, Muon2phi, Muon2mass); 
          ROOT::Math::PtEtaPhiMVector muon_pair_p4 = muon1p4 + muon2p4;

          bool has_nStations = (Muon1nStations > 1) && (Muon2nStations > 1);
          bool has_impact_param = (Muon1dxy < 0.2) && (Muon1dz < 0.5) && (Muon2dxy < 0.2) && (Muon2dz < 0.5);
          bool has_nTrackerLayers = (Muon1nTrackerLayers >= 6) && (Muon2nTrackerLayers >= 6);
          bool has_opposite_charge = (Muon1charge + Muon2charge == 0);
          bool has_iso_muon1 = abs(Muon1iso) < muon_iso_tightness;
          bool has_iso_muon2 = abs(Muon2iso) < muon_iso_tightness;
          bool has_pt_leading_muon = (abs(Muon1pt) > muon_pt_leading) || (abs(Muon2pt) > muon_pt_leading); // only one needs to meet this requirement
          bool has_pt_subleading_muon = (abs(Muon1pt) > muon_pt_subleading) && (abs(Muon2pt) > muon_pt_subleading); // both need to meet this requirement
          bool has_eta_cut_muon = (abs(Muon1eta) < muon_eta_cut) && (abs(Muon2eta) < muon_eta_cut); // both with eta cut
          
          if( Muon1tightId && Muon2tightId && Muon1isGlobal && Muon2isGlobal && has_nStations && has_impact_param && has_nTrackerLayers && has_opposite_charge && has_iso_muon1 && has_iso_muon2 && has_pt_leading_muon && has_pt_subleading_muon && has_eta_cut_muon) { // check Id criteria, Global muon, muon isolation, charge and cuts 
            if( abs(muon_pair_p4.M() - 91.) < muon_Z_margin ) { // check if mass is within a margin arround Z-mass
              oss << "filling muon histograms" << std::endl;
              H1("Muon_channel_lepton1_pt") ->Fill(Muon1pt);
              H1("Muon_channel_lepton1_eta")->Fill(Muon1eta);
              H1("Muon_channel_lepton1_phi")->Fill(Muon1phi);
              H1("Muon_channel_lepton2_pt") ->Fill(Muon2pt);
              H1("Muon_channel_lepton2_eta")->Fill(Muon2eta);
              H1("Muon_channel_lepton2_phi")->Fill(Muon2phi);

              if(Muon1charge > 0) {
		H1("Muon_channel_lepton_plus_pt") ->Fill(Muon1pt);
		H1("Muon_channel_lepton_plus_eta")->Fill(Muon1eta);
		H1("Muon_channel_lepton_plus_phi")->Fill(Muon1phi);
              }else if(Muon1charge < 0) {
                H1("Muon_channel_lepton_minus_pt") ->Fill(Muon1pt);
                H1("Muon_channel_lepton_minus_eta")->Fill(Muon1eta);
                H1("Muon_channel_lepton_minus_phi")->Fill(Muon1phi);
              }

              if(Muon2charge > 0) {
                H1("Muon_channel_lepton_plus_pt") ->Fill(Muon2pt);
                H1("Muon_channel_lepton_plus_eta")->Fill(Muon2eta);
                H1("Muon_channel_lepton_plus_phi")->Fill(Muon2phi);
              }else if(Muon2charge < 0) {
                H1("Muon_channel_lepton_minus_pt") ->Fill(Muon2pt);
                H1("Muon_channel_lepton_minus_eta")->Fill(Muon2eta);
                H1("Muon_channel_lepton_minus_phi")->Fill(Muon2phi);
              }

              H1("Muon_channel_Z_mass")     ->Fill(muon_pair_p4.M());
              H1("Muon_channel_Z_pt")       ->Fill(muon_pair_p4.Pt());
              H1("Muon_channel_Z_eta")      ->Fill(muon_pair_p4.Eta());
              H1("Muon_channel_Z_phi")      ->Fill(muon_pair_p4.Phi());
              oss << "muon histograms filled" << std::endl;
            }
          }
        }
      }
    }




    // ----- electron channel ----- //
    if( di_nElec > 1 ) {
      for (size_t elec1Idx = 0; elec1Idx < di_nElec; ++elec1Idx) {
        for (size_t elec2Idx = elec1Idx + 1; elec2Idx < di_nElec; ++elec2Idx) { // prevent double counting
          int    const Elec1cutBased = (elec_cutBased->At(elec1Idx));
          double const Elec1pt       = (elec_pt      ->At(elec1Idx));
          double const Elec1eta      = (elec_eta     ->At(elec1Idx));
          double const Elec1phi      = (elec_phi     ->At(elec1Idx));
          int    const Elec1charge   = (elec_charge  ->At(elec1Idx));
          double const Elec1mass     = (elec_mass    ->At(elec1Idx));

          int    const Elec2cutBased = (elec_cutBased->At(elec2Idx));
          double const Elec2pt       = (elec_pt      ->At(elec2Idx));
          double const Elec2eta      = (elec_eta     ->At(elec2Idx));
          double const Elec2phi      = (elec_phi     ->At(elec2Idx));
          int    const Elec2charge   = (elec_charge  ->At(elec2Idx));
          double const Elec2mass     = (elec_mass    ->At(elec2Idx));

          ROOT::Math::PtEtaPhiMVector elec1p4(Elec1pt, Elec1eta, Elec1phi, Elec1mass);
          ROOT::Math::PtEtaPhiMVector elec2p4(Elec2pt, Elec2eta, Elec2phi, Elec2mass); 
          ROOT::Math::PtEtaPhiMVector elec_pair_p4 = elec1p4 + elec2p4;

          bool has_medium_cutBased = (Elec1cutBased == 3) && (Elec2cutBased == 3);
          bool has_pt_leading_elec = (abs(Elec1pt) > elec_pt_leading) || (abs(Elec2pt) > elec_pt_leading); // one needs to meet this requirement
          bool has_pt_subleading_elec = (abs(Elec1pt) > elec_pt_subleading) && (abs(Elec2pt) > elec_pt_subleading); // both need to meet this requirement
          bool has_eta_cut_elec = (abs(Elec1eta) < elec_eta_cut) && (abs(Elec2eta) < elec_eta_cut); // both with eta cut
          bool has_opposite_charge = (Elec1charge + Elec2charge == 0);

          if( has_medium_cutBased && has_opposite_charge && has_pt_leading_elec && has_pt_subleading_elec && has_eta_cut_elec ) { // check elec isolation, charge and cuts 
            if( abs(elec_pair_p4.M() - 91.) < elec_Z_margin ) { // check if mass is within a margin  arround Z-mass
              //has_requi_elec_pair = true;
              oss << "filling electron histograms" << std::endl;
              H1("Electron_channel_lepton1_pt") ->Fill(Elec1pt);
              H1("Electron_channel_lepton1_eta")->Fill(Elec1eta);
              H1("Electron_channel_lepton1_phi")->Fill(Elec1phi);
              H1("Electron_channel_lepton2_pt") ->Fill(Elec2pt);
              H1("Electron_channel_lepton2_eta")->Fill(Elec2eta);
              H1("Electron_channel_lepton2_phi")->Fill(Elec2phi);

              if(Elec1charge > 0) {
		H1("Electron_channel_lepton_plus_pt") ->Fill(Elec1pt);
		H1("Electron_channel_lepton_plus_eta")->Fill(Elec1eta);
		H1("Electron_channel_lepton_plus_phi")->Fill(Elec1phi);
              }else if(Elec1charge < 0) {
                H1("Electron_channel_lepton_minus_pt") ->Fill(Elec1pt);
                H1("Electron_channel_lepton_minus_eta")->Fill(Elec1eta);
                H1("Electron_channel_lepton_minus_phi")->Fill(Elec1phi);
              }

              if(Elec2charge > 0) {
                H1("Electron_channel_lepton_plus_pt") ->Fill(Elec2pt);
                H1("Electron_channel_lepton_plus_eta")->Fill(Elec2eta);
                H1("Electron_channel_lepton_plus_phi")->Fill(Elec2phi);
              }else if(Elec2charge < 0) {
                H1("Electron_channel_lepton_minus_pt") ->Fill(Elec2pt);
                H1("Electron_channel_lepton_minus_eta")->Fill(Elec2eta);
                H1("Electron_channel_lepton_minus_phi")->Fill(Elec2phi);
              }

              H1("Electron_channel_Z_mass")     ->Fill(elec_pair_p4.M());
              H1("Electron_channel_Z_pt")       ->Fill(elec_pair_p4.Pt());
              H1("Electron_channel_Z_eta")      ->Fill(elec_pair_p4.Eta());
              H1("Electron_channel_Z_phi")      ->Fill(elec_pair_p4.Phi());
              oss << "electron histograms filled" << std::endl;
            }
          }
        }
      }
    }
    oss << "\033[32m" << " ----- possible candidates in this event examined ----- " << "\033[0m" << std::endl;
  }
  std::cout << oss.str();
}
