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
//    for(int i = 0 ; i < 2; ++i) {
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
//      channel = "Electron";
//    }

    addTH1D(event_flavour + "_event_Marinos_Muon_selection", linspace(0, 9, 10));
    addTH1D(event_flavour + "_event_Muon_selection_comparison", linspace(0, 15, 16));
    addTH1D(event_flavour + "_event_Muon_selections_event_counter", linspace(0, 12, 13));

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
                 jet_pt_cut_ - 15., // temporary change from 30 to 15 GeV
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
  //auto const* muon_charge        (array_ptr<int>(  "Muon_charge",         true));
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
    bool has_iso_muon = std::abs(Muoniso) < muon_iso_tightness;
    if(!has_iso_muon) continue;
    vec_muon_level4.push_back(muonIdx);

    double const Muoneta = (muon_eta->At(muonIdx));
    bool has_eta_cut_muon = (std::abs(Muoneta) < muon_eta_cut);
    if(!has_eta_cut_muon) continue;
    vec_muon_level5.push_back(muonIdx);

    double const Muonpt = (muon_pt->At(muonIdx));
    bool has_pt_subleading_muon = (std::abs(Muonpt) > muon_pt_subleading);
    if(!has_pt_subleading_muon) continue;
    vec_muon_level6.push_back(muonIdx);
  }

  // ----- select events that have at least one leading pt muon ----- //
  for(const auto&  muonIdx : vec_muon_level6) {
    double const Muonpt = (muon_pt->At(muonIdx));
    if(std::abs(Muonpt) > muon_pt_leading) {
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
/*  if(vec_muon_level7.size() > 1) { // 1)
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
*/
//  if(vec_muon_level8 != Choose_a_muon_pair(vec_muon_level7)) std::cout << "not matching muon pair" << std::endl;
  vec_muon_level8 = Choose_a_muon_pair(vec_muon_level7);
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
  auto const HLT_Muon(*value_ptr<bool>("HLT_IsoMu24", true));
  auto const* muon_tightId       (array_ptr<bool>( "Muon_tightId",        true));
  auto const* muon_charge        (array_ptr<int>(  "Muon_charge",         true));
  auto const* muon_iso           (array_ptr<float>("Muon_pfRelIso04_all", true));
  auto const* muon_pt            (array_ptr<float>("Muon_pt",             true));
  auto const* muon_eta           (array_ptr<float>("Muon_eta",            true));

  if(muon_indices.size() == 2 && HLT_Muon == true) {
    size_t muon1Idx = muon_indices[0];
    size_t muon2Idx = muon_indices[1];

    bool   const Muon1tightId = (muon_tightId ->At(muon1Idx));
    int    const Muon1charge  = (muon_charge  ->At(muon1Idx));
    double const Muon1iso     = (muon_iso     ->At(muon1Idx));
    double const Muon1pt      = (muon_pt      ->At(muon1Idx));
    double const Muon1eta     = (muon_eta     ->At(muon1Idx));

    bool   const Muon2tightId = (muon_tightId ->At(muon2Idx));
    int    const Muon2charge  = (muon_charge  ->At(muon2Idx));
    double const Muon2iso     = (muon_iso     ->At(muon2Idx));
    double const Muon2pt      = (muon_pt      ->At(muon2Idx));
    double const Muon2eta     = (muon_eta     ->At(muon2Idx));

    bool has_opposite_charge = (Muon1charge + Muon2charge == 0);
    bool has_iso_muon1 = std::abs(Muon1iso) < muon_iso_tightness;
    bool has_iso_muon2 = std::abs(Muon2iso) < muon_iso_tightness;
    bool has_pt_leading_muon = (std::abs(Muon1pt) > muon_pt_leading) || (std::abs(Muon2pt) > muon_pt_leading); // only one needs to meet this requirement
    bool has_pt_subleading_muon = (std::abs(Muon1pt) > muon_pt_subleading) && (std::abs(Muon2pt) > muon_pt_subleading); // both need to meet this requirement
    bool has_eta_cut_muon = (std::abs(Muon1eta) < muon_eta_cut) && (std::abs(Muon2eta) < muon_eta_cut); // both with eta cut
    
    if( Muon1tightId && Muon2tightId && has_opposite_charge && has_iso_muon1 && has_iso_muon2 && has_pt_leading_muon && has_pt_subleading_muon && has_eta_cut_muon) { 
      output_vector.push_back(muon1Idx);
      output_vector.push_back(muon2Idx);
    }
  }  
  return output_vector;
}


std::vector<size_t> AnalysisDriverTest01::Marinos_Muon_cut_flow(std::string event_flavour,
                                                                std::vector<size_t> muon_indices,
                                                                const float muon_iso_tightness,
                                                                const float muon_pt_leading, 
                                                                const float muon_pt_subleading, 
                                                                const float muon_eta_cut){
  auto const HLT_Muon(*value_ptr<bool>("HLT_IsoMu24", true));
  auto const* muon_tightId       (array_ptr<bool>( "Muon_tightId",        true));
  auto const* muon_charge        (array_ptr<int>(  "Muon_charge",         true));
  auto const* muon_iso           (array_ptr<float>("Muon_pfRelIso04_all", true));
  auto const* muon_pt            (array_ptr<float>("Muon_pt",             true));
  auto const* muon_eta           (array_ptr<float>("Muon_eta",            true));

  std::vector<size_t> good_muons;
  std::vector<size_t> better_muons;
  for(const auto& muon_Idx: muon_indices) {
    bool pass_eta_cut = std::abs(muon_eta->At(muon_Idx)) < muon_eta_cut;
    bool pass_isolation = std::abs(muon_iso->At(muon_Idx)) < muon_iso_tightness;
    bool pass_subleading_pt_cut = std::abs(muon_pt->At(muon_Idx)) > muon_pt_subleading;
    bool pass_tightId = muon_tightId->At(muon_Idx);
    if(pass_eta_cut && pass_isolation && pass_subleading_pt_cut && pass_tightId) {
      good_muons.push_back(muon_Idx);
    }
  }
  int charge_sum = 0;
  bool has_leading_pt_muon = false;
  for(const auto& muon_Idx: good_muons) {
    charge_sum = charge_sum + muon_charge->At(muon_Idx);
    if(std::abs(muon_pt->At(muon_Idx)) > muon_pt_leading) {
      has_leading_pt_muon = true;
    }
  }
  if(HLT_Muon && has_leading_pt_muon && (std::abs(charge_sum) != good_muons.size())) {
    better_muons = good_muons;
  }
  H1(event_flavour + "_event_Marinos_Muon_selection")->Fill(better_muons.size());
  return better_muons;
}


std::vector<size_t> AnalysisDriverTest01::Choose_a_muon_pair(std::vector<size_t> input_muons) {
  auto const* muon_pt     (array_ptr<float>("Muon_pt",     true));
  auto const* muon_charge (array_ptr<int>(  "Muon_charge", true));
  std::vector<size_t> output_muon_pair;
  if(input_muons.size() > 1) {
      
    std::vector<std::vector<double>> tmp_muon_mapping;
    for(const auto& muon_Idx : input_muons) {
      double tmp_muon_Idx = muon_Idx;
      double tmp_muon_pt = muon_pt->At(muon_Idx);
      std::vector<double> tmp_vec {tmp_muon_Idx, tmp_muon_pt};
      tmp_muon_mapping.push_back(tmp_vec);
    }

    std::sort(tmp_muon_mapping.begin(),
              tmp_muon_mapping.end(), 
              [](std::vector<double> a, std::vector<double> b) {return (a[1] > b[1]);});
    int leading_Idx = tmp_muon_mapping[0][0]; // highest pt in first element
    int subleading_Idx = -1;

    for(size_t muon2 = 1; muon2 < input_muons.size(); ++muon2) {
      size_t Muon2Idx = tmp_muon_mapping[muon2][0];
      double const Muon2charge =       (muon_charge->At(Muon2Idx));
      double const leading_charge = (muon_charge->At(leading_Idx));
      if(leading_charge == Muon2charge) continue;
      subleading_Idx = Muon2Idx;
      break;
    }

    if(subleading_Idx != -1) {
      output_muon_pair.push_back(leading_Idx);
      output_muon_pair.push_back(subleading_Idx);
    }
  }
  return output_muon_pair;
}

void AnalysisDriverTest01::Muon_selection_comparison(std::string event_flavour,
                                                     std::vector<size_t> muon_indices,
                                                     const float muon_iso_tightness,
                                                     const float muon_pt_leading, 
                                                     const float muon_pt_subleading, 
                                                     const float muon_eta_cut){
  // N-2 muon selection: N
  // 2-2 muon selection: 2
  // Marino's muon selection: M
  //
  // feed only events with number of muons = 2
  // use the output of one selection and give it as input for the next
  // use the following permutations
  //
  // 2 N M
  // 2 M N
  // N 2 M
  // N M 2
  // M 2 N
  // M N 2
  //
  if(muon_indices.size() == 2) {
    std::vector<size_t> two = Muon_cut_flow_alt(muon_indices,
                                                muon_iso_tightness,
                                                muon_pt_leading, 
                                                muon_pt_subleading, 
                                                muon_eta_cut);
    std::vector<size_t> N = Muon_cut_flow(muon_indices,
                                          muon_iso_tightness,
                                          muon_pt_leading, 
                                          muon_pt_subleading, 
                                          muon_eta_cut);
    std::vector<size_t> M = Marinos_Muon_cut_flow(event_flavour,
                                                  muon_indices,
                                                  muon_iso_tightness,
                                                  muon_pt_leading, 
                                                  muon_pt_subleading, 
                                                  muon_eta_cut);
    
    std::vector<size_t> Ntwo = Muon_cut_flow_alt(N,
                                                 muon_iso_tightness,
                                                 muon_pt_leading, 
                                                 muon_pt_subleading, 
                                                 muon_eta_cut);
    std::vector<size_t> Mtwo = Muon_cut_flow_alt(M,
                                                 muon_iso_tightness,
                                                 muon_pt_leading, 
                                                 muon_pt_subleading, 
                                                 muon_eta_cut);
    std::vector<size_t> twoN = Muon_cut_flow(two,
                                             muon_iso_tightness,
                                             muon_pt_leading, 
                                             muon_pt_subleading, 
                                             muon_eta_cut);
    std::vector<size_t> MN = Muon_cut_flow(M,
                                           muon_iso_tightness,
                                           muon_pt_leading, 
                                           muon_pt_subleading, 
                                           muon_eta_cut);
    std::vector<size_t> twoM = Marinos_Muon_cut_flow(event_flavour,
                                                     two,
                                                     muon_iso_tightness,
                                                     muon_pt_leading, 
                                                     muon_pt_subleading, 
                                                     muon_eta_cut);
    std::vector<size_t> NM = Marinos_Muon_cut_flow(event_flavour,
                                                   N,
                                                   muon_iso_tightness,
                                                   muon_pt_leading, 
                                                   muon_pt_subleading, 
                                                   muon_eta_cut);

    std::vector<size_t> twoNM = Marinos_Muon_cut_flow(event_flavour,
                                                      twoN,
                                                      muon_iso_tightness,
                                                      muon_pt_leading, 
                                                      muon_pt_subleading, 
                                                      muon_eta_cut);
    std::vector<size_t> twoMN = Muon_cut_flow(twoM,
                                              muon_iso_tightness,
                                              muon_pt_leading, 
                                              muon_pt_subleading, 
                                              muon_eta_cut);
    std::vector<size_t> NtwoM = Marinos_Muon_cut_flow(event_flavour,
                                                      Ntwo,
                                                      muon_iso_tightness,
                                                      muon_pt_leading, 
                                                      muon_pt_subleading, 
                                                      muon_eta_cut);
    std::vector<size_t> NMtwo = Muon_cut_flow_alt(NM,
                                                  muon_iso_tightness,
                                                  muon_pt_leading, 
                                                  muon_pt_subleading, 
                                                  muon_eta_cut);
    std::vector<size_t> MtwoN = Muon_cut_flow(Mtwo,
                                              muon_iso_tightness,
                                              muon_pt_leading, 
                                              muon_pt_subleading, 
                                              muon_eta_cut);
    std::vector<size_t> MNtwo = Muon_cut_flow_alt(MN,
                                                  muon_iso_tightness,
                                                  muon_pt_leading, 
                                                  muon_pt_subleading, 
                                                  muon_eta_cut);
    H1(event_flavour + "_event_Muon_selection_comparison")->Fill("two",   two.size()/2);
    H1(event_flavour + "_event_Muon_selection_comparison")->Fill("N",     N.size()/2);
    H1(event_flavour + "_event_Muon_selection_comparison")->Fill("M",     M.size()/2);
    H1(event_flavour + "_event_Muon_selection_comparison")->Fill("twoN",  twoN.size()/2);
    H1(event_flavour + "_event_Muon_selection_comparison")->Fill("twoM",  twoM.size()/2);
    H1(event_flavour + "_event_Muon_selection_comparison")->Fill("Ntwo",  Ntwo.size()/2);
    H1(event_flavour + "_event_Muon_selection_comparison")->Fill("NM",    NM.size()/2);
    H1(event_flavour + "_event_Muon_selection_comparison")->Fill("Mtwo",  Mtwo.size()/2);
    H1(event_flavour + "_event_Muon_selection_comparison")->Fill("MN",    MN.size()/2);
    H1(event_flavour + "_event_Muon_selection_comparison")->Fill("twoNM", twoNM.size()/2);
    H1(event_flavour + "_event_Muon_selection_comparison")->Fill("twoMN", twoMN.size()/2);
    H1(event_flavour + "_event_Muon_selection_comparison")->Fill("NtwoM", NtwoM.size()/2);
    H1(event_flavour + "_event_Muon_selection_comparison")->Fill("NMtwo", NMtwo.size()/2);
    H1(event_flavour + "_event_Muon_selection_comparison")->Fill("MtwoN", MtwoN.size()/2);
    H1(event_flavour + "_event_Muon_selection_comparison")->Fill("MNtwo", MNtwo.size()/2);
  }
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
  std::cout << muon_pair_p4.M() << ", " << muon1p4.Pt() << ", " << muon2p4.Pt() << std::endl;
  if(std::abs(muon_pair_p4.M() - 91.) < muon_Z_margin) { // check if mass is within a margin arround Z-mass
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

  if( std::abs(muon_pair_p4.M() - 91.) < muon_Z_margin ) { // check if mass is within a margin arround Z-mass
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
    bool pass_jet_eta_cut = std::abs(jet_eta) < jet_eta_cut;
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


  // ----- Muon selection for Z boson ----- //
  auto const nMuon(*value_ptr<uint>("nMuon", true));
  std::vector<size_t> Muon_indices; 
  for(size_t i = 0; i < nMuon; ++i) {
    Muon_indices.push_back(i);
  }

  std::string event_flavour;
  if(is_MC_analysis == true) event_flavour = GenJetFlavour();
  else event_flavour = "Data";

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
  std::vector<size_t> Marinos_muons = Marinos_Muon_cut_flow(event_flavour,
                                                            Muon_indices,
                                                            muon_iso_tightness,
                                                            muon_pt_leading, 
                                                            muon_pt_subleading, 
                                                            muon_eta_cut);



  std::vector<size_t> Marinos_muon_pair1;
  if(Marinos_muons.size() == 2) Marinos_muon_pair1 = Marinos_muons;


  std::vector<size_t> Marinos_muon_pair2;
  Marinos_muon_pair2 = Choose_a_muon_pair(Marinos_muons);
/*  if(Marinos_muons.size() > 1) {
    std::vector<std::vector<double>> tmp_muon_mapping;

    for(const auto& tmp_muon_Idx : Marinos_muons) {
      double tmp_muon_pt = muon_pt->At(tmp_muon_Idx);
      std::vector tmp_vec {tmp_muon_Idx, tmp_muon_pt};
      tmp_muon_mapping.push_back(tmp_vec);
    }

    std::sort(tmp_muon_mapping.begin(),
              tmp_muon_mapping.end(), 
              [](std::vector<double> a, std::vector<double> b) {return (a[1] > b[1]);});
    int leading_Idx = tmp_muon_mapping[0][0]; // highest pt in first element
    int subleading_Idx = -1;

    for(size_t muon2 = 1; muon2 < Marinos_muons.size(); ++muon2) {
      size_t Muon2Idx = tmp_muon_mapping[muon2][0];
      double const Muon2charge =       (muon_charge->At(Muon2Idx));
      double const leading_charge = (muon_charge->At(leading_Idx));
      if(leading_charge == Muon2charge) continue;
      subleading_Idx = Muon2Idx;
      break;
    }

    if(subleading_Idx != -1) {
      Marinos_muon_pair2.push_back(leading_Idx);
      Marinos_muon_pair2.push_back(subleading_Idx);
    }
  }*/





// ----- Muon selection tests ----- //

  bool muon_selection_test = true;
  std::vector<size_t> ambiguous_muons;
  if(muon_selection_test) {
    Muon_selection_comparison(event_flavour,
                              Muon_indices,
                              muon_iso_tightness,
                              muon_pt_leading, 
                              muon_pt_subleading, 
                              muon_eta_cut);
    //if(Muon_indices.size() == 2) {
      if(Good_muon_pair != Marinos_muon_pair2) ambiguous_muons = Good_muon_pair;
    //}
    bool bin1 = Good_muon_pair.size() > 0;
    bool bin2 = Good_muon_pair_alt.size() > 0;
    bool bin3 = bin1 && bin2 && ((Good_muon_pair == Good_muon_pair_alt) || (Good_muon_pair[0] == Good_muon_pair_alt[1] && Good_muon_pair[1] == Good_muon_pair_alt[0]));
    bool bin4 = bin1 && bin2 && !((Good_muon_pair == Good_muon_pair_alt) || (Good_muon_pair[0] == Good_muon_pair_alt[1] && Good_muon_pair[1] == Good_muon_pair_alt[0]));
    bool bin5 = Good_muon_pair.size() > 0 && Good_muon_pair_alt.size() == 0;
    bool bin6 = Marinos_muon_pair1.size() > 0;
    bool bin7 = Marinos_muon_pair2.size() > 0;
    bool bin8 = bin1 && Good_muon_pair == Marinos_muon_pair1;
    bool bin9 = bin1 && Good_muon_pair == Marinos_muon_pair2;
    bool bin10 = Good_muon_pair != Marinos_muon_pair1;
    bool bin11 = Good_muon_pair != Marinos_muon_pair2;

    if(bin1) H1(event_flavour + "_event_Muon_selections_event_counter")->Fill(1);
    if(bin2) H1(event_flavour + "_event_Muon_selections_event_counter")->Fill(2);
    if(bin3) H1(event_flavour + "_event_Muon_selections_event_counter")->Fill(3);
    if(bin4) H1(event_flavour + "_event_Muon_selections_event_counter")->Fill(4);
    if(bin5) H1(event_flavour + "_event_Muon_selections_event_counter")->Fill(5);
    if(bin6) H1(event_flavour + "_event_Muon_selections_event_counter")->Fill(6);
    if(bin7) H1(event_flavour + "_event_Muon_selections_event_counter")->Fill(7);
    if(bin8) H1(event_flavour + "_event_Muon_selections_event_counter")->Fill(8);
    if(bin9) H1(event_flavour + "_event_Muon_selections_event_counter")->Fill(9);
    if(bin10) H1(event_flavour + "_event_Muon_selections_event_counter")->Fill(10);
    if(bin11) H1(event_flavour + "_event_Muon_selections_event_counter")->Fill(11);
  }

// ----- End Muon selection tests ----- //


  std::vector<size_t> Z_muon_pair;
  std::vector<size_t> muon_pair = ambiguous_muons;
  if(muon_selection_test) Z_muon_pair = muon_pair; 
  if(muon_pair.size() == 2) {
    Z_muon_pair = Cut_muon_Z_mass_window(muon_pair, muon_Z_margin);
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

  std::cout << oss.str();
}
