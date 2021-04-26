#include <XPlusCharmAnalysis/TestAnalysis/interface/AnalysisDriverTest01.h>
#include <XPlusCharmAnalysis/TestAnalysis/interface/Weights.h>
#include <XPlusCharmAnalysis/TestAnalysis/interface/Lepton_pair.h>
#include <XPlusCharmAnalysis/Core/interface/Utils.h>
#define _USE_MATH_DEFINES
#include <cmath>
#include <sstream>      // std::istringstream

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
  // ----- read the config file and set constants ----- //
  std::map<std::string, std::string> config_map = read_config();

  // ----- paper requirements ----- //
  std::istringstream(config_map["is_MC_analysis_"]) >> std::boolalpha >> is_MC_analysis_;
  std::istringstream(config_map["with_pileup_reweighting_"]) >> std::boolalpha >> with_pileup_reweighting_;
  muon_iso_tightness_ = std::stof(config_map["muon_iso_tightness_"]);
  muon_pt_leading_ = std::stof(config_map["muon_pt_leading_"]);
  muon_pt_subleading_ = std::stof(config_map["muon_pt_subleading_"]);
  muon_eta_ = std::stof(config_map["muon_eta_"]);
  muon_Z_margin_ = std::stof(config_map["muon_Z_margin_"]);
  elec_iso_tightness_ = std::stof(config_map["elec_iso_tightness_"]);
  elec_pt_leading_ = std::stof(config_map["elec_pt_leading_"]);
  elec_pt_subleading_ = std::stof(config_map["elec_pt_subleading_"]);
  elec_eta_ = std::stof(config_map["elec_eta_"]);
  elec_Z_margin_ = std::stof(config_map["elec_Z_margin_"]);
  least_jet_Id_ = std::stoi(config_map["least_jet_Id_"]); // https://twiki.cern.ch/twiki/bin/view/CMS/JetID
  least_jet_puId_ = std::stoi(config_map["least_jet_puId_"]); // 0=nothing, 4=loose, 6=medium, 7=tight
  jet_pt_cut_ = std::stof(config_map["jet_pt_cut_"]); // in Z+c papar at 30GeV
  jet_eta_cut_ = std::stof(config_map["jet_eta_cut_"]);
  deltaR_cut_ = std::stof(config_map["deltaR_cut_"]);
  genjet_pt_cut_ = std::stof(config_map["genjet_pt_cut_"]);
  genjet_eta_cut_ = std::stof(config_map["jet_eta_cut_"]);
  DeepCSV_b_tag_cut_       = std::stof(config_map["DeepCSV_b_tag_cut_"      ]);
  DeepCSV_CvsL_c_tag_cut_  = std::stof(config_map["DeepCSV_CvsL_c_tag_cut_" ]);
  DeepCSV_CvsB_c_tag_cut_  = std::stof(config_map["DeepCSV_CvsB_c_tag_cut_" ]);
  DeepFlav_b_tag_cut_      = std::stof(config_map["DeepFlav_b_tag_cut_"     ]);
  DeepFlav_CvsL_c_tag_cut_ = std::stof(config_map["DeepFlav_CvsL_c_tag_cut_"]);
  DeepFlav_CvsB_c_tag_cut_ = std::stof(config_map["DeepFlav_CvsB_c_tag_cut_"]);
      
  oss << "------ paper analysis requirements applied: ------" << std::endl;
  oss << "is_MC_analysis_          = " << std::boolalpha << is_MC_analysis_ << std::endl;
  oss << "with_pileup_reweighting_ = " << std::boolalpha << with_pileup_reweighting_ << std::endl;
  oss << "muon_iso_tightness_      = " << muon_iso_tightness_      << std::endl;
  oss << "muon_pt_leading_         = " << muon_pt_leading_         << std::endl;
  oss << "muon_pt_subleading_      = " << muon_pt_subleading_      << std::endl;
  oss << "muon_eta_                = " << muon_eta_                << std::endl;
  oss << "muon_Z_margin_           = " << muon_Z_margin_           << std::endl;
  oss << "elec_iso_tightness_      = " << elec_iso_tightness_      << std::endl;
  oss << "elec_pt_leading_         = " << elec_pt_leading_         << std::endl;
  oss << "elec_pt_subleading_      = " << elec_pt_subleading_      << std::endl;
  oss << "elec_eta_                = " << elec_eta_                << std::endl;
  oss << "elec_Z_margin_           = " << elec_Z_margin_           << std::endl;
  oss << "least_jet_Id_            = " << least_jet_Id_            << std::endl;
  oss << "least_jet_puId_          = " << least_jet_puId_          << std::endl;
  oss << "jet_pt_cut_              = " << jet_pt_cut_              << std::endl;
  oss << "jet_eta_cut_             = " << jet_eta_cut_             << std::endl;
  oss << "deltaR_cut_              = " << deltaR_cut_              << std::endl;
  oss << "genjet_pt_cut_           = " << genjet_pt_cut_           << std::endl;
  oss << "genjet_eta_cut_          = " << genjet_eta_cut_          << std::endl;
  oss << "DeepCSV_b_tag_cut_       = " << DeepCSV_b_tag_cut_       << std::endl; 
  oss << "DeepCSV_CvsL_c_tag_cut_  = " << DeepCSV_CvsL_c_tag_cut_  << std::endl; 
  oss << "DeepCSV_CvsB_c_tag_cut_  = " << DeepCSV_CvsB_c_tag_cut_  << std::endl; 
  oss << "DeepFlav_b_tag_cut_      = " << DeepFlav_b_tag_cut_      << std::endl; 
  oss << "DeepFlav_CvsL_c_tag_cut_ = " << DeepFlav_CvsL_c_tag_cut_ << std::endl; 
  oss << "DeepFlav_CvsB_c_tag_cut_ = " << DeepFlav_CvsB_c_tag_cut_ << std::endl; 
  oss << "--------------------------------------------------" << std::endl;

  
  // ----- Weights ------ //
  if(is_MC_analysis_){
    PUCalc_.reset(
      new PileupWeightCalculator(
       "pileup_hist_2016.root", "pileup", 
       "nTrueInt.root", "nTrueInt_hist",
        true, 
       "PileupWeight", false 
      )
    );
  }

  
  // ----- paper analysis histograms ----- //
  addTH1D("Pileup_nTrueInt", linspace(0, 100, 101));
  addTH1D("Pileup_nTrueInt_PUreweighted", linspace(0, 100, 101));
  addTH1D("Pileup_weight", linspace(0, 2, 101));
  std::vector<std::string> event_flavours = {"Data", "none", "b", "c", "cc", "light"};
  std::string accompanying_boson = "Z";
  for(const auto& event_flavour: event_flavours) {
    std::string channel = "Muon";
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

    addTH1D(event_flavour + "_event_Marinos_Muon_selection", linspace(0, 9, 10));
    addTH1D(event_flavour + "_event_Muon_pair_counter"     , linspace(0, 2, 3));

    addTH1D(accompanying_boson + "_" + event_flavour + "_event_PV_per_event", linspace(0, 121, 122));
    addTH1D(accompanying_boson + "_" + event_flavour + "_event_good_PV_per_event", linspace(0, 121, 122));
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
      addTH1D(histo_title + "_DeepCSV_CvsB", linspace(-1, 1, 201));
      addTH1D(histo_title + "_DeepCSV_CvsL", linspace(-1, 1, 201));
      addTH1D(histo_title + "_DeepFlav_CvsB", linspace(0, 1, 101));
      addTH1D(histo_title + "_DeepFlav_CvsL", linspace(0, 1, 101));
    }

    std::vector<std::string> list_2D_Jet_discriminators = {accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_b"        ,
                                                           accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_c"        ,
                                                           accompanying_boson +"_"+ event_flavour + "_event_Jet_" + "true_otherFlav"};
    for(const auto& histo_title: list_2D_Jet_discriminators) {
      addTH2D(histo_title + "_DeepCSV_CvsL_CvsB", linspace(0, 1, 101), linspace(0, 1, 101));
      addTH2D(histo_title + "_DeepFlav_CvsL_CvsB", linspace(0, 1, 101), linspace(0, 1, 101));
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


  TestTree_ = new TTree("Analyzed_Events", "Events after first analysis");
  TestTree_->Branch("B_event_flavour_", &B_event_flavour_, "B_event_flavour_/i");
  TestTree_->Branch("B_Z_x_",     &B_Z_x_,     "B_Z_x_/D");
  TestTree_->Branch("B_Z_y_",     &B_Z_y_,     "B_Z_y_/D");
  TestTree_->Branch("B_Z_z_",     &B_Z_z_,     "B_Z_z_/D");
  TestTree_->Branch("B_Z_phi_",   &B_Z_phi_,   "B_Z_phi_/D");
  TestTree_->Branch("B_Z_theta_", &B_Z_theta_, "B_Z_theta_/D");
  TestTree_->Branch("B_Z_eta_",   &B_Z_eta_,   "B_Z_eta_/D");
  TestTree_->Branch("B_Z_pt_",    &B_Z_pt_,    "B_Z_pt_/D");
  TestTree_->Branch("B_Z_mass_",  &B_Z_mass_,  "B_Z_mass_/D");
  TestTree_->Branch("B_nJet_",  &B_nJet_,  "B_nJet_/i");
  TestTree_->Branch("B_Jet_x_",     &B_Jet_x_,     "B_Jet_x_[20]/F");
  TestTree_->Branch("B_Jet_y_",     &B_Jet_y_,     "B_Jet_y_[20]/F");
  TestTree_->Branch("B_Jet_z_",     &B_Jet_z_,     "B_Jet_z_[20]/F");
  TestTree_->Branch("B_Jet_phi_",   &B_Jet_phi_,   "B_Jet_phi_[20]/F");
  TestTree_->Branch("B_Jet_theta_", &B_Jet_theta_, "B_Jet_theta_[20]/F");
  TestTree_->Branch("B_Jet_eta_",   &B_Jet_eta_,   "B_Jet_eta_[20]/F");
  TestTree_->Branch("B_Jet_pt_",    &B_Jet_pt_,    "B_Jet_pt_[20]/F");
  TestTree_->Branch("B_Jet_mass_",  &B_Jet_mass_,  "B_Jet_mass_[20]/F");

  std::cout << oss.str();
}

