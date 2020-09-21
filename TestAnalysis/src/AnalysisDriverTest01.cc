#include <XPlusCharmAnalysis/TestAnalysis/interface/AnalysisDriverTest01.h>
#include <XPlusCharmAnalysis/TestAnalysis/interface/Lepton_pair.h>
#include <XPlusCharmAnalysis/Core/interface/Utils.h>
#define _USE_MATH_DEFINES
#include <cmath>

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






Lepton_pair::Lepton_pair(const std::string collection,
                         const size_t first_lepton,
                         const size_t secon_lepton) 
: AnalysisDriverBase() {
  collectionName = collection;
  lepton1Idx = first_lepton;
  lepton2Idx = secon_lepton;
}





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
  // ### paper requirements ###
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
  
  // ### paper analysis histograms ###
  std::string channel = "Muon";
  for(int i = 0 ; i < 2; ++i) {
    addTH1D(channel + "_channel_lepton1_pt", linspace(0, 100, 101));
    addTH1D(channel + "_channel_lepton1_eta", linspace(0, 2.4, 101));
    addTH1D(channel + "_channel_lepton1_phi", linspace(0, 2*M_PI, 101));
    addTH1D(channel + "_channel_lepton2_pt", linspace(0, 100, 101));
    addTH1D(channel + "_channel_lepton2_eta", linspace(0, 2.4, 101));
    addTH1D(channel + "_channel_lepton2_phi", linspace(0, 2*M_PI, 101));
    addTH1D(channel + "_channel_Z_mass", linspace(0, 110, 1101));
    addTH1D(channel + "_channel_Z_pt", linspace(0, 100, 101));
    addTH1D(channel + "_channel_Z_eta", linspace(0, 2.4, 101));
    addTH1D(channel + "_channel_Z_phi", linspace(0, 2*M_PI, 101));
    channel = "Electron";
  }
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
                                          const float muon_eta, // default 2.4
                                          const float muon_Z_margin, 
                                          const float elec_iso_tightness, // not described in paper
                                          const float elec_pt_leading, 
                                          const float elec_pt_subleading, 
                                          const float elec_eta, // default 2.4
                                          const float elec_Z_margin) {
  std::ostringstream oss;
  auto const di_nMuon(*value_ptr<uint>("nMuon", true));
  auto const di_nElec(*value_ptr<uint>("nElectron", true));
  auto const di_HLT_Muon(*value_ptr<bool>("HLT_IsoMu24", true));
  // auto const di_HLT_TkMuon(*value_ptr<uint>("HLT_IsoTkMu24", true)); // mentioned in paper but not in nanoAOD branches 
  auto const di_HLT_Elec(*value_ptr<bool>("HLT_Ele27_WPTight_Gsf", true));
  //bool has_requi_muon_pair = false;
  //bool has_requi_elec_pair = false;

  if( (di_nMuon < 2 || di_HLT_Muon == false) && (di_nElec < 2 || di_HLT_Elec == false) ) { // skip this event if no muon or electron pair exists and check the high level triggers
  } else {

    // ### muon channel ###
    if( di_nMuon > 1 ) {
      for (size_t muon1_Idx = 0; muon1_Idx < di_nMuon; ++muon1_Idx) {
        for (size_t muon2_Idx = muon1_Idx + 1; muon2_Idx < di_nMuon; ++muon2_Idx) { // prevent double counting

          Lepton_pair muon_pair ("Muon", muon1_Idx, muon2_Idx);

          bool has_pt_leading_muon = (abs(muon_pair.lepton1pt()) > muon_pt_leading) || (abs(muon_pair.lepton2pt()) > muon_pt_leading); // one needs to meet this requirement
          bool has_pt_subleading_muon = (abs(muon_pair.lepton1pt()) > muon_pt_subleading) && (abs(muon_pair.lepton2pt()) > muon_pt_subleading); // both need to meet this requirement
          bool has_eta_cut_muon = (abs(muon_pair.lepton1eta()) < muon_eta) && (abs(muon_pair.lepton2eta()) < muon_eta); // both with eta cut
          bool has_opposite_charge = muon_pair.charge() == 0;
          bool has_iso_muon1 = abs(muon_pair.lepton1iso()) < muon_iso_tightness;
          bool has_iso_muon2 = abs(muon_pair.lepton2iso()) < muon_iso_tightness;

          if( has_iso_muon1 && has_iso_muon2 && has_opposite_charge && has_pt_leading_muon && has_pt_subleading_muon && has_eta_cut_muon) { // check muon isolation, charge and cuts 
            if( abs(muon_pair.invariant_mass() - 91.) < muon_Z_margin ) { // check if mass is within a margin arround Z-mass
              //has_requi_muon_pair = true;
              H1("Muon_channel_lepton1_pt")->Fill(muon_pair.lepton1pt());
              H1("Muon_channel_lepton1_eta")->Fill(muon_pair.lepton1eta());
              H1("Muon_channel_lepton1_phi")->Fill(muon_pair.lepton1phi());
              H1("Muon_channel_lepton2_pt")->Fill(muon_pair.lepton2pt());
              H1("Muon_channel_lepton2_eta")->Fill(muon_pair.lepton2eta());
              H1("Muon_channel_lepton2_phi")->Fill(muon_pair.lepton2phi());
              H1("Muon_channel_Z_mass")->Fill(muon_pair.invariant_mass());
              H1("Muon_channel_Z_pt")->Fill(muon_pair.pt());
              H1("Muon_channel_Z_eta")->Fill(muon_pair.eta());
              H1("Muon_channel_Z_phi")->Fill(muon_pair.phi());
            }
          }
        }
      }
    }
    // ### electron channel ###
    if( di_nElec > 1 /*|| has_requi_muon_pair == false*/) {
      for (size_t elec1_Idx = 0; elec1_Idx < di_nElec; ++elec1_Idx) {
        for (size_t elec2_Idx = elec1_Idx + 1; elec2_Idx < di_nElec; ++elec2_Idx) { // prevent double counting

          Lepton_pair elec_pair ("Electron", elec1_Idx, elec2_Idx);

          bool has_pt_leading_elec = (abs(elec_pair.lepton1pt()) > elec_pt_leading) || (abs(elec_pair.lepton2pt()) > elec_pt_leading); // one needs to meet this requirement
          bool has_pt_subleading_elec = (abs(elec_pair.lepton1pt()) > elec_pt_subleading) && (abs(elec_pair.lepton2pt()) > elec_pt_subleading); // both need to meet this requirement
          bool has_eta_cut_elec = (abs(elec_pair.lepton1eta()) < elec_eta) && (abs(elec_pair.lepton2eta()) < elec_eta); // both with eta cut
          bool has_opposite_charge = elec_pair.charge() == 0;
          //bool has_iso_elec1 = abs(elec_pair.lepton1iso()) < elec_iso_tightness;
          //bool has_iso_elec2 = abs(elec_pair.lepton2iso()) < elec_iso_tightness;

          if( /*has_iso_elec1 && has_iso_elec2 &&*/ has_opposite_charge && has_pt_leading_elec && has_pt_subleading_elec && has_eta_cut_elec ) { // check elec isolation, charge and cuts 
            if( abs(elec_pair.invariant_mass() - 91.) < elec_Z_margin ) { // check if mass is within a margin  arround Z-mass
              //has_requi_elec_pair = true;
              H1("Electron_channel_lepton1_pt")->Fill(elec_pair.lepton1pt());
              H1("Electron_channel_lepton1_eta")->Fill(elec_pair.lepton1eta());
              H1("Electron_channel_lepton1_phi")->Fill(elec_pair.lepton1phi());
              H1("Electron_channel_lepton2_pt")->Fill(elec_pair.lepton2pt());
              H1("Electron_channel_lepton2_eta")->Fill(elec_pair.lepton2eta());
              H1("Electron_channel_lepton2_phi")->Fill(elec_pair.lepton2phi());
              H1("Electron_channel_Z_mass")->Fill(elec_pair.invariant_mass());
              H1("Electron_channel_Z_pt")->Fill(elec_pair.pt());
              H1("Electron_channel_Z_eta")->Fill(elec_pair.eta());
              H1("Electron_channel_Z_phi")->Fill(elec_pair.phi());
            }
          }
        }
      }
    }
  }
  std::cout << oss.str();
}
/*
void AnalysisDriverTest01::paper_analysis(const float muon_iso_tightness, // 0.25 in the paper and 0.15 in the analysis notes
                                          const float muon_pt_leading, 
                                          const float muon_pt_subleading, 
                                          const float muon_eta, // default 2.4
                                          const float muon_Z_margin, 
                                          const float elec_iso_tightness, // not described in paper
                                          const float elec_pt_leading, 
                                          const float elec_pt_subleading, 
                                          const float elec_eta, // default 2.4
                                          const float elec_Z_margin) {
  std::ostringstream oss;
  auto const di_nMuon(*value_ptr<uint>("nMuon", true));
  auto const di_nElec(*value_ptr<uint>("nElectron", true));
  auto const di_HLT_Muon(*value_ptr<bool>("HLT_IsoMu24", true));
  // auto const di_HLT_TkMuon(*value_ptr<uint>("HLT_IsoTkMu24", true)); // mentioned in paper but not in nanoAOD branches 
  auto const di_HLT_Elec(*value_ptr<bool>("HLT_Ele27_WPTight_Gsf", true));

  if( (di_nMuon < 2 || di_HLT_Muon == false) && (di_nElec < 2 || di_HLT_Elec == false) ) {
  } else {
    auto const* di_Muon_pt      (array_ptr<float>("Muon" + "_pt", true));
    auto const* di_Muon_eta     (array_ptr<float>("Muon" + "_eta", true));
    auto const* di_Muon_phi     (array_ptr<float>("Muon" + "_phi", true));
    auto const* di_Muon_charge  (array_ptr<int>  ("Muon" + "_charge", true));
    auto const* di_Muon_pfRelIso(array_ptr<float>("Muon" + "_pfRelIso04" + "_all", true));
    auto const* di_Elec_pt      (array_ptr<float>("Elec" + "_pt", true));
    auto const* di_Elec_eta     (array_ptr<float>("Elec" + "_eta", true));
    auto const* di_Elec_phi     (array_ptr<float>("Elec" + "_phi", true));
    auto const* di_Elec_charge  (array_ptr<int>  ("Elec" + "_charge", true));
    auto const* di_Elec_pfRelIso(array_ptr<float>("Elec" + "_pfRelIso03" + "_all", true));
    bool has_requi_muon_pair = false;
    bool has_requi_elec_pair = false;
    
    // ### check offline muon pair requirements ###
    if( di_nMuon > 1 ) {  
      for (size_t muon1_Idx = 0; muon1_Idx < di_nMuon; ++muon1_Idx) {
        for (size_t muon2_Idx = muon1_Idx + 1; muon2_Idx < di_nMuon; ++muon2_Idx) { // prevent double counting
          bool has_pt_leading_muon = (abs(di_Muon_pt->At(muon1_Idx)) > muon_pt_leading) || (abs(di_Muon_pt->At(muon2_Idx)) > muon_pt_leading); // one needs to meet this requirement
          bool has_pt_subleading_muon = (abs(di_Muon_pt->At(muon1_Idx)) > muon_pt_subleading) && (abs(di_Muon_pt->At(muon2_Idx)) > muon_pt_subleading); // both need to meet this requirement
          bool has_eta_cut_muon = (abs(di_Muon_eta->At(muon1_Idx)) < muon_eta) && (abs(di_Muon_eta->At(muon2_Idx)) < muon_eta); // both with eta cut
          bool has_opposite_charge = di_Muon_charge->At(muon1_Idx) * di_Muon_charge->At(muon2_Idx) < 0;
          bool has_iso_muon1 = abs(di_Muon_pfRelIso->At(muon1_Idx)) < muon_iso_tightness;
          bool has_iso_muon2 = abs(di_Muon_pfRelIso->At(muon2_Idx)) < muon_iso_tightness;
          if( has_iso_muon1 && has_iso_muon2 && has_opposite_charge && has_pt_leading_muon && has_pt_subleading_muon && has_eta_cut_muon) { // check muon isolation, charge and cuts 
            if( abs(sqrt(invariant_mass_squared(di_Muon_pt->At(muon1_Idx), 
                                                di_Muon_pt->At(muon2_Idx), 
                                                di_Muon_eta->At(muon1_Idx), 
                                                di_Muon_eta->At(muon2_Idx), 
                                                di_Muon_phi->At(muon1_Idx), 
                                                di_Muon_phi->At(muon2_Idx))) - 91.) < muon_Z_margin ) { // check if mass is within a margin arround Z-mass
              has_requi_muon_pair = true;
            }
          }
        }
      }
    }
    // ### check offline electron requriements ###
    if( di_nElec > 1 ) {
      for (size_t elec1_Idx = 0; elec1_Idx < di_nElec; ++elec1_Idx) {
        for (size_t elec2_Idx = elec1_Idx + 1; elec2_Idx < di_nElec; ++elec2_Idx) { // prevent double counting
          bool has_pt_leading_elec = (abs(di_Elec_pt->At(elec1_Idx)) > elec_pt_leading) || (abs(di_Elec_pt->At(elec2_Idx)) > elec_pt_leading); // one needs to meet this requirement
          bool has_pt_subleading_elec = (abs(di_Elec_pt->At(elec1_Idx)) > elec_pt_subleading) && (abs(di_Elec_pt->At(elec2_Idx)) > elec_pt_subleading); // both need to meet this requirement
          bool has_eta_cut_elec = (abs(di_Elec_eta->At(elec1_Idx)) < elec_eta) && (abs(di_Elec_eta->At(elec2_Idx)) < elec_eta); // both with eta cut
          bool has_opposite_charge = di_Elec_charge->At(elec1_Idx) * di_Elec_charge->At(elec2_Idx) < 0;
          bool has_iso_elec1 = abs(di_Elec_pfRelIso->At(elec1_Idx)) < elec_iso_tightness;
          bool has_iso_elec2 = abs(di_Elec_pfRelIso->At(elec2_Idx)) < elec_iso_tightness;
          if( has_iso_elec1 && has_iso_elec2 && has_opposite_charge && has_pt_leading_elec && has_pt_subleading_elec && has_eta_cut_elec ) { // check elec isolation, charge and cuts 
            if( abs(sqrt(invariant_mass_squared(di_Elec_pt->At(elec1_Idx), 
                                                di_Elec_pt->At(elec2_Idx), 
                                                di_Elec_eta->At(elec1_Idx), 
                                                di_Elec_eta->At(elec2_Idx), 
                                                di_Elec_phi->At(elec1_Idx), 
                                                di_Elec_phi->At(elec2_Idx))) - 91.) < elec_Z_margin ) { // check if mass is within a margin  arround Z-mass
              has_requi_elec_pair = true;
            }
          }
        }
      }
    }
    // ### parameter plots ###
    // theta = 2*arctan(exp(-eta)
    // eta = -ln(tan(theta/2))
    //
    float theta(const float eta) { 
      return (2 * arctan(exp(-1*eta)))
    } 
    float theta1 = theta(Lept_eta->At(lept1); // TODO define lept1 and lept2
    float theta2 = theta(Lept_eta->At(lept2);
    float thetaZ = (theta1 + theta2) % (2*M_PI);
    float phiZ = (Lept_phi->At(lept1) + Lept_phi->At(lept2)) % (2*M_PI);

    if( has_requi_muon_pair ) {
      H1(channel + "_channel_Z_mass")->Fill(sqrt(invariant_mass_squared(di_Muon_pt->At(muon1_Idx), 
                                                                        di_Muon_pt->At(muon2_Idx), 
                                                                        di_Muon_eta->At(muon1_Idx),
                                                                        di_Muon_eta->At(muon2_Idx),
                                                                        di_Muon_phi->At(muon1_Idx),
                                                                        di_Muon_phi->At(muon2_Idx))));
      H1(channel + "_channel_Z_eta")->Fill(thetaZ);
      H1(channel + "_channel_Z_phi")->Fill(phiZ);



    }
    if( has_requi_elec_pair ) {
    }
    // ### hadronic jet selection ###
  }
  std::cout << oss.str();
}
*/
