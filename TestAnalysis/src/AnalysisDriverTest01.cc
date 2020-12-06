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

  // histogram: events counter
  addTH1D("eventsProcessed", {0, 1});
  //
  muonPt_min_ = 20.;
  // ----- paper requirements ----- //
  is_MC_analysis_ = false;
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
  jet_pt_cut_ = 30.;
  jet_eta_cut_ = 2.4;
  deltaR_cut_ = 0.4;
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
  oss << "jet_pt_cut_         = " << jet_pt_cut_          << std::endl;
  oss << "jet_eta_cut_        = " << jet_eta_cut_         << std::endl;
  oss << "deltaR_cut_         = " << deltaR_cut_         << std::endl;
  oss << "---------------------------------------------------" << std::endl;
  // ----- muon cut flow histograms ----- //
  addTH1D("Amount_of_Muons_after_no_cut",                                       linspace(-1, 9, 11));
  addTH1D("Amount_of_Muons_after_HLT_cut",                                      linspace(-1, 9, 11));
  addTH1D("Amount_of_Muons_after_tightID_cut",                                  linspace(-1, 9, 11));
//  addTH1D("Amount_of_Muons_after_Global_+_nStations_+_dxy_+_dz_+_nTracker_cut", linspace(-1, 9, 11));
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
  std::vector<std::string> event_flavours = {"Data", "none", "b", "c", "cc", "light"};
  std::string accompanying_boson = "Z";
  for(const auto& event_flavour: event_flavours) {
    std::string channel = "Muon";
    for(int i = 0 ; i < 2; ++i) {
      addTH1D(event_flavour + "_event_" + channel + "_channel_lepton1_pt",       linspace(0, 100, 101));
      addTH1D(event_flavour + "_event_" + channel + "_channel_lepton1_eta",      linspace(-2.4, 2.4, 101));
      addTH1D(event_flavour + "_event_" + channel + "_channel_lepton1_phi",      linspace(-4, 4, 101));
      addTH1D(event_flavour + "_event_" + channel + "_channel_lepton2_pt",       linspace(0, 100, 101));
      addTH1D(event_flavour + "_event_" + channel + "_channel_lepton2_eta",      linspace(-2.4, 2.4, 101));
      addTH1D(event_flavour + "_event_" + channel + "_channel_lepton2_phi",      linspace(-4, 4, 101));
      addTH1D(event_flavour + "_event_" + channel + "_channel_lepton_plus_pt",   linspace(0, 100, 101));
      addTH1D(event_flavour + "_event_" + channel + "_channel_lepton_plus_eta",  linspace(-2.4, 2.4, 101));
      addTH1D(event_flavour + "_event_" + channel + "_channel_lepton_plus_phi",  linspace(-4, 4, 101));
      addTH1D(event_flavour + "_event_" + channel + "_channel_lepton_minus_pt",  linspace(0, 100, 101));
      addTH1D(event_flavour + "_event_" + channel + "_channel_lepton_minus_eta", linspace(-2.4, 2.4, 101));
      addTH1D(event_flavour + "_event_" + channel + "_channel_lepton_minus_phi", linspace(-4, 4, 101));
      addTH1D(event_flavour + "_event_" + channel + "_channel_Z_mass",           linspace(70, 110, 101));
      addTH1D(event_flavour + "_event_" + channel + "_channel_Z_pt",             linspace(0, 100, 101));
      addTH1D(event_flavour + "_event_" + channel + "_channel_Z_eta",            linspace(-6, 6, 101));
      addTH1D(event_flavour + "_event_" + channel + "_channel_Z_phi",            linspace(-4, 4, 101));
      channel = "Electron";
    }

  // ----- Jet histograms ----- //
    addTH1D(accompanying_boson + "_" + event_flavour + "_event_Jet_hadronFlavour_before_cuts", linspace(0, 21, 22));
    addTH1D(accompanying_boson + "_" + event_flavour + "_event_Jet_hadronFlavour_after_cuts", linspace(0, 21, 22));

    std::vector<std::string> list_1D_Jet_cut_flow = {"Amount_of_" + accompanying_boson + "_" + event_flavour + "_event_Jets_after_no_cut",         
                                                     "Amount_of_" + accompanying_boson + "_" + event_flavour + "_event_Jets_after_loose_Id_cut",   
                                                     "Amount_of_" + accompanying_boson + "_" + event_flavour + "_event_Jets_after_loose_puId_cut", 
                                                     "Amount_of_" + accompanying_boson + "_" + event_flavour + "_event_Jets_after_eta_cut",        
                                                     "Amount_of_" + accompanying_boson + "_" + event_flavour + "_event_Jets_after_pt_cut",         
                                                     "Amount_of_" + accompanying_boson + "_" + event_flavour + "_event_Jets_after_deltaRmuon_cut"};
    for(const auto& histo_title: list_1D_Jet_cut_flow) {
      addTH1D(histo_title, linspace(0, 20, 21));
    }

    std::vector<std::string> list_1D_Jet_discriminators = {accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_b"        ,
                                                           accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_c"        ,
                                                           accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_otherFlav"};
    for(const auto& histo_title: list_1D_Jet_discriminators) {
      addTH1D(histo_title + "_CvsB", linspace(-3, 1, 81));
      addTH1D(histo_title + "_CvsL", linspace(-3, 1, 81));
    }

    std::vector<std::string> list_2D_Jet_discriminators = {accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_b"        ,
                                                           accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_c"        ,
                                                           accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_otherFlav"};
    for(const auto& histo_title: list_2D_Jet_discriminators) {
      addTH2D(histo_title + "_CvsL_CvsB", linspace(0, 1, 101), linspace(0, 1, 101));
    }

/*
    addTH2D("Z_Jet_btagDeepCSV_CvsB_pt",  linspace(0, 1, 101), linspace(0, 400, 401));
    addTH2D("Z_Jet_btagDeepCSV_CvsL_pt",  linspace(0, 1, 101), linspace(0, 400, 401));
    addTH2D("Z_Jet_btagDeepFlav_CvsB_pt", linspace(0, 1, 101), linspace(0, 400, 401));
    addTH2D("Z_Jet_btagDeepFlav_CvsL_pt", linspace(0, 1, 101), linspace(0, 400, 401));
*/
    std::vector<std::string> list_1D_Jet_mass_kin = {accompanying_boson +"_"+ event_flavour + "_event_Jet",
                                                     accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "DeepCSV_tag_b",
                                                     accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "DeepCSV_tag_c",
                                                     accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "DeepFlav_tag_b",
                                                     accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "DeepFlav_tag_c",
                                                     accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_b",
                                                     accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_c",
                                                     accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_otherFlav",
                                                     accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_b"         +"_"+ "DeepCSV_tag_b" ,
                                                     accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_b"         +"_"+ "DeepCSV_tag_c" ,
                                                     accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_b"         +"_"+ "DeepFlav_tag_b",
                                                     accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_b"         +"_"+ "DeepFlav_tag_c",
                                                     accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_c"         +"_"+ "DeepCSV_tag_b" ,
                                                     accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_c"         +"_"+ "DeepCSV_tag_c" ,
                                                     accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_c"         +"_"+ "DeepFlav_tag_b",
                                                     accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_c"         +"_"+ "DeepFlav_tag_c",
                                                     accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_otherFlav" +"_"+ "DeepCSV_tag_b" ,
                                                     accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_otherFlav" +"_"+ "DeepCSV_tag_c" ,
                                                     accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_otherFlav" +"_"+ "DeepFlav_tag_b",
                                                     accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_otherFlav" +"_"+ "DeepFlav_tag_c"};

    for(const auto& histo_title: list_1D_Jet_mass_kin) {
      addTH1D(histo_title + "_mass", linspace(0, 50, 101));
      addTH1D(histo_title + "_pt",   linspace(0, 400, 401));
      addTH1D(histo_title + "_eta",  linspace(-6, 6, 101));
      addTH1D(histo_title + "_phi",  linspace(-4, 4, 101));
    }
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
  paper_analysis(is_MC_analysis_,
                 muon_iso_tightness_,
                 muon_pt_leading_, 
                 muon_pt_subleading_,
                 muon_eta_,
                 muon_Z_margin_, 
                 elec_iso_tightness_,
                 elec_pt_leading_,
                 elec_pt_subleading_,
                 elec_eta_,
                 elec_Z_margin_,
                 jet_pt_cut_,// - 15., // temporary change from 30 to 15 GeV
                 jet_eta_cut_,
                 deltaR_cut_);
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

void AnalysisDriverTest01::fill_kin_histos( std::string prefix, const float pt, const float eta, const float phi) {
  H1(prefix + "_pt") ->Fill(pt);
  H1(prefix + "_eta")->Fill(eta);
  H1(prefix + "_phi")->Fill(phi);
}

void AnalysisDriverTest01::fill_mass_kin_histos( std::string prefix, const float mass, const float pt, const float eta, const float phi) {
  H1(prefix + "_mass")->Fill(mass);
  H1(prefix + "_pt")  ->Fill(pt);
  H1(prefix + "_eta") ->Fill(eta);
  H1(prefix + "_phi") ->Fill(phi);
}

std::vector<size_t> AnalysisDriverTest01::Muon_cut_flow(std::vector<size_t> muon_indices,
                                                        const float muon_iso_tightness,
                                                        const float muon_pt_leading, 
                                                        const float muon_pt_subleading, 
                                                        const float muon_eta_cut){
  auto const di_HLT_Muon(*value_ptr<bool>("HLT_IsoMu24", true));

  auto const* muon_tightId       (array_ptr<bool>( "Muon_tightId",        true));
/*
  auto const* muon_isGlobal      (array_ptr<bool>( "Muon_isGlobal",       true));
  auto const* muon_nStations     (array_ptr<int>(  "Muon_nStations",      true));
  auto const* muon_dxy           (array_ptr<float>("Muon_dxy",            true));
  auto const* muon_dz            (array_ptr<float>("Muon_dz",             true));
  auto const* muon_nTrackerLayers(array_ptr<int>(  "Muon_nTrackerLayers", true));
*/
  auto const* muon_charge        (array_ptr<int>(  "Muon_charge",         true));
  auto const* muon_iso           (array_ptr<float>("Muon_pfRelIso04_all", true));
  auto const* muon_pt            (array_ptr<float>("Muon_pt",             true));
  auto const* muon_eta           (array_ptr<float>("Muon_eta",            true));
  // ----- muon cut flow ----- //
  // level | cut
  // ------|-------------
  // 0     | none
  // 1     | HLT
  // 2     | tightID
  // 3     | Global + nStations + dxy + dz + nTracker
  // 4     | isolation
  // 5     | eta
  // 6     | sub leading pt
  // 7     | leading pt
  // 8     | charge
  
  std::vector<size_t> vec_muon_level0;
  std::vector<size_t> vec_muon_level1;
  std::vector<size_t> vec_muon_level2;
  std::vector<size_t> vec_muon_level3;
  std::vector<size_t> vec_muon_level4;
  std::vector<size_t> vec_muon_level5;
  std::vector<size_t> vec_muon_level6;
  std::vector<size_t> vec_muon_level7;
  std::vector<size_t> vec_muon_level8;

  for (size_t muonIdx : muon_indices) {
    vec_muon_level0.push_back(muonIdx);

    if( di_HLT_Muon == false) continue;
    vec_muon_level1.push_back(muonIdx);

    bool const MuontightId = (muon_tightId->At(muonIdx));
    if(!MuontightId) continue;
    vec_muon_level2.push_back(muonIdx);

/*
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
*/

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

  // ----- select events that have at least one leading pt muon ----- //
  for(size_t muonIdx = 0; muonIdx < vec_muon_level6.size(); ++muonIdx) {
    double const Muonpt = (muon_pt->At(muonIdx));
    if(abs(Muonpt) > muon_pt_leading) {
      vec_muon_level7 = vec_muon_level6;
      break;
    }
  }
  // ----- chose the two largest pt muons with opposite charge ----- //
  // 1) dont do anything if less than 2 muons are left after previous cuts
  // 2) create a temporary vector, containing pairs of the ntuple index and the corresponding pt
  // 3) sort these pairs with respect to their pt
  // 4) the first entry is the largest pt muon
  //
  // find the second largest muon with opposite charge to the largest
  // 5) iterate through the pt sorted vector
  // 6) compare the charge
  // 7) the first that is found has the second largest pt
  //
  // 8) sanity check if the largest and second largest pt muons are the same or not
  // 9) store both in the vector for this cut flow level
  if(vec_muon_level7.size() > 1) { // 1)
    std::vector<std::vector<double>> tmp_vec_muon_level7; // 2)
    for(size_t i = 0; i < vec_muon_level7.size(); ++i) {
      double tmp_muon_Idx = vec_muon_level7.at(i);
      double tmp_muon_pt = muon_pt->At(vec_muon_level7.at(i));
      std::vector tmp_vec {tmp_muon_Idx, tmp_muon_pt};
      tmp_vec_muon_level7.push_back(tmp_vec);
    }
    std::sort(tmp_vec_muon_level7.begin(), // 3)
              tmp_vec_muon_level7.end(), 
              [](std::vector<double> a, std::vector<double> b) {return (a[1] > b[1]);});
    int largest_pt_Idx = tmp_vec_muon_level7[0][0]; // 4)
    int second_largest_pt_Idx = -1;
    for(size_t muon2 = 1; muon2 < vec_muon_level7.size(); ++muon2) { // 5)
      size_t Muon2Idx = tmp_vec_muon_level7[muon2][0];
      double const Muon2charge =       (muon_charge->At(Muon2Idx));
      double const largest_pt_charge = (muon_charge->At(largest_pt_Idx));
      if(largest_pt_charge == Muon2charge) continue; // 6)
      second_largest_pt_Idx = tmp_vec_muon_level7[muon2][0]; // 7)
      break;
    }
    if(second_largest_pt_Idx != -1) { // 8)
      vec_muon_level8.push_back(largest_pt_Idx); // 9)
      vec_muon_level8.push_back(second_largest_pt_Idx);
    }
  }

  // ----- fill muon cut flow histograms ----- //
  if(muon_indices.size() == 0) {
    H1("Amount_of_Muons_after_no_cut")                                      ->Fill(0);
    H1("Amount_of_Muons_after_HLT_cut")                                     ->Fill(0);
    H1("Amount_of_Muons_after_tightID_cut")                                 ->Fill(0);
//    H1("Amount_of_Muons_after_Global_+_nStations_+_dxy_+_dz_+_nTracker_cut")->Fill(0);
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
//    if(vec_muon_level3.size() == 0) H1("Amount_of_Muons_after_Global_+_nStations_+_dxy_+_dz_+_nTracker_cut")->Fill(-1., 1.);
//    if(vec_muon_level3.size() != 0) H1("Amount_of_Muons_after_Global_+_nStations_+_dxy_+_dz_+_nTracker_cut")->Fill(vec_muon_level3.size());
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
  return vec_muon_level8;
}


std::vector<size_t> AnalysisDriverTest01::Muon_cut_flow_alt(std::vector<size_t> muon_indices,
                                                            const float muon_iso_tightness,
                                                            const float muon_pt_leading, 
                                                            const float muon_pt_subleading, 
                                                            const float muon_eta_cut){
  std::vector<size_t> output_vector;
  auto const di_HLT_Muon(*value_ptr<bool>("HLT_IsoMu24", true));

  auto const* muon_tightId       (array_ptr<bool>( "Muon_tightId",        true));
/*
  auto const* muon_isGlobal      (array_ptr<bool>( "Muon_isGlobal",       true));
  auto const* muon_nStations     (array_ptr<int>(  "Muon_nStations",      true));
  auto const* muon_dxy           (array_ptr<float>("Muon_dxy",            true));
  auto const* muon_dz            (array_ptr<float>("Muon_dz",             true));
  auto const* muon_nTrackerLayers(array_ptr<int>(  "Muon_nTrackerLayers", true));
*/
  auto const* muon_charge        (array_ptr<int>(  "Muon_charge",         true));
  auto const* muon_iso           (array_ptr<float>("Muon_pfRelIso04_all", true));
  auto const* muon_pt            (array_ptr<float>("Muon_pt",             true));
  auto const* muon_eta           (array_ptr<float>("Muon_eta",            true));

  if(muon_indices.size() == 2 && di_HLT_Muon == true) {
    for(size_t muon1Idx = 0; muon1Idx < muon_indices.size(); ++muon1Idx) {
      for(size_t muon2Idx = muon1Idx + 1; muon2Idx < muon_indices.size(); ++muon2Idx) { // prevent double counting
        bool   const Muon1tightId        = (muon_tightId       ->At(muon1Idx));
/*
        bool   const Muon1isGlobal       = (muon_isGlobal      ->At(muon1Idx));
        int    const Muon1nStations      = (muon_nStations     ->At(muon1Idx));
        float  const Muon1dxy            = (muon_dxy           ->At(muon1Idx));
        float  const Muon1dz             = (muon_dz            ->At(muon1Idx));
        int    const Muon1nTrackerLayers = (muon_nTrackerLayers->At(muon1Idx));
*/
        int    const Muon1charge         = (muon_charge        ->At(muon1Idx));
        double const Muon1iso            = (muon_iso           ->At(muon1Idx));
        double const Muon1pt             = (muon_pt            ->At(muon1Idx));
        double const Muon1eta            = (muon_eta           ->At(muon1Idx));

        bool   const Muon2tightId        = (muon_tightId       ->At(muon2Idx));
/*
        bool   const Muon2isGlobal       = (muon_isGlobal      ->At(muon2Idx));
        int    const Muon2nStations      = (muon_nStations     ->At(muon2Idx));
        float  const Muon2dxy            = (muon_dxy           ->At(muon2Idx));
        float  const Muon2dz             = (muon_dz            ->At(muon2Idx));
        int    const Muon2nTrackerLayers = (muon_nTrackerLayers->At(muon2Idx));
*/
        int    const Muon2charge         = (muon_charge        ->At(muon2Idx));
        double const Muon2iso            = (muon_iso           ->At(muon2Idx));
        double const Muon2pt             = (muon_pt            ->At(muon2Idx));
        double const Muon2eta            = (muon_eta           ->At(muon2Idx));

/*
        bool has_nStations = (Muon1nStations > 1) && (Muon2nStations > 1);
        bool has_impact_param = (Muon1dxy < 0.2) && (Muon1dz < 0.5) && (Muon2dxy < 0.2) && (Muon2dz < 0.5);
        bool has_nTrackerLayers = (Muon1nTrackerLayers >= 6) && (Muon2nTrackerLayers >= 6);
*/
        bool has_opposite_charge = (Muon1charge + Muon2charge == 0);
        bool has_iso_muon1 = abs(Muon1iso) < muon_iso_tightness;
        bool has_iso_muon2 = abs(Muon2iso) < muon_iso_tightness;
        bool has_pt_leading_muon = (abs(Muon1pt) > muon_pt_leading) || (abs(Muon2pt) > muon_pt_leading); // only one needs to meet this requirement
        bool has_pt_subleading_muon = (abs(Muon1pt) > muon_pt_subleading) && (abs(Muon2pt) > muon_pt_subleading); // both need to meet this requirement
        bool has_eta_cut_muon = (abs(Muon1eta) < muon_eta_cut) && (abs(Muon2eta) < muon_eta_cut); // both with eta cut
        
        if( Muon1tightId && Muon2tightId /* && Muon1isGlobal && Muon2isGlobal && has_nStations && has_impact_param && has_nTrackerLayers */ && has_opposite_charge && has_iso_muon1 && has_iso_muon2 && has_pt_leading_muon && has_pt_subleading_muon && has_eta_cut_muon) { // check Id criteria, Global muon, muon isolation, charge and cuts 
          output_vector.push_back(muon1Idx);
          output_vector.push_back(muon2Idx);
        }
      }
    }
  }  
  return output_vector;
}

std::vector<size_t> AnalysisDriverTest01::Cut_muon_Z_mass_window(std::vector<size_t> muon_indices, const float muon_Z_margin) {
  std::vector<size_t> output_vector;
  auto const* muon_pt   (array_ptr<float>("Muon_pt",   true));
  auto const* muon_eta  (array_ptr<float>("Muon_eta",  true));
  auto const* muon_phi  (array_ptr<float>("Muon_phi",  true));
  auto const* muon_mass (array_ptr<float>("Muon_mass", true));
  
  ROOT::Math::PtEtaPhiMVector muon1p4(muon_pt->At(muon_indices[0]), 
                                      muon_eta->At(muon_indices[0]), 
                                      muon_phi->At(muon_indices[0]), 
                                      muon_mass->At(muon_indices[0]));
  ROOT::Math::PtEtaPhiMVector muon2p4(muon_pt->At(muon_indices[1]), 
                                      muon_eta->At(muon_indices[1]), 
                                      muon_phi->At(muon_indices[1]), 
                                      muon_mass->At(muon_indices[1]));
  ROOT::Math::PtEtaPhiMVector muon_pair_p4 = muon1p4 + muon2p4;
  if(abs(muon_pair_p4.M() - 91.) < muon_Z_margin) { // check if mass is within a margin arround Z-mass
    output_vector = muon_indices;
  }
  return output_vector;
}

void AnalysisDriverTest01::Fill_muon_histograms(std::string event_flavour, size_t muon1Idx, size_t muon2Idx, const float muon_Z_margin) {
  auto const* muon_charge (array_ptr<int>(  "Muon_charge", true));
  auto const* muon_pt     (array_ptr<float>("Muon_pt",     true));
  auto const* muon_eta    (array_ptr<float>("Muon_eta",    true));
  auto const* muon_phi    (array_ptr<float>("Muon_phi",    true));
  auto const* muon_mass   (array_ptr<float>("Muon_mass",   true));

  int    const Muon1charge = (muon_charge ->At(muon1Idx));
  double const Muon1pt     = (muon_pt     ->At(muon1Idx));
  double const Muon1eta    = (muon_eta    ->At(muon1Idx));
  double const Muon1phi    = (muon_phi    ->At(muon1Idx));
  double const Muon1mass   = (muon_mass   ->At(muon1Idx));

  int    const Muon2charge = (muon_charge ->At(muon2Idx));
  double const Muon2pt     = (muon_pt     ->At(muon2Idx));
  double const Muon2eta    = (muon_eta    ->At(muon2Idx));
  double const Muon2phi    = (muon_phi    ->At(muon2Idx));
  double const Muon2mass   = (muon_mass   ->At(muon2Idx));

  ROOT::Math::PtEtaPhiMVector muon1p4(Muon1pt, Muon1eta, Muon1phi, Muon1mass);
  ROOT::Math::PtEtaPhiMVector muon2p4(Muon2pt, Muon2eta, Muon2phi, Muon2mass); 
  ROOT::Math::PtEtaPhiMVector muon_pair_p4 = muon1p4 + muon2p4;

  if( abs(muon_pair_p4.M() - 91.) < muon_Z_margin ) { // check if mass is within a margin arround Z-mass
    fill_kin_histos(event_flavour + "_event_Muon_channel_lepton1", Muon1pt, Muon1eta, Muon1phi);
    fill_kin_histos(event_flavour + "_event_Muon_channel_lepton2", Muon2pt, Muon2eta, Muon2phi);
    if(Muon1charge > 0) {
      fill_kin_histos(event_flavour + "_event_Muon_channel_lepton_plus", Muon1pt, Muon1eta, Muon1phi);
    }else if(Muon1charge < 0) {
      fill_kin_histos(event_flavour + "_event_Muon_channel_lepton_minus", Muon1pt, Muon1eta, Muon1phi);
    }

    if(Muon2charge > 0) {
      fill_kin_histos(event_flavour + "_event_Muon_channel_lepton_plus", Muon2pt, Muon2eta, Muon2phi);
    }else if(Muon2charge < 0) {
      fill_kin_histos(event_flavour + "_event_Muon_channel_lepton_minus", Muon2pt, Muon2eta, Muon2phi);
    }

    H1(event_flavour + "_event_Muon_channel_Z_mass")     ->Fill(muon_pair_p4.M());
    fill_kin_histos(event_flavour + "_event_Muon_channel_Z", muon_pair_p4.Pt(), muon_pair_p4.Eta(), muon_pair_p4.Phi());
  }
}

double AnalysisDriverTest01::DeepCSV_CvsB(double Pc, double Pb_bb) {
  if(Pc < 0 || Pb_bb < 0) return -3;
  else return Pc/(Pc+Pb_bb);
}

double AnalysisDriverTest01::DeepCSV_CvsL(double Pc, double Pb_bb) {
  if(Pc < 0 || Pb_bb < 0) {
    return -3;
  } else {
    double Pudsg = 1 - Pc - Pb_bb;
    return Pc/(Pc+Pudsg);
  }
}

double AnalysisDriverTest01::DeepFlav_CvsB(double Pc, double Pb_bb_lepb) {
  return Pc/(Pc+Pb_bb_lepb);
}

double AnalysisDriverTest01::DeepFlav_CvsL(double Pc, double Pb_bb_lepb) {
  double Pudsg = 1 - Pc - Pb_bb_lepb;
  return Pc/(Pc+Pudsg);
}

std::vector<size_t> AnalysisDriverTest01::Jet_cut_flow(std::string accompanying_boson,
                                                       std::string event_flavour, 
                                                       std::vector<size_t> Jet_indices,
                                                       size_t leading_signal_muon_Idx,
                                                       size_t sub_leading_signal_muon_Idx,
                                                       const float jet_pt_cut,
                                                       const float jet_eta_cut,
                                                       const float deltaR_cut) {
  auto const* Jet_Id   (array_ptr<int>  ("Jet_jetId" , true));
  auto const* Jet_puId (array_ptr<int>  ("Jet_puId"  , true));
  auto const* Jet_pt   (array_ptr<float>("Jet_pt"    , true)); 
  auto const* Jet_eta  (array_ptr<float>("Jet_eta"   , true)); 
  auto const* Jet_phi  (array_ptr<float>("Jet_phi"   , true)); 
  auto const* muon_eta (array_ptr<float>("Muon_eta", true));
  auto const* muon_phi (array_ptr<float>("Muon_phi", true));
  std::vector<size_t> vec_jet_passed_0_cuts;
  std::vector<size_t> vec_jet_passed_1_cuts;
  std::vector<size_t> vec_jet_passed_2_cuts;
  std::vector<size_t> vec_jet_passed_3_cuts;
  std::vector<size_t> vec_jet_passed_4_cuts;
  std::vector<size_t> vec_jet_passed_5_cuts;
  for( const auto& jet_Idx: Jet_indices) {
    int    jet_Id   = Jet_Id   ->At(jet_Idx);
    int    jet_puId = Jet_puId ->At(jet_Idx);
    double jet_pt   = Jet_pt   ->At(jet_Idx);
    double jet_eta  = Jet_eta  ->At(jet_Idx);
    double jet_phi  = Jet_phi  ->At(jet_Idx);
    // basic cuts
    bool pass_loose_Id = jet_Id != 0;
    bool pass_loose_puId = jet_puId != 0;
    bool pass_jet_eta_cut = abs(jet_eta) < jet_eta_cut;
    bool pass_jet_pt_cut  = jet_pt > (jet_pt_cut);
    // muon cleaning
    bool intersec_signal_muon = false;
    float const leading_signal_muon_eta =     (muon_eta->At(leading_signal_muon_Idx));
    float const sub_leading_signal_muon_eta = (muon_eta->At(sub_leading_signal_muon_Idx));    
    float const leading_signal_muon_phi =     (muon_phi->At(leading_signal_muon_Idx));
    float const sub_leading_signal_muon_phi = (muon_phi->At(sub_leading_signal_muon_Idx));    
    float const leading_deltaR = utils::deltaR2(jet_eta, jet_phi, leading_signal_muon_eta, leading_signal_muon_phi);
    float const sub_leading_deltaR = utils::deltaR2(jet_eta, jet_phi, sub_leading_signal_muon_eta, sub_leading_signal_muon_phi);
    if(leading_deltaR < deltaR_cut || sub_leading_deltaR < deltaR_cut) {
      intersec_signal_muon = true;
    } else {
      intersec_signal_muon = false;
    }
    
    bool intersec_muons = intersec_signal_muon;
    
    bool passed_1_cuts = pass_loose_Id;
    bool passed_2_cuts = passed_1_cuts && pass_loose_puId;
    bool passed_3_cuts = passed_2_cuts && pass_jet_eta_cut;
    bool passed_4_cuts = passed_3_cuts && pass_jet_pt_cut;
    bool passed_5_cuts = passed_4_cuts && !intersec_muons;
  
    vec_jet_passed_0_cuts.push_back(jet_Idx);
    if(passed_1_cuts) vec_jet_passed_1_cuts.push_back(jet_Idx);
    if(passed_2_cuts) vec_jet_passed_2_cuts.push_back(jet_Idx);
    if(passed_3_cuts) vec_jet_passed_3_cuts.push_back(jet_Idx);
    if(passed_4_cuts) vec_jet_passed_4_cuts.push_back(jet_Idx);
    if(passed_5_cuts) vec_jet_passed_5_cuts.push_back(jet_Idx);
  }
  H1("Amount_of_" + accompanying_boson + "_" + event_flavour + "_event_Jets_after_no_cut")         ->Fill(vec_jet_passed_0_cuts.size());
  H1("Amount_of_" + accompanying_boson + "_" + event_flavour + "_event_Jets_after_loose_Id_cut")   ->Fill(vec_jet_passed_1_cuts.size());
  H1("Amount_of_" + accompanying_boson + "_" + event_flavour + "_event_Jets_after_loose_puId_cut") ->Fill(vec_jet_passed_2_cuts.size());
  H1("Amount_of_" + accompanying_boson + "_" + event_flavour + "_event_Jets_after_eta_cut")        ->Fill(vec_jet_passed_3_cuts.size());
  H1("Amount_of_" + accompanying_boson + "_" + event_flavour + "_event_Jets_after_pt_cut")         ->Fill(vec_jet_passed_4_cuts.size());
  H1("Amount_of_" + accompanying_boson + "_" + event_flavour + "_event_Jets_after_deltaRmuon_cut") ->Fill(vec_jet_passed_5_cuts.size());
  return vec_jet_passed_5_cuts;
}

std::string AnalysisDriverTest01::GenJetFlavour() {
  //std::ostringstream oss;
  auto const  nGenJet             (*value_ptr<uint>("nJet"      , true));
  auto const* GenJet_hadronFlavour(array_ptr<unsigned char>  ("GenJet_hadronFlavour" , true));
  int b_jet = 0;
  int c_jet = 0;
  std::string output;
  if(nGenJet == 0) {
    output = "none";
  } else {
    for(size_t genjet_Idx = 0; genjet_Idx < nGenJet; ++genjet_Idx) {
      size_t hadrFlav = GenJet_hadronFlavour->At(genjet_Idx);
      //oss << hadrFlav << " ";
      if(hadrFlav == 5) {
        ++b_jet;
        break;
      } else if(hadrFlav == 4) {
        ++c_jet;
      }
    }
    if(b_jet > 0) {
      output = "b";
    } else if(c_jet == 1) {
      output = "c";
    } else if(c_jet > 1) {
      output = "cc";
    } else {
      output = "light";
    }
  }
  //oss << "\t" << "\t" << output << std::endl;
  //std::cout << oss.str();
  return output;
}
void AnalysisDriverTest01::Fill_Jet_histograms(bool is_MC_analysis,
                                               std::string accompanying_boson,
                                               std::string event_flavour, 
                                               std::vector<size_t> Jet_indices) {
  auto const* Jet_mass    (array_ptr<float>("Jet_mass" , true)); 
  auto const* Jet_pt      (array_ptr<float>("Jet_pt"   , true)); 
  auto const* Jet_eta     (array_ptr<float>("Jet_eta"  , true)); 
  auto const* Jet_phi     (array_ptr<float>("Jet_phi"  , true)); 

  auto const* Jet_btagDeepB     (array_ptr<float>("Jet_btagDeepB"     , true)); 
  auto const* Jet_btagDeepC     (array_ptr<float>("Jet_btagDeepC"     , true)); 
  auto const* Jet_btagDeepFlavB (array_ptr<float>("Jet_btagDeepFlavB" , true)); 
  auto const* Jet_btagDeepFlavC (array_ptr<float>("Jet_btagDeepFlavC" , true)); 
  auto const* Jet_hadronFlavour (array_ptr<int>("Jet_hadronFlavour"   , true));

  for( const auto& jet_Idx: Jet_indices) {
    fill_mass_kin_histos(accompanying_boson + "_" + event_flavour + "_event_Jet", 
                         Jet_mass->At(jet_Idx), 
                         Jet_pt->At(jet_Idx), 
                         Jet_eta->At(jet_Idx), 
                         Jet_phi ->At(jet_Idx));
    double btagDeep_CvsB = DeepCSV_CvsB(Jet_btagDeepC->At(jet_Idx), Jet_btagDeepB->At(jet_Idx));
    double btagDeep_CvsL = DeepCSV_CvsL(Jet_btagDeepC->At(jet_Idx), Jet_btagDeepB->At(jet_Idx));
    double btagDeepFlav_CvsB = DeepFlav_CvsB(Jet_btagDeepFlavC->At(jet_Idx), Jet_btagDeepFlavB->At(jet_Idx));
    double btagDeepFlav_CvsL = DeepFlav_CvsL(Jet_btagDeepFlavC->At(jet_Idx), Jet_btagDeepFlavB->At(jet_Idx));

    bool DeepCSV_tight_b_tag = Jet_btagDeepB->At(jet_Idx) > 0.7527;
    bool DeepFlav_tight_b_tag = Jet_btagDeepFlavB->At(jet_Idx) > 0.7246;
    bool DeepCSV_tight_c_tag = btagDeep_CvsL > 0.66 || btagDeep_CvsB > 0.10;
    bool DeepFlav_tight_c_tag = btagDeepFlav_CvsL > 0.48 || btagDeepFlav_CvsB > 0.05;

    std::vector<bool> vec_tag_flav_bool = {DeepCSV_tight_b_tag, DeepCSV_tight_c_tag, DeepFlav_tight_b_tag, DeepFlav_tight_c_tag};
    std::vector<std::string> vec_tag_flav_string = {"DeepCSV_tag_b", "DeepCSV_tag_c", "DeepFlav_tag_b", "DeepFlav_tag_c"};

    for(size_t tag_Idx = 0; tag_Idx < vec_tag_flav_bool.size(); ++tag_Idx) {
      if(vec_tag_flav_bool[tag_Idx]) {
        fill_mass_kin_histos(accompanying_boson + "_" + event_flavour + "_event_Jet_" + vec_tag_flav_string[tag_Idx], 
                             Jet_mass->At(jet_Idx), 
                             Jet_pt->At(jet_Idx), 
                             Jet_eta->At(jet_Idx), 
                             Jet_phi->At(jet_Idx));
      }
    }
    if(is_MC_analysis) {
      bool is_true_c = Jet_hadronFlavour->At(jet_Idx) == 4;
      bool is_true_b = Jet_hadronFlavour->At(jet_Idx) == 5;
      bool is_true_otherFlav = Jet_hadronFlavour->At(jet_Idx) == 0;

      double btagDeep_CvsB = DeepCSV_CvsB(Jet_btagDeepC->At(jet_Idx), Jet_btagDeepB->At(jet_Idx));
      double btagDeep_CvsL = DeepCSV_CvsL(Jet_btagDeepC->At(jet_Idx), Jet_btagDeepB->At(jet_Idx));
      double btagDeepFlav_CvsB = DeepFlav_CvsB(Jet_btagDeepFlavC->At(jet_Idx), Jet_btagDeepFlavB->At(jet_Idx));
      double btagDeepFlav_CvsL = DeepFlav_CvsL(Jet_btagDeepFlavC->At(jet_Idx), Jet_btagDeepFlavB->At(jet_Idx));

      std::vector<bool> vec_true_flav_bool = {is_true_b, is_true_c, is_true_otherFlav};
      std::vector<std::string> vec_true_flav_string = {"true_b", "true_c", "true_otherFlav"};
      for(size_t truth_Idx = 0; truth_Idx < vec_true_flav_bool.size(); ++truth_Idx) {
        if(vec_true_flav_bool[truth_Idx]) {
          H1(accompanying_boson + "_" + event_flavour + "_event_Jet_" + vec_true_flav_string[truth_Idx] + "_CvsB")     ->Fill(btagDeep_CvsB);
          H1(accompanying_boson + "_" + event_flavour + "_event_Jet_" + vec_true_flav_string[truth_Idx] + "_CvsL")     ->Fill(btagDeep_CvsL);
          H2(accompanying_boson + "_" + event_flavour + "_event_Jet_" + vec_true_flav_string[truth_Idx] + "_CvsL_CvsB")->Fill(btagDeep_CvsL, btagDeep_CvsB);
          H2(accompanying_boson + "_" + event_flavour + "_event_Jet_" + vec_true_flav_string[truth_Idx] + "_CvsL_CvsB")->Fill(btagDeepFlav_CvsL, btagDeepFlav_CvsB);
          fill_mass_kin_histos(accompanying_boson + "_" + event_flavour + "_event_Jet_" + vec_true_flav_string[truth_Idx], 
                               Jet_mass->At(jet_Idx), 
                               Jet_pt->At(jet_Idx), 
                               Jet_eta->At(jet_Idx), 
                               Jet_phi->At(jet_Idx));
          for(size_t tag_Idx = 0; tag_Idx < vec_tag_flav_bool.size(); ++tag_Idx) {
            if(vec_tag_flav_bool[tag_Idx]) {
              fill_mass_kin_histos(accompanying_boson + "_" + event_flavour + "_event_Jet_" + vec_true_flav_string[truth_Idx] + "_" + vec_tag_flav_string[tag_Idx], 
                                   Jet_mass->At(jet_Idx), 
                                   Jet_pt->At(jet_Idx), 
                                   Jet_eta->At(jet_Idx), 
                                   Jet_phi->At(jet_Idx));
            }
          }
        }
      }
    }
  }
}
void AnalysisDriverTest01::MC_Jet_analysis(std::string accompanying_boson,
                                           std::vector<size_t> Jet_indices,
                                           size_t leading_signal_muon_Idx,
                                           size_t sub_leading_signal_muon_Idx,
                                           const float jet_pt_cut,
                                           const float jet_eta_cut,
                                           const float deltaR_cut) { 
  //std::ostringstream oss;
  std::string event_flavour = GenJetFlavour();
  //if(event_flavour != "light") oss << event_flavour << std::endl;
  std::vector<size_t> Good_Jets = Jet_cut_flow(accompanying_boson,
                                               event_flavour, 
                                               Jet_indices,
                                               leading_signal_muon_Idx,
                                               sub_leading_signal_muon_Idx,
                                               jet_pt_cut,
                                               jet_eta_cut,
                                               deltaR_cut); 

  auto const* Jet_hadronFlavour (array_ptr<int>("Jet_hadronFlavour",true));
  for(const auto& jet_Idx: Jet_indices) {
    //oss << "jets " << jet_Idx << " ";
    H1(accompanying_boson + "_" + event_flavour + "_event_Jet_hadronFlavour_before_cuts")->Fill(Jet_hadronFlavour->At(jet_Idx));
  }
  //oss << "\t";
  for(const auto& jet_Idx: Good_Jets) {
    //oss << "good jets" << jet_Idx << " ";
    H1(accompanying_boson + "_" + event_flavour + "_event_Jet_hadronFlavour_after_cuts")->Fill(Jet_hadronFlavour->At(jet_Idx));
  }
  Fill_Jet_histograms(true, 
                      accompanying_boson,
                      event_flavour, 
                      Good_Jets);
  //oss << std::endl;
  //std::cout << oss.str();
}
void AnalysisDriverTest01::Data_Jet_analysis(std::string accompanying_boson,
                                             std::vector<size_t> Jet_indices,
                                             size_t leading_signal_muon_Idx,
                                             size_t sub_leading_signal_muon_Idx,
                                             const float jet_pt_cut,
                                             const float jet_eta_cut,
                                             const float deltaR_cut) { 
  std::string event_flavour = "Data";
  std::vector<size_t> Good_Jets = Jet_cut_flow(accompanying_boson,
                                               event_flavour, 
                                               Jet_indices,
                                               leading_signal_muon_Idx,
                                               sub_leading_signal_muon_Idx,
                                               jet_pt_cut,
                                               jet_eta_cut,
                                               deltaR_cut); 

  Fill_Jet_histograms(false, 
                      accompanying_boson,
                      event_flavour, 
                      Good_Jets);
}

void AnalysisDriverTest01::paper_analysis(const bool  is_MC_analysis,
                                          const float muon_iso_tightness, // 0.25 in the paper and 0.15 in the analysis notes
                                          const float muon_pt_leading, 
                                          const float muon_pt_subleading, 
                                          const float muon_eta_cut, // default 2.4
                                          const float muon_Z_margin, 
                                          const float elec_iso_tightness, // not described in paper
                                          const float elec_pt_leading, 
                                          const float elec_pt_subleading, 
                                          const float elec_eta_cut, // default 2.4
                                          const float elec_Z_margin,
                                          const float jet_pt_cut,
                                          const float jet_eta_cut,
                                          const float deltaR_cut) {
  std::ostringstream oss;





/*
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
  // 1         | HLT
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

  // ----- select events that have at least one leading pt muon ----- //
  for(size_t muonIdx = 0; muonIdx < vec_muon_level6.size(); ++muonIdx) {
    double const Muonpt = (muon_pt->At(muonIdx));
    if(abs(Muonpt) > muon_pt_leading) {
      vec_muon_level7 = vec_muon_level6;
      break;
    }
  }
  // ----- chose the two largest pt muons with opposite charge ----- //
  // 1) dont do anything if less than 2 muons are left after previous cuts
  // 2) create a temporary vector, containing pairs of the ntuple index and the corresponding pt
  // 3) sort these pairs with respect to their pt
  // 4) the first entry is the largest pt muon
  //
  // find the second largest muon with opposite charge to the largest
  // 5) iterate through the pt sorted vector
  // 6) compare the charge
  // 7) the first that is found has the second largest pt
  //
  // 8) sanity check if the largest and second largest pt muons are the same or not
  // 9) store both in the vector for this cut flow level
  if(vec_muon_level7.size() > 1) { // 1)
    std::vector<std::vector<double>> tmp_vec_muon_level7; // 2)
    for(size_t i = 0; i < vec_muon_level7.size(); ++i) {
      double tmp_muon_Idx = vec_muon_level7.at(i);
      double tmp_muon_pt = muon_pt->At(vec_muon_level7.at(i));
      std::vector tmp_vec {tmp_muon_Idx, tmp_muon_pt};
      tmp_vec_muon_level7.push_back(tmp_vec);
    }
    std::sort(tmp_vec_muon_level7.begin(), // 3)
              tmp_vec_muon_level7.end(), 
              [](std::vector<double> a, std::vector<double> b) {return (a[1] > b[1]);});
    int largest_pt_Idx = tmp_vec_muon_level7[0][0]; // 4)
    int second_largest_pt_Idx = -1;
    for(size_t muon2 = 1; muon2 < vec_muon_level7.size(); ++muon2) { // 5)
      size_t Muon2Idx = tmp_vec_muon_level7[muon2][0];
      double const Muon2charge =       (muon_charge->At(Muon2Idx));
      double const largest_pt_charge = (muon_charge->At(largest_pt_Idx));
      if(largest_pt_charge == Muon2charge) continue; // 6)
      second_largest_pt_Idx = tmp_vec_muon_level7[muon2][0]; // 7)
      break;
    }
    if(second_largest_pt_Idx != -1) { // 8)
      vec_muon_level8.push_back(largest_pt_Idx); // 9)
      vec_muon_level8.push_back(second_largest_pt_Idx);
    }
  }

  // ----- fill muon cut flow histograms ----- //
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
*/
/*
  // ----- electron cut flow ----- //
  // level     | cut
  // ----------|-------------
  // 0         | no cuts
  // 1         | HLT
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
*/


/*
  if( (!(di_nMuon == 2) || di_HLT_Muon == false) && (!(di_nElec == 2) || di_HLT_Elec == false) ) { // skip this event if no muon or electron pair exists and check the high level triggers
  } else {
    //oss << "\033[32m" << " ----- possible candidates in this event ----- " << "\033[0m" << std::endl;


    // ----- muon channel ----- //
    if( di_nMuon == 2 ) {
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
              //oss << "filling muon histograms" << std::endl;
              fill_kin_histos("Muon_channel_lepton1", Muon1pt, Muon1eta, Muon1phi);
              fill_kin_histos("Muon_channel_lepton2", Muon2pt, Muon2eta, Muon2phi);
              if(Muon1charge > 0) {
                fill_kin_histos("Muon_channel_lepton_plus", Muon1pt, Muon1eta, Muon1phi);
              }else if(Muon1charge < 0) {
                fill_kin_histos("Muon_channel_lepton_minus", Muon1pt, Muon1eta, Muon1phi);
              }

              if(Muon2charge > 0) {
                fill_kin_histos("Muon_channel_lepton_plus", Muon2pt, Muon2eta, Muon2phi);
              }else if(Muon2charge < 0) {
                fill_kin_histos("Muon_channel_lepton_minus", Muon2pt, Muon2eta, Muon2phi);
              }

              H1("Muon_channel_Z_mass")     ->Fill(muon_pair_p4.M());
              fill_kin_histos("Muon_channel_Z", muon_pair_p4.Pt(), muon_pair_p4.Eta(), muon_pair_p4.Phi());
              //oss << "muon histograms filled" << std::endl;
            }
          }
        }
      }
    }



    // ----- electron channel ----- //
    if( di_nElec == 2 ) {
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
              //oss << "filling electron histograms" << std::endl;
              fill_kin_histos("Electron_channel_lepton1", Elec1pt, Elec1eta, Elec1phi);
              fill_kin_histos("Electron_channel_lepton2", Elec2pt, Elec2eta, Elec2phi);

              if(Elec1charge > 0) {
                fill_kin_histos("Electron_channel_lepton_plus", Elec1pt, Elec1eta, Elec1phi);
              }else if(Elec1charge < 0) {
                fill_kin_histos("Electron_channel_lepton_minus", Elec1pt, Elec1eta, Elec1phi);
              }

              if(Elec2charge > 0) {
                fill_kin_histos("Electron_channel_lepton_plus", Elec2pt, Elec2eta, Elec2phi);
              }else if(Elec2charge < 0) {
                fill_kin_histos("Electron_channel_lepton_minus", Elec2pt, Elec2eta, Elec2phi);
              }

              H1("Electron_channel_Z_mass")     ->Fill(elec_pair_p4.M());
              fill_kin_histos("Electron_channel_Z", elec_pair_p4.Pt(), elec_pair_p4.Eta(), elec_pair_p4.Phi());
              //oss << "electron histograms filled" << std::endl;
            }
          }
        }
      }
    }
    //oss << "\033[32m" << " ----- possible candidates in this event examined ----- " << "\033[0m" << std::endl;
  }
*/

  // ----- Muon selection for Z boson ----- //
  auto const nMuon(*value_ptr<uint>("nMuon", true));
  std::vector<size_t> Muon_indices; 
  for(size_t i = 0; i < nMuon; ++i) {
    Muon_indices.push_back(i);
  }

  std::vector<size_t> Good_muon_pair = Muon_cut_flow(Muon_indices,
                                                     muon_iso_tightness,
                                                     muon_pt_leading, 
                                                     muon_pt_subleading, 
                                                     muon_eta_cut);
  std::vector<size_t> Good_muon_pair_alt = Muon_cut_flow_alt(Muon_indices,
                                                             muon_iso_tightness,
                                                             muon_pt_leading, 
                                                             muon_pt_subleading, 
                                                             muon_eta_cut);
  std::vector<size_t> Z_muon_pair;
  if(Good_muon_pair_alt.size() == 2) {
    std::string event_flavour;
    if(is_MC_analysis == true) event_flavour = GenJetFlavour();
    else event_flavour = "Data";
    Z_muon_pair = Cut_muon_Z_mass_window(Good_muon_pair_alt, muon_Z_margin);
    if(Z_muon_pair.size() == 2) {
      Fill_muon_histograms(event_flavour, Z_muon_pair[0], Z_muon_pair[1], muon_Z_margin);
    }
  }
  // ----- Jet selection ----- //
  // requirements: 
  //   + pass loose JetID
  //   + pass loose Jet pile-up ID
  //   + pt > 30GeV
  //   + |eta| < 2.4
  //   + distance parameter R = 0.4 for anti k 
  // dismissed if:
  //   - overlap in cone dR = 0.4 with:
  //     * signal muon
  //     * [muon (pt>15GeV, |eta|<2.4, pass ID)] this is temporarily not checked
  // cuts:
  //   CvsL > 0.59
  //   CvsB > 0.05
  // tight c-tag
  //

  // ----- NOTES ------ //
  //
  // For 2016 samples:
  //     jetId==1 means: pass loose ID, fail tight, fail tightLepVeto
  //     jetId==3 means: pass loose and tight ID, fail tightLepVeto
  //     jetId==7 means: pass loose, tight, tightLepVeto ID.
  // For 2017 and 2018 samples:
  //     jetId==2 means: pass tight ID, fail tightLepVeto
  //     jetId==6 means: pass tight and tightLepVeto ID.
  
  // Jet_puId is a PU JetID flag corresponding to the different working points. PU JetID should be applied only to AK4 CHS jets with pt < 50 GeV. In this case: the flag represents passlooseID*4+passmediumID*2+passtightID*1. Then,
  
  // puId==0 means 000: fail all PU ID;
  // puId==4 means 100: pass loose ID, fail medium, fail tight;
  // puId==6 means 110: pass loose and medium ID, fail tight;
  // puId==7 means 111: pass loose, medium, tight ID
  // ----- End NOTES -----//

  // ----- Combine jets with Z event selection ----- //
  if(Z_muon_pair.size() == 2) {
    size_t leading_signal_muon_Idx  = Z_muon_pair[0];
    size_t sub_leading_signal_muon_Idx  = Z_muon_pair[1];

    auto const nJet(*value_ptr<uint>("nJet", true));
    std::vector<size_t> Jet_indices; 
    for(size_t i = 0; i < nJet; ++i) {
      Jet_indices.push_back(i);
    }

    if(is_MC_analysis) {
      //oss << "start MC analysis" << std::endl;
      MC_Jet_analysis("Z",
                      Jet_indices,
                      leading_signal_muon_Idx,
                      sub_leading_signal_muon_Idx,
                      jet_pt_cut,
                      jet_eta_cut,
                      deltaR_cut); 

    } else {
      //oss << "start Data analysis" << std::endl;
      Data_Jet_analysis("Z",
                        Jet_indices,
                        leading_signal_muon_Idx,
                        sub_leading_signal_muon_Idx,
                        jet_pt_cut,
                        jet_eta_cut,
                        deltaR_cut); 
    }
  }

/*
  auto const  nJet        (*value_ptr<uint>("nJet"         , true));

  auto const* Jet_Id      (array_ptr<int>  ("Jet_jetId"    , true));
  auto const* Jet_puId    (array_ptr<int>  ("Jet_puId"     , true));
  //auto const* Jet_puIdDisc(array_ptr<int>  ("Jet_puIdDisc" , true));

  auto const* Jet_mass    (array_ptr<float>("Jet_mass"     , true)); 
  auto const* Jet_pt      (array_ptr<float>("Jet_pt"       , true)); 
  auto const* Jet_eta     (array_ptr<float>("Jet_eta"      , true)); 
  auto const* Jet_phi     (array_ptr<float>("Jet_phi"      , true)); 

  auto const* Jet_btagDeepB     (array_ptr<float>("Jet_btagDeepB"     , true)); 
  auto const* Jet_btagDeepC     (array_ptr<float>("Jet_btagDeepC"     , true)); 
  auto const* Jet_btagDeepFlavB (array_ptr<float>("Jet_btagDeepFlavB" , true)); 
  auto const* Jet_btagDeepFlavC (array_ptr<float>("Jet_btagDeepFlavC" , true)); 
  auto const* Jet_hadronFlavour (array_ptr<int>("Jet_hadronFlavour",true));

  size_t leading_signal_muon_Idx;
  size_t sub_leading_signal_muon_Idx;
  // ----- Combine jets with Z event selection ----- //
  if(vec_muon_level8.size() > 0) {
    leading_signal_muon_Idx  = vec_muon_level8[0];
    sub_leading_signal_muon_Idx  = vec_muon_level8[1];
 
    // ----- Jet discriminators ----- //
    for( size_t jet_Idx = 0; jet_Idx < nJet; ++jet_Idx) {
      double btagDeep_CvsB = DeepCSV_CvsB(Jet_btagDeepC->At(jet_Idx), Jet_btagDeepB->At(jet_Idx));
      double btagDeep_CvsL = DeepCSV_CvsL(Jet_btagDeepC->At(jet_Idx), Jet_btagDeepB->At(jet_Idx));
      double btagDeepFlav_CvsB = DeepFlav_CvsB(Jet_btagDeepFlavC->At(jet_Idx), Jet_btagDeepFlavB->At(jet_Idx));
      double btagDeepFlav_CvsL = DeepFlav_CvsL(Jet_btagDeepFlavC->At(jet_Idx), Jet_btagDeepFlavB->At(jet_Idx));
      double jet_pt = Jet_pt->At(jet_Idx);

      H1("Z_Jet_btagDeepCSV_CvsB")      ->Fill(btagDeep_CvsB);
      H1("Z_Jet_btagDeepCSV_CvsL")      ->Fill(btagDeep_CvsL);
      H1("Z_Jet_btagDeepFlav_CvsB")     ->Fill(btagDeepFlav_CvsB);
      H1("Z_Jet_btagDeepFlav_CvsL")     ->Fill(btagDeepFlav_CvsL);

      H2("Z_Jet_btagDeepCSV_CvsL_CvsB") ->Fill(btagDeep_CvsL, btagDeep_CvsB);
      H2("Z_Jet_btagDeepFlav_CvsL_CvsB")->Fill(btagDeepFlav_CvsL, btagDeepFlav_CvsB);
      
      H2("Z_Jet_btagDeepCSV_CvsB_pt")   ->Fill(btagDeep_CvsB, jet_pt);
      H2("Z_Jet_btagDeepCSV_CvsL_pt")   ->Fill(btagDeep_CvsL, jet_pt);
      H2("Z_Jet_btagDeepFlav_CvsB_pt")  ->Fill(btagDeepFlav_CvsB, jet_pt);
      H2("Z_Jet_btagDeepFlav_CvsL_pt")  ->Fill(btagDeepFlav_CvsL, jet_pt);
    }
    // ----- End Jet discriminators ----- //  
    // ----- Jet cut flow ----- //
    std::vector<size_t> vec_jet_passed_0_cuts;
    std::vector<size_t> vec_jet_passed_1_cuts;
    std::vector<size_t> vec_jet_passed_2_cuts;
    std::vector<size_t> vec_jet_passed_3_cuts;
    std::vector<size_t> vec_jet_passed_4_cuts;
    std::vector<size_t> vec_jet_passed_5_cuts;
    for( size_t jet_Idx = 0; jet_Idx < nJet; ++jet_Idx) {
      if(is_MC_analysis) H1("Z_Jet_hadronFlavour_before_cuts")->Fill(Jet_hadronFlavour->At(jet_Idx));
      int    jet_Id      = Jet_Id      ->At(jet_Idx);
      int    jet_puId    = Jet_puId    ->At(jet_Idx);
      //int    jet_puIdDisc= Jet_puIdDisc->At(jet_Idx);
  
      //double jet_mass    = Jet_mass    ->At(jet_Idx);
      double jet_pt      = Jet_pt      ->At(jet_Idx);
      double jet_eta     = Jet_eta     ->At(jet_Idx);
      double jet_phi     = Jet_phi     ->At(jet_Idx);
  
      bool pass_loose_Id = jet_Id != 0;
      bool pass_loose_puId = jet_puId != 0;
  
      bool pass_jet_eta_cut = abs(jet_eta) < jet_eta_cut;
      bool pass_jet_pt_cut  = jet_pt > (jet_pt_cut - 15.); // just temporary shifting the cut from 30 to 15
  
      bool intersec_signal_muon = false;
      if(vec_muon_level8.size() > 0) {
        float const leading_signal_muon_eta = (muon_eta->At(leading_signal_muon_Idx));
        float const sub_leading_signal_muon_eta = (muon_eta->At(sub_leading_signal_muon_Idx));    
        float const leading_signal_muon_phi = (muon_phi->At(leading_signal_muon_Idx));
        float const sub_leading_signal_muon_phi = (muon_phi->At(sub_leading_signal_muon_Idx));    
        float const leading_deltaR = utils::deltaR2(jet_eta, jet_phi, leading_signal_muon_eta, leading_signal_muon_phi);
        float const sub_leading_deltaR = utils::deltaR2(jet_eta, jet_phi, sub_leading_signal_muon_eta, sub_leading_signal_muon_phi);
        if(leading_deltaR < deltaR_cut || sub_leading_deltaR < deltaR_cut) {
          intersec_signal_muon = true;
        } else {
          intersec_signal_muon = false;
        }
      }
*//*
      // common_muon (pt>15GeV, |eta|<2.4, pass ID)
      bool intersec_common_muon = false;
      if(vec_muon_level2.size() > 0) {
        for(const auto& common_muon_Idx: vec_muon_level2) {
          float const common_muon_eta = muon_eta->At(common_muon_Idx);
          float const common_muon_phi = muon_phi->At(common_muon_Idx);
          float const common_muon_pt = muon_pt->At(common_muon_Idx);
          float const common_muon_deltaR = utils::deltaR2(jet_eta, jet_phi, common_muon_eta, common_muon_phi);
          if(abs(common_muon_eta) < 2.4 && common_muon_pt > 15.) {
            if(common_muon_deltaR < deltaR_cut){
              intersec_common_muon = true;
              break;
            } else {
              intersec_common_muon = false;
            }
          } else {
            intersec_common_muon = false;
          }
        } 
      }
*//*      
      bool intersec_muons = intersec_signal_muon *//*|| intersec_common_muon*//*;
  
      bool passed_1_cuts = pass_loose_Id;
      bool passed_2_cuts = passed_1_cuts && pass_loose_puId;
      bool passed_3_cuts = passed_2_cuts && pass_jet_eta_cut;
      bool passed_4_cuts = passed_3_cuts && pass_jet_pt_cut;
      bool passed_5_cuts = passed_4_cuts && !intersec_muons;
  
      vec_jet_passed_0_cuts.push_back(jet_Idx);
      if(passed_1_cuts) vec_jet_passed_1_cuts.push_back(jet_Idx);
      if(passed_2_cuts) vec_jet_passed_2_cuts.push_back(jet_Idx);
      if(passed_3_cuts) vec_jet_passed_3_cuts.push_back(jet_Idx);
      if(passed_4_cuts) vec_jet_passed_4_cuts.push_back(jet_Idx);
      if(passed_5_cuts) vec_jet_passed_5_cuts.push_back(jet_Idx);
      
    }
    H1("Amount_of_Z_Jets_after_no_cut")         ->Fill(vec_jet_passed_0_cuts.size());
    H1("Amount_of_Z_Jets_after_loose_Id_cut")   ->Fill(vec_jet_passed_1_cuts.size());
    H1("Amount_of_Z_Jets_after_loose_puId_cut") ->Fill(vec_jet_passed_2_cuts.size());
    H1("Amount_of_Z_Jets_after_eta_cut")        ->Fill(vec_jet_passed_3_cuts.size());
    H1("Amount_of_Z_Jets_after_pt_cut")         ->Fill(vec_jet_passed_4_cuts.size());
    H1("Amount_of_Z_Jets_after_deltaRmuon_cut") ->Fill(vec_jet_passed_5_cuts.size());
    // ----- End jet cut flow ----- //
    // ----- Fill jet histograms ----- //
    std::vector<size_t> vec_jet_passed_last_cut = vec_jet_passed_5_cuts;
    for( const auto& jet_Idx: vec_jet_passed_last_cut) {
      H1("Z_Jet_mass")->Fill(Jet_mass->At(jet_Idx));
      fill_kin_histos("Z_Jet", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi ->At(jet_Idx));
      if(is_MC_analysis) H1("Z_Jet_hadronFlavour_after_cuts")->Fill(Jet_hadronFlavour->At(jet_Idx));
      double btagDeep_CvsB = DeepCSV_CvsB(Jet_btagDeepC->At(jet_Idx), Jet_btagDeepB->At(jet_Idx));
      double btagDeep_CvsL = DeepCSV_CvsL(Jet_btagDeepC->At(jet_Idx), Jet_btagDeepB->At(jet_Idx));
      double btagDeepFlav_CvsB = DeepFlav_CvsB(Jet_btagDeepFlavC->At(jet_Idx), Jet_btagDeepFlavB->At(jet_Idx));
      double btagDeepFlav_CvsL = DeepFlav_CvsL(Jet_btagDeepFlavC->At(jet_Idx), Jet_btagDeepFlavB->At(jet_Idx));

      bool DeepCSV_tight_b_tag = Jet_btagDeepB->At(jet_Idx) > 0.7527;
      bool DeepFlav_tight_b_tag = Jet_btagDeepFlavB->At(jet_Idx) > 0.7246;
      bool DeepCSV_tight_c_tag = btagDeep_CvsL > 0.66 || btagDeep_CvsB > 0.10;
      bool DeepFlav_tight_c_tag = btagDeepFlav_CvsL > 0.48 || btagDeepFlav_CvsB > 0.05;

      if(DeepCSV_tight_c_tag) {
        H1("Z_Jet_DeepCSV_tight_c_mass")->Fill(Jet_mass->At(jet_Idx));
        fill_kin_histos("Z_Jet_DeepCSV_tight_c", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi->At(jet_Idx));
      }
      if(DeepFlav_tight_c_tag) {
        H1("Z_Jet_DeepFlav_tight_c_mass")->Fill(Jet_mass->At(jet_Idx));
        fill_kin_histos("Z_Jet_DeepFlav_tight_c", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi->At(jet_Idx));
      }
      if(DeepCSV_tight_b_tag) {
        H1("Z_Jet_DeepCSV_tight_b_mass")->Fill(Jet_mass->At(jet_Idx));
        fill_kin_histos("Z_Jet_DeepCSV_tight_b", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi->At(jet_Idx));
      }
      if(DeepFlav_tight_b_tag) {
        H1("Z_Jet_DeepFlav_tight_b_mass")->Fill(Jet_mass->At(jet_Idx));
        fill_kin_histos("Z_Jet_DeepFlav_tight_b", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi->At(jet_Idx));
      }
      if(is_MC_analysis) {
        bool is_true_c = Jet_hadronFlavour->At(jet_Idx) == 4;
        bool is_true_b = Jet_hadronFlavour->At(jet_Idx) == 5;
        bool is_true_otherFlav = Jet_hadronFlavour->At(jet_Idx) == 0;

        double btagDeep_CvsB = DeepCSV_CvsB(Jet_btagDeepC->At(jet_Idx), Jet_btagDeepB->At(jet_Idx));
        double btagDeep_CvsL = DeepCSV_CvsL(Jet_btagDeepC->At(jet_Idx), Jet_btagDeepB->At(jet_Idx));
        double btagDeepFlav_CvsB = DeepFlav_CvsB(Jet_btagDeepFlavC->At(jet_Idx), Jet_btagDeepFlavB->At(jet_Idx));
        double btagDeepFlav_CvsL = DeepFlav_CvsL(Jet_btagDeepFlavC->At(jet_Idx), Jet_btagDeepFlavB->At(jet_Idx));

        if(is_true_c && !is_true_b) {
          H1("Z_Jet_btagDeepCSV_true_c_CvsB")      ->Fill(btagDeep_CvsB);
          H1("Z_Jet_btagDeepCSV_true_c_CvsL")      ->Fill(btagDeep_CvsL);
          H1("Z_Jet_btagDeepFlav_true_c_CvsB")     ->Fill(btagDeepFlav_CvsB);
          H1("Z_Jet_btagDeepFlav_true_c_CvsL")     ->Fill(btagDeepFlav_CvsL);
          H2("Z_Jet_btagDeepCSV_true_c_CvsL_CvsB") ->Fill(btagDeep_CvsL, btagDeep_CvsB);
          H2("Z_Jet_btagDeepFlav_true_c_CvsL_CvsB")->Fill(btagDeepFlav_CvsL, btagDeepFlav_CvsB);
          H1("Z_Jet_DeepCSV_true_c_mass")->Fill(Jet_mass->At(jet_Idx));
          fill_kin_histos("Z_Jet_DeepCSV_true_c", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi->At(jet_Idx));
          if(DeepCSV_tight_c_tag && !DeepCSV_tight_b_tag) {
            H1("Z_Jet_DeepCSV_tight_c_true_c_mass")->Fill(Jet_mass->At(jet_Idx));
            fill_kin_histos("Z_Jet_DeepCSV_tight_c_true_c", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi->At(jet_Idx));
          }
          if(DeepFlav_tight_c_tag && !DeepFlav_tight_b_tag) {
            H1("Z_Jet_DeepFlav_tight_c_true_c_mass")->Fill(Jet_mass->At(jet_Idx));
            fill_kin_histos("Z_Jet_DeepFlav_tight_c_true_c", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi->At(jet_Idx));
          }
          if(DeepCSV_tight_b_tag) {
            H1("Z_Jet_DeepCSV_tight_b_true_c_mass")->Fill(Jet_mass->At(jet_Idx));
            fill_kin_histos("Z_Jet_DeepCSV_tight_b_true_c", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi->At(jet_Idx));
          }
          if(DeepFlav_tight_b_tag) {
            H1("Z_Jet_DeepFlav_tight_b_true_c_mass")->Fill(Jet_mass->At(jet_Idx));
            fill_kin_histos("Z_Jet_DeepFlav_tight_b_true_c", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi->At(jet_Idx));
          }
        }
        if(is_true_b) {
          H1("Z_Jet_btagDeepCSV_true_b_CvsB")      ->Fill(btagDeep_CvsB);
          H1("Z_Jet_btagDeepCSV_true_b_CvsL")      ->Fill(btagDeep_CvsL);
          H1("Z_Jet_btagDeepFlav_true_b_CvsB")     ->Fill(btagDeepFlav_CvsB);
          H1("Z_Jet_btagDeepFlav_true_b_CvsL")     ->Fill(btagDeepFlav_CvsL);
          H2("Z_Jet_btagDeepCSV_true_b_CvsL_CvsB") ->Fill(btagDeep_CvsL, btagDeep_CvsB);
          H2("Z_Jet_btagDeepFlav_true_b_CvsL_CvsB")->Fill(btagDeepFlav_CvsL, btagDeepFlav_CvsB);
          H1("Z_Jet_DeepCSV_true_b_mass")->Fill(Jet_mass->At(jet_Idx));
          fill_kin_histos("Z_Jet_DeepCSV_true_b", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi->At(jet_Idx));
          if(DeepCSV_tight_c_tag && !DeepCSV_tight_b_tag) {
            H1("Z_Jet_DeepCSV_tight_c_true_b_mass")->Fill(Jet_mass->At(jet_Idx));
            fill_kin_histos("Z_Jet_DeepCSV_tight_c_true_b", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi->At(jet_Idx));
          }
          if(DeepFlav_tight_c_tag && !DeepFlav_tight_b_tag) {
            H1("Z_Jet_DeepFlav_tight_c_true_b_mass")->Fill(Jet_mass->At(jet_Idx));
            fill_kin_histos("Z_Jet_DeepFlav_tight_c_true_b", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi->At(jet_Idx));
          }
          if(DeepCSV_tight_b_tag) {
            H1("Z_Jet_DeepCSV_tight_b_true_b_mass")->Fill(Jet_mass->At(jet_Idx));
            fill_kin_histos("Z_Jet_DeepCSV_tight_b_true_b", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi->At(jet_Idx));
          }
          if(DeepFlav_tight_b_tag) {
            H1("Z_Jet_DeepFlav_tight_b_true_b_mass")->Fill(Jet_mass->At(jet_Idx));
            fill_kin_histos("Z_Jet_DeepFlav_tight_b_true_b", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi->At(jet_Idx));
          }
        }
        if(is_true_otherFlav && !is_true_b && !is_true_c) {
          H1("Z_Jet_btagDeepCSV_true_otherFlav_CvsB")      ->Fill(btagDeep_CvsB);
          H1("Z_Jet_btagDeepCSV_true_otherFlav_CvsL")      ->Fill(btagDeep_CvsL);
          H1("Z_Jet_btagDeepFlav_true_otherFlav_CvsB")     ->Fill(btagDeepFlav_CvsB);
          H1("Z_Jet_btagDeepFlav_true_otherFlav_CvsL")     ->Fill(btagDeepFlav_CvsL);
          H2("Z_Jet_btagDeepCSV_true_otherFlav_CvsL_CvsB") ->Fill(btagDeep_CvsL, btagDeep_CvsB);
          H2("Z_Jet_btagDeepFlav_true_otherFlav_CvsL_CvsB")->Fill(btagDeepFlav_CvsL, btagDeepFlav_CvsB);
          H1("Z_Jet_DeepCSV_true_otherFlav_mass")->Fill(Jet_mass->At(jet_Idx));
          fill_kin_histos("Z_Jet_DeepCSV_true_otherFlav", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi->At(jet_Idx));
          if(DeepCSV_tight_c_tag && !DeepCSV_tight_b_tag) {
            H1("Z_Jet_DeepCSV_tight_c_true_otherFlav_mass")->Fill(Jet_mass->At(jet_Idx));
            fill_kin_histos("Z_Jet_DeepCSV_tight_c_true_otherFlav", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi->At(jet_Idx));
          }
          if(DeepFlav_tight_c_tag && !DeepFlav_tight_b_tag) {
            H1("Z_Jet_DeepFlav_tight_c_true_otherFlav_mass")->Fill(Jet_mass->At(jet_Idx));
            fill_kin_histos("Z_Jet_DeepFlav_tight_c_true_otherFlav", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi->At(jet_Idx));
          }
          if(DeepCSV_tight_b_tag) {
            H1("Z_Jet_DeepCSV_tight_b_true_otherFlav_mass")->Fill(Jet_mass->At(jet_Idx));
            fill_kin_histos("Z_Jet_DeepCSV_tight_b_true_otherFlav", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi->At(jet_Idx));
          }
          if(DeepFlav_tight_b_tag) {
            H1("Z_Jet_DeepFlav_tight_b_true_otherFlav_mass")->Fill(Jet_mass->At(jet_Idx));
            fill_kin_histos("Z_Jet_DeepFlav_tight_b_true_otherFlav", Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi->At(jet_Idx));
          }
        }
      }
    }
    // ----- End fill jet histograms ----- //
    // ----- End jet selection ----- //
  }
  // ----- End combine jets with Z event selection ----- //
*/
  std::cout << oss.str();
}