// event analysis: function executed inside the event loop
void AnalysisDriverTest01::analyze() {
  std::ostringstream oss;
  H1("eventsProcessed")->Fill(0.5, 1.);

  // ----- Weights ----- //
  float pileup_weight;
  if(is_MC_analysis_ && with_pileup_reweighting_){
    auto const Pileup_nTrueInt(*value_ptr<float>("Pileup_nTrueInt", true));
    pileup_weight = PUCalc_->weight(Pileup_nTrueInt);
    H1("Pileup_nTrueInt")->Fill(Pileup_nTrueInt);
    H1("Pileup_weight")->Fill(pileup_weight);
    H1("Pileup_nTrueInt_PUreweighted")->Fill(Pileup_nTrueInt, pileup_weight);
  } else pileup_weight = 1;

  // printMuons("Muon", muonPt_min_);
  // printMuons("Electron", muonPt_min_);
  paper_analysis(is_MC_analysis_,
                 pileup_weight,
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
                 least_jet_Id_,
                 least_jet_puId_,
                 jet_pt_cut_,
                 jet_eta_cut_,
                 deltaR_cut_,
                 genjet_pt_cut_,
                 genjet_eta_cut_,
                 DeepCSV_b_tag_cut_,
                 DeepCSV_CvsL_c_tag_cut_,
                 DeepCSV_CvsB_c_tag_cut_,
                 DeepFlav_b_tag_cut_,
                 DeepFlav_CvsL_c_tag_cut_,
                 DeepFlav_CvsB_c_tag_cut_);
  //TestFile_->cd();
  //TestTree_->Write();
  
  std::cout << oss.str();
}

std::map<std::string,std::string> AnalysisDriverTest01::read_config() {
  std::string config_path = outputFilePath_.substr(0, outputFilePath_.find(".")) + ".conf";
  std::ifstream cFile (config_path);
  std::map<std::string,std::string> constants_mapping;

  if(cFile.is_open()){
    std::string line;
    while(std::getline(cFile, line)) {
      line.erase(std::remove(line.begin(), line.end(), ' '), line.end());
      if(line.empty() || line[0] == '#') continue;
      auto delimiterPos = line.find("=");
      std::string name = line.substr(0, delimiterPos);
      std::string value = line.substr(delimiterPos + 1);
      constants_mapping.emplace(name, value);
    }
  } else {
    std::cerr << "Couldn't open config file for reading.\n";
  }
  return constants_mapping; 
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

void AnalysisDriverTest01::fill_kin_histos( std::string prefix, const double weight, const float pt, const float eta, const float phi) {
  H1(prefix + "_pt") ->Fill(pt, weight);
  H1(prefix + "_eta")->Fill(eta, weight);
  H1(prefix + "_phi")->Fill(phi, weight);
}

void AnalysisDriverTest01::fill_mass_kin_histos( std::string prefix, const double weight, const float mass, const float pt, const float eta, const float phi) {
  H1(prefix + "_mass")->Fill(mass, weight);
  H1(prefix + "_pt")  ->Fill(pt, weight);
  H1(prefix + "_eta") ->Fill(eta, weight);
  H1(prefix + "_phi") ->Fill(phi, weight);
}



// ----- Muon selection ----- //
std::vector<size_t> AnalysisDriverTest01::Marinos_Muon_cut_flow(std::string event_flavour,
                                                                std::vector<size_t> muon_indices,
                                                                const double weight,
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
  H1(event_flavour + "_event_Marinos_Muon_selection")->Fill(better_muons.size(), weight);
  return better_muons;
}



// ----- Mass window ----- //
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
  if(std::abs(muon_pair_p4.M() - 91.) < muon_Z_margin) { // check if mass is within a margin arround Z-mass
    output_vector = muon_indices;
  }
  return output_vector;
}



// ----- Muon histograms ----- //
void AnalysisDriverTest01::Fill_muon_histograms(std::string event_flavour, size_t muon1Idx, size_t muon2Idx, const double weight, const float muon_Z_margin) {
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
    fill_kin_histos(event_flavour + "_event_Muon_channel_lepton1", weight, Muon1pt, Muon1eta, Muon1phi);
    fill_kin_histos(event_flavour + "_event_Muon_channel_lepton2", weight, Muon2pt, Muon2eta, Muon2phi);
    if(Muon1charge > 0) {
      fill_kin_histos(event_flavour + "_event_Muon_channel_lepton_plus", weight, Muon1pt, Muon1eta, Muon1phi);
    }else if(Muon1charge < 0) {
      fill_kin_histos(event_flavour + "_event_Muon_channel_lepton_minus", weight, Muon1pt, Muon1eta, Muon1phi);
    }

    if(Muon2charge > 0) {
      fill_kin_histos(event_flavour + "_event_Muon_channel_lepton_plus", weight, Muon2pt, Muon2eta, Muon2phi);
    }else if(Muon2charge < 0) {
      fill_kin_histos(event_flavour + "_event_Muon_channel_lepton_minus", weight, Muon2pt, Muon2eta, Muon2phi);
    }

    H1(event_flavour + "_event_Muon_channel_Z_mass")     ->Fill(muon_pair_p4.M(), weight);
    fill_kin_histos(event_flavour + "_event_Muon_channel_Z", weight, muon_pair_p4.Pt(), muon_pair_p4.Eta(), muon_pair_p4.Phi());
  }
}

double AnalysisDriverTest01::DeepCSV_CvsB(double Pc, double Pb_bb) {
  if(Pc < 0 || Pb_bb < 0) return -1;
  else return Pc/(Pc+Pb_bb);
}

double AnalysisDriverTest01::DeepCSV_CvsL(double Pc, double Pb_bb) {
  if(Pc < 0 || Pb_bb < 0) {
    return -1;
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



// ----- Jet selection ----- //
std::vector<size_t> AnalysisDriverTest01::Jet_cut_flow(std::string accompanying_boson,
                                                       std::string event_flavour, 
                                                       std::vector<size_t> Jet_indices,
                                                       size_t leading_signal_muon_Idx,
                                                       size_t sub_leading_signal_muon_Idx,
                                                       const double weight,
                                                       const int least_jet_Id,
                                                       const int least_jet_puId,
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
    bool pass_loose_Id = jet_Id >= least_jet_Id;
    //bool pass_loose_puId = jet_puId == 4;
    //bool pass_medium_puId = jet_puId == 6;
    //bool pass_tight_puId = jet_puId == 7 ;
    //bool pass_puId =  pass_loose_puId || pass_medium_puId || pass_tight_puId;
    bool pass_puId;
    if(jet_pt < 50.) pass_puId = jet_puId >= least_jet_puId; // recommendation from https://twiki.cern.ch/twiki/bin/viewauth/CMS/PileupJetID
    else pass_puId = true;
    bool pass_jet_eta_cut = std::abs(jet_eta) < jet_eta_cut;
    bool pass_jet_pt_cut  = jet_pt > jet_pt_cut;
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
    bool passed_2_cuts = passed_1_cuts && pass_puId;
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
  H1("Amount_of_" + accompanying_boson + "_" + event_flavour + "_event_Jets_after_no_cut")         ->Fill(vec_jet_passed_0_cuts.size(), weight);
  H1("Amount_of_" + accompanying_boson + "_" + event_flavour + "_event_Jets_after_loose_Id_cut")   ->Fill(vec_jet_passed_1_cuts.size(), weight);
  H1("Amount_of_" + accompanying_boson + "_" + event_flavour + "_event_Jets_after_loose_puId_cut") ->Fill(vec_jet_passed_2_cuts.size(), weight);
  H1("Amount_of_" + accompanying_boson + "_" + event_flavour + "_event_Jets_after_eta_cut")        ->Fill(vec_jet_passed_3_cuts.size(), weight);
  H1("Amount_of_" + accompanying_boson + "_" + event_flavour + "_event_Jets_after_pt_cut")         ->Fill(vec_jet_passed_4_cuts.size(), weight);
  H1("Amount_of_" + accompanying_boson + "_" + event_flavour + "_event_Jets_after_deltaRmuon_cut") ->Fill(vec_jet_passed_5_cuts.size(), weight);
  return vec_jet_passed_5_cuts;
}



// ----- Define event flavour ----- //
std::string AnalysisDriverTest01::GenJetFlavour(const float genjet_pt_cut, const float genjet_eta_cut) {
  std::ostringstream oss;
  auto const  nGenJet             (*value_ptr<uint>("nJet" , true));
  auto const* GenJet_hadronFlavour(array_ptr<unsigned char> ("GenJet_hadronFlavour" , true));
  auto const* GenJet_eta          (array_ptr<float>         ("GenJet_eta"           , true));
  auto const* GenJet_pt           (array_ptr<float>         ("GenJet_pt"            , true));
  int b_jet = 0;
  int c_jet = 0;
  int light_jet = 0;
  std::string output;
  if(nGenJet == 0) {
    output = "none";
  } else {
    for(size_t genjet_Idx = 0; genjet_Idx < nGenJet; ++genjet_Idx) {
      if(std::abs(GenJet_eta->At(genjet_Idx)) >= genjet_eta_cut || GenJet_pt->At(genjet_Idx) <= genjet_pt_cut) continue;
      size_t hadrFlav = GenJet_hadronFlavour->At(genjet_Idx);
      //oss << hadrFlav << " ";
      if(hadrFlav == 5) {
        ++b_jet;
        break;
      } else if(hadrFlav == 4) {
        ++c_jet;
      } else {
        ++light_jet;
      }
    }
    if(b_jet > 0) {
      output = "b";
    } else if(c_jet == 1) {
      output = "c";
    } else if(c_jet > 1) {
      output = "cc";
    } else if(light_jet > 0) {
      output = "light";
    } else {
      output = "none";
    }
  }
  //oss << "\t" << "\t" << output << std::endl;
  //std::cout << oss.str();
  return output;
}


// ----- Jet Histograms ----- //
void AnalysisDriverTest01::Fill_Jet_histograms(bool is_MC_analysis,
                                               std::string accompanying_boson,
                                               std::string event_flavour, 
                                               std::vector<size_t> Jet_indices,
                                               const double weight,
                                               float DeepCSV_b_tag_cut,
                                               float DeepCSV_CvsL_c_tag_cut,
                                               float DeepCSV_CvsB_c_tag_cut,
                                               float DeepFlav_b_tag_cut,
                                               float DeepFlav_CvsL_c_tag_cut,
                                               float DeepFlav_CvsB_c_tag_cut) {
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
                         weight,
                         Jet_mass->At(jet_Idx), 
                         Jet_pt->At(jet_Idx), 
                         Jet_eta->At(jet_Idx), 
                         Jet_phi ->At(jet_Idx));
    double btagDeep_CvsB = DeepCSV_CvsB(Jet_btagDeepC->At(jet_Idx), Jet_btagDeepB->At(jet_Idx));
    double btagDeep_CvsL = DeepCSV_CvsL(Jet_btagDeepC->At(jet_Idx), Jet_btagDeepB->At(jet_Idx));
    double btagDeepFlav_CvsB = DeepFlav_CvsB(Jet_btagDeepFlavC->At(jet_Idx), Jet_btagDeepFlavB->At(jet_Idx));
    double btagDeepFlav_CvsL = DeepFlav_CvsL(Jet_btagDeepFlavC->At(jet_Idx), Jet_btagDeepFlavB->At(jet_Idx));

    //bool DeepCSV_tight_b_tag  = Jet_btagDeepB->At(jet_Idx) > 0.7527;
    //bool DeepFlav_tight_b_tag = Jet_btagDeepFlavB->At(jet_Idx) > 0.7246;
    //bool DeepCSV_tight_c_tag  = btagDeep_CvsL     > 0.66 || btagDeep_CvsB     > 0.10;
    //bool DeepFlav_tight_c_tag = btagDeepFlav_CvsL > 0.48 || btagDeepFlav_CvsB > 0.05;

    bool DeepCSV_b_tag  = Jet_btagDeepB->At(jet_Idx)     > DeepCSV_b_tag_cut;
    bool DeepFlav_b_tag = Jet_btagDeepFlavB->At(jet_Idx) > DeepFlav_b_tag_cut;
    bool DeepCSV_c_tag  = btagDeep_CvsL     > DeepCSV_CvsL_c_tag_cut  || btagDeep_CvsB     > DeepCSV_CvsB_c_tag_cut;
    bool DeepFlav_c_tag = btagDeepFlav_CvsL > DeepFlav_CvsL_c_tag_cut || btagDeepFlav_CvsB > DeepFlav_CvsB_c_tag_cut;

    std::vector<bool> vec_tag_flav_bool = {DeepCSV_b_tag, DeepCSV_c_tag, DeepFlav_b_tag, DeepFlav_c_tag};
    std::vector<std::string> vec_tag_flav_string = {"DeepCSV_tag_b", "DeepCSV_tag_c", "DeepFlav_tag_b", "DeepFlav_tag_c"};

    for(size_t tag_Idx = 0; tag_Idx < vec_tag_flav_bool.size(); ++tag_Idx) {
      if(vec_tag_flav_bool[tag_Idx]) {
        fill_mass_kin_histos(accompanying_boson + "_" + event_flavour + "_event_Jet_" + vec_tag_flav_string[tag_Idx], 
                             weight,
                             Jet_mass->At(jet_Idx), 
                             Jet_pt->At(jet_Idx), 
                             Jet_eta->At(jet_Idx), 
                             Jet_phi->At(jet_Idx));
      }
    }
    if(is_MC_analysis) {
      bool is_true_c = Jet_hadronFlavour->At(jet_Idx) == 4;
      bool is_true_b = Jet_hadronFlavour->At(jet_Idx) == 5;
      //bool is_true_otherFlav = Jet_hadronFlavour->At(jet_Idx) == 0;
      bool is_true_otherFlav = !is_true_c && !is_true_b;

      if(false){
        if(event_flavour == "light" && (is_true_c || is_true_b)) {
          std::cout << "event_flav: " << event_flavour << std::endl;
          std::cout << "hadr_flav: " << Jet_hadronFlavour->At(jet_Idx) << std::endl;
        }
        if((event_flavour == "c" || event_flavour == "cc") && is_true_b) {
          std::cout << "event_flav: " << event_flavour << std::endl;
          std::cout << "hadr_flav: " << Jet_hadronFlavour->At(jet_Idx) << std::endl;
        }
      }


      double btagDeep_CvsB = DeepCSV_CvsB(Jet_btagDeepC->At(jet_Idx), Jet_btagDeepB->At(jet_Idx));
      double btagDeep_CvsL = DeepCSV_CvsL(Jet_btagDeepC->At(jet_Idx), Jet_btagDeepB->At(jet_Idx));
      double btagDeepFlav_CvsB = DeepFlav_CvsB(Jet_btagDeepFlavC->At(jet_Idx), Jet_btagDeepFlavB->At(jet_Idx));
      double btagDeepFlav_CvsL = DeepFlav_CvsL(Jet_btagDeepFlavC->At(jet_Idx), Jet_btagDeepFlavB->At(jet_Idx));

      std::vector<bool> vec_true_flav_bool = {is_true_b, is_true_c, is_true_otherFlav};
      std::vector<std::string> vec_true_flav_string = {"true_b", "true_c", "true_otherFlav"};
      for(size_t truth_Idx = 0; truth_Idx < vec_true_flav_bool.size(); ++truth_Idx) {
        if(vec_true_flav_bool[truth_Idx]) {
          H1(accompanying_boson + "_" + event_flavour + "_event_Jet_" + vec_true_flav_string[truth_Idx] + "_DeepCSV_CvsB")      ->Fill(btagDeep_CvsB, weight);
          H1(accompanying_boson + "_" + event_flavour + "_event_Jet_" + vec_true_flav_string[truth_Idx] + "_DeepCSV_CvsL")      ->Fill(btagDeep_CvsL, weight);
          H1(accompanying_boson + "_" + event_flavour + "_event_Jet_" + vec_true_flav_string[truth_Idx] + "_DeepFlav_CvsB")     ->Fill(btagDeepFlav_CvsB, weight);
          H1(accompanying_boson + "_" + event_flavour + "_event_Jet_" + vec_true_flav_string[truth_Idx] + "_DeepFlav_CvsL")     ->Fill(btagDeepFlav_CvsL, weight);
          H2(accompanying_boson + "_" + event_flavour + "_event_Jet_" + vec_true_flav_string[truth_Idx] + "_DeepCSV_CvsL_CvsB") ->Fill(btagDeep_CvsL, btagDeep_CvsB, weight);
          H2(accompanying_boson + "_" + event_flavour + "_event_Jet_" + vec_true_flav_string[truth_Idx] + "_DeepFlav_CvsL_CvsB")->Fill(btagDeepFlav_CvsL, btagDeepFlav_CvsB, weight);
          fill_mass_kin_histos(accompanying_boson + "_" + event_flavour + "_event_Jet_" + vec_true_flav_string[truth_Idx], 
                               weight,
                               Jet_mass->At(jet_Idx), 
                               Jet_pt->At(jet_Idx), 
                               Jet_eta->At(jet_Idx), 
                               Jet_phi->At(jet_Idx));
          for(size_t tag_Idx = 0; tag_Idx < vec_tag_flav_bool.size(); ++tag_Idx) {
            if(vec_tag_flav_bool[tag_Idx]) {
              fill_mass_kin_histos(accompanying_boson + "_" + event_flavour + "_event_Jet_" + vec_true_flav_string[truth_Idx] + "_" + vec_tag_flav_string[tag_Idx], 
                                   weight,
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


// ----- Combine steps for Monte Carlo jet analysis ----- //
void AnalysisDriverTest01::MC_Jet_analysis(std::string accompanying_boson,
                                           std::string event_flavour,
                                           std::vector<size_t> Jet_indices,
                                           size_t leading_signal_muon_Idx,
                                           size_t sub_leading_signal_muon_Idx,
                                           const double weight,
                                           const int least_jet_Id,
                                           const int least_jet_puId,
                                           const float jet_pt_cut,
                                           const float jet_eta_cut,
                                           const float deltaR_cut,
                                           float DeepCSV_b_tag_cut,
                                           float DeepCSV_CvsL_c_tag_cut,
                                           float DeepCSV_CvsB_c_tag_cut,
                                           float DeepFlav_b_tag_cut,
                                           float DeepFlav_CvsL_c_tag_cut,
                                           float DeepFlav_CvsB_c_tag_cut) { 
  //std::ostringstream oss;
  //if(event_flavour != "light") oss << event_flavour << std::endl;
  std::vector<size_t> Good_Jets = Jet_cut_flow(accompanying_boson,
                                               event_flavour, 
                                               Jet_indices,
                                               leading_signal_muon_Idx,
                                               sub_leading_signal_muon_Idx,
                                               weight,
                                               least_jet_Id,
                                               least_jet_puId,
                                               jet_pt_cut,
                                               jet_eta_cut,
                                               deltaR_cut); 

  auto const* Jet_hadronFlavour (array_ptr<int>("Jet_hadronFlavour",true));
  for(const auto& jet_Idx: Jet_indices) {
    //oss << "jets " << jet_Idx << " ";
    H1(accompanying_boson + "_" + event_flavour + "_event_Jet_hadronFlavour_before_cuts")->Fill(Jet_hadronFlavour->At(jet_Idx), weight);
  }
  //oss << "\t";
  for(const auto& jet_Idx: Good_Jets) {
    //oss << "good jets" << jet_Idx << " ";
    H1(accompanying_boson + "_" + event_flavour + "_event_Jet_hadronFlavour_after_cuts")->Fill(Jet_hadronFlavour->At(jet_Idx), weight);
  }
  Fill_Jet_histograms(true, 
                      accompanying_boson,
                      event_flavour, 
                      Good_Jets,
                      weight,
                      DeepCSV_b_tag_cut,
                      DeepCSV_CvsL_c_tag_cut,
                      DeepCSV_CvsB_c_tag_cut,
                      DeepFlav_b_tag_cut,
                      DeepFlav_CvsL_c_tag_cut,
                      DeepFlav_CvsB_c_tag_cut);
  std::vector<size_t> Z_indices = {leading_signal_muon_Idx, sub_leading_signal_muon_Idx};
  Fill_branches(event_flavour, Z_indices, Good_Jets);
  //oss << std::endl;
  //std::cout << oss.str();
}



// ----- Combine steps for Data jet analysis ----- //
void AnalysisDriverTest01::Data_Jet_analysis(std::string accompanying_boson,
                                             std::vector<size_t> Jet_indices,
                                             size_t leading_signal_muon_Idx,
                                             size_t sub_leading_signal_muon_Idx,
                                             const double weight,
                                             const int least_jet_Id,
                                             const int least_jet_puId,
                                             const float jet_pt_cut,
                                             const float jet_eta_cut,
                                             const float deltaR_cut,
                                             float DeepCSV_b_tag_cut,
                                             float DeepCSV_CvsL_c_tag_cut,
                                             float DeepCSV_CvsB_c_tag_cut,
                                             float DeepFlav_b_tag_cut,
                                             float DeepFlav_CvsL_c_tag_cut,
                                             float DeepFlav_CvsB_c_tag_cut) { 
  std::string event_flavour = "Data";
  std::vector<size_t> Good_Jets = Jet_cut_flow(accompanying_boson,
                                               event_flavour, 
                                               Jet_indices,
                                               leading_signal_muon_Idx,
                                               sub_leading_signal_muon_Idx,
                                               weight,
                                               least_jet_Id,
                                               least_jet_puId,
                                               jet_pt_cut,
                                               jet_eta_cut,
                                               deltaR_cut); 

  Fill_Jet_histograms(false, 
                      accompanying_boson,
                      event_flavour, 
                      Good_Jets,
                      weight,
                      DeepCSV_b_tag_cut,
                      DeepCSV_CvsL_c_tag_cut,
                      DeepCSV_CvsB_c_tag_cut,
                      DeepFlav_b_tag_cut,
                      DeepFlav_CvsL_c_tag_cut,
                      DeepFlav_CvsB_c_tag_cut);
  std::vector<size_t> Z_indices = {leading_signal_muon_Idx, sub_leading_signal_muon_Idx};
  Fill_branches(event_flavour, Z_indices, Good_Jets);
}




void AnalysisDriverTest01::Primary_Vertices(std::string accompanying_boson,
                                            std::string event_flavour,
                                            const double weight) {
  auto const PV_npvs    (*value_ptr<int>("PV_npvs"    , true));
  auto const PV_npvsGood(*value_ptr<int>("PV_npvsGood", true));
  H1(accompanying_boson + "_" + event_flavour + "_event_PV_per_event"     )->Fill(PV_npvs, weight);
  H1(accompanying_boson + "_" + event_flavour + "_event_good_PV_per_event")->Fill(PV_npvsGood, weight);
}


void AnalysisDriverTest01::Fill_branches(std::string event_flavour,
                                         std::vector<size_t> muon_indices,
                                         std::vector<size_t> Jet_indices) {
  auto const* muon_pt     (array_ptr<float>("Muon_pt",     true));
  auto const* muon_eta    (array_ptr<float>("Muon_eta",    true));
  auto const* muon_phi    (array_ptr<float>("Muon_phi",    true));
  auto const* muon_mass   (array_ptr<float>("Muon_mass",   true));
  
  auto const* Jet_mass    (array_ptr<float>("Jet_mass" , true)); 
  auto const* Jet_pt      (array_ptr<float>("Jet_pt"   , true)); 
  auto const* Jet_eta     (array_ptr<float>("Jet_eta"  , true)); 
  auto const* Jet_phi     (array_ptr<float>("Jet_phi"  , true)); 
  auto const* Jet_hadronFlavour (array_ptr<int>("Jet_hadronFlavour"   , true));

  ROOT::Math::PtEtaPhiMVector muon1p4(muon_pt->At(muon_indices[0]), 
                                      muon_eta->At(muon_indices[0]), 
                                      muon_phi->At(muon_indices[0]), 
                                      muon_mass->At(muon_indices[0]));
  ROOT::Math::PtEtaPhiMVector muon2p4(muon_pt->At(muon_indices[1]), 
                                      muon_eta->At(muon_indices[1]), 
                                      muon_phi->At(muon_indices[1]), 
                                      muon_mass->At(muon_indices[1]));
  ROOT::Math::PtEtaPhiMVector muon_pair_p4 = muon1p4 + muon2p4;

  if(event_flavour == "Data") B_event_flavour_ = 0;
  else if(event_flavour == "light") B_event_flavour_ = 1;
  else if(event_flavour == "c") B_event_flavour_ = 2;
  else if(event_flavour == "cc") B_event_flavour_ = 3;
  else if(event_flavour == "b") B_event_flavour_ = 4;
  else if(event_flavour == "none") B_event_flavour_ = 5;
  
  B_Z_x_     = muon_pair_p4.X();
  B_Z_y_     = muon_pair_p4.Y();
  B_Z_z_     = muon_pair_p4.Z();
  B_Z_phi_   = muon_pair_p4.Phi();
  B_Z_theta_ = muon_pair_p4.Theta();
  B_Z_eta_   = muon_pair_p4.Eta();
  B_Z_pt_    = muon_pair_p4.Pt();
  B_Z_mass_  = muon_pair_p4.M();

  B_nJet_ = Jet_indices.size();
  for(size_t i=0; i<B_nJet_; ++i){
    ROOT::Math::PtEtaPhiMVector jet_p4(Jet_pt->At(Jet_indices[i]),
                                       Jet_eta->At(Jet_indices[i]),
                                       Jet_phi->At(Jet_indices[i]),
                                       Jet_mass->At(Jet_indices[i]));

    B_Jet_x_[i]     = jet_p4.X();
    B_Jet_y_[i]     = jet_p4.Y();
    B_Jet_z_[i]     = jet_p4.Z();
    B_Jet_phi_[i]   = jet_p4.Phi();
    B_Jet_theta_[i] = jet_p4.Theta();
    B_Jet_eta_[i]   = jet_p4.Eta();
    B_Jet_pt_[i]    = jet_p4.Pt();
    B_Jet_mass_[i]  = jet_p4.M();

    B_Jet_hadron_flavour_[i] = Jet_hadronFlavour->At(Jet_indices[i]);

  }

  TestFile_->cd();
  TestTree_->Fill();
}

// ----- The main analysis function ----- //
void AnalysisDriverTest01::paper_analysis(const bool  is_MC_analysis,
                                          const double weight,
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
                                          const int   least_jet_Id,
                                          const int   least_jet_puId,
                                          const float jet_pt_cut,
                                          const float jet_eta_cut,
                                          const float deltaR_cut,
                                          const float genjet_pt_cut,
                                          const float genjet_eta_cut,
                                          float DeepCSV_b_tag_cut,
                                          float DeepCSV_CvsL_c_tag_cut,
                                          float DeepCSV_CvsB_c_tag_cut,
                                          float DeepFlav_b_tag_cut,
                                          float DeepFlav_CvsL_c_tag_cut,
                                          float DeepFlav_CvsB_c_tag_cut) {
  std::ostringstream oss;

  // ----- Muon selection for Z boson ----- //
  auto const nMuon(*value_ptr<uint>("nMuon", true));
  std::vector<size_t> Muon_indices; 
  for(size_t i = 0; i < nMuon; ++i) {
    Muon_indices.push_back(i);
  }
  
  std::string event_flavour;
  if(is_MC_analysis == true) event_flavour = GenJetFlavour(genjet_pt_cut, genjet_eta_cut);
  else event_flavour = "Data";

  std::vector<size_t> Marinos_muons = Marinos_Muon_cut_flow(event_flavour,
                                                            Muon_indices,
                                                            weight,
                                                            muon_iso_tightness,
                                                            muon_pt_leading, 
                                                            muon_pt_subleading, 
                                                            muon_eta_cut);

  std::vector<size_t> Good_muon_pair;
  std::vector<size_t> Z_muon_pair;
  if(Marinos_muons.size() == 2){
    Good_muon_pair = Marinos_muons;
    H1(event_flavour + "_event_Muon_pair_counter")->Fill(0., weight);
    Z_muon_pair = Cut_muon_Z_mass_window(Good_muon_pair, muon_Z_margin);
    if(Z_muon_pair.size() == 2) {
      H1(event_flavour + "_event_Muon_pair_counter")->Fill(1., weight);
      Fill_muon_histograms(event_flavour, Z_muon_pair[0], Z_muon_pair[1], weight, muon_Z_margin);
      Primary_Vertices("Z", event_flavour, weight);
    }
  }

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
                      event_flavour,
                      Jet_indices,
                      leading_signal_muon_Idx,
                      sub_leading_signal_muon_Idx,
                      weight,
                      least_jet_Id,
                      least_jet_puId,
                      jet_pt_cut,
                      jet_eta_cut,
                      deltaR_cut,
                      DeepCSV_b_tag_cut,
                      DeepCSV_CvsL_c_tag_cut,
                      DeepCSV_CvsB_c_tag_cut,
                      DeepFlav_b_tag_cut,
                      DeepFlav_CvsL_c_tag_cut,
                      DeepFlav_CvsB_c_tag_cut); 

    } else {
      //oss << "start Data analysis" << std::endl;
      Data_Jet_analysis("Z",
                        Jet_indices,
                        leading_signal_muon_Idx,
                        sub_leading_signal_muon_Idx,
                        weight,
                        least_jet_Id,
                        least_jet_puId,
                        jet_pt_cut,
                        jet_eta_cut,
                        deltaR_cut,
                        DeepCSV_b_tag_cut,
                        DeepCSV_CvsL_c_tag_cut,
                        DeepCSV_CvsB_c_tag_cut,
                        DeepFlav_b_tag_cut,
                        DeepFlav_CvsL_c_tag_cut,
                        DeepFlav_CvsB_c_tag_cut); 
    }
  }

  TestTree_->Fill();

  std::cout << oss.str();
}
