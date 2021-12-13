#include <XPlusCharmAnalysis/ZPlusCharmAnalysis/interface/AnalysisDriverTaggingEfficiency01.h>
#include <XPlusCharmAnalysis/ZPlusCharmAnalysis/interface/AnalysisDriverZPlusCharm01.h>
#include <XPlusCharmAnalysis/ZPlusCharmAnalysis/interface/Weights.h>
#include <XPlusCharmAnalysis/Core/interface/Utils.h>
#define _USE_MATH_DEFINES
#include <cmath>
#include <sstream>      // std::istringstream

#include <Math/Vector4Dfwd.h>
#include <Math/GenVector/LorentzVector.h>
#include <Math/GenVector/PtEtaPhiM4D.h>

#include "XPlusCharmAnalysis/ZPlusCharmAnalysis/interface/nlohmann/json.hpp"

AnalysisDriverTaggingEfficiency01::AnalysisDriverTaggingEfficiency01(const std::string& tfile,
                                           const std::string& ttree,
                                           const std::string& outputFilePath,
                                           const std::string& outputFileMode)
    : AnalysisDriverTaggingEfficiency01(outputFilePath, outputFileMode) {
  setInputTTree(tfile, ttree);
}

AnalysisDriverTaggingEfficiency01::AnalysisDriverTaggingEfficiency01(const std::string& outputFilePath, 
                                           const std::string& outputFileMode)
    : AnalysisDriverZPlusCharm01(outputFilePath, outputFileMode) {}

// pre-event-loop initialization
//   - actions prior to event loop, e.g.
//     creation of output histograms/trees,
//     configuration of global parameters
void AnalysisDriverTaggingEfficiency01::init() {
  std::ostringstream oss;
  // golden json
  std::ifstream ifs(outputFilePath_.substr(0, outputFilePath_.find("out.")) + "Golden.json");
  if(ifs.is_open()){
    ifs >> golden_json_;
  } else {
    std::cerr << "\e[1;33m" << "Couldn't open Golden JSON." << "\e[0m" << "\n";
  }
    

  // histogram: events counter
  addTH1D("eventsProcessed", {0, 1});
  addTH1D("eventsProcessed_genweighted", {0, 1});
  //
  //muonPt_min_ = 20.;


  // add histograms to store the config
  addTH1D("config_is_MC_analysis"         , {0,1});
  addTH1D("config_with_pileup_reweighting", {0,1});
  addTH1D("config_with_c_tag_weights"     , {0,1});
  addTH1D("config_muon_iso_tightness"     , {0,1});
  addTH1D("config_muon_pt_leading"        , {0,1});
  addTH1D("config_muon_pt_subleading"     , {0,1});
  addTH1D("config_muon_eta"               , {0,1});
  addTH1D("config_muon_Z_margin"          , {0,1});
  addTH1D("config_elec_iso_tightness"     , {0,1});
  addTH1D("config_elec_pt_leading"        , {0,1});
  addTH1D("config_elec_pt_subleading"     , {0,1});
  addTH1D("config_elec_eta"               , {0,1});
  addTH1D("config_elec_Z_margin"          , {0,1});
  addTH1D("config_least_jet_Id"           , {0,1});
  addTH1D("config_least_jet_puId"         , {0,1});
  addTH1D("config_jet_pt_cut"             , {0,1});
  addTH1D("config_jet_eta_cut"            , {0,1});
  addTH1D("config_deltaR_cut"             , {0,1});
  addTH1D("config_genjet_pt_cut"          , {0,1});
  addTH1D("config_genjet_eta_cut"         , {0,1});
  addTH1D("config_DeepCSV_b_tag_cut"      , {0,1});
  addTH1D("config_DeepCSV_CvsL_c_tag_cut" , {0,1});
  addTH1D("config_DeepCSV_CvsB_c_tag_cut" , {0,1});
  addTH1D("config_DeepFlav_b_tag_cut"     , {0,1});
  addTH1D("config_DeepFlav_CvsL_c_tag_cut", {0,1});
  addTH1D("config_DeepFlav_CvsB_c_tag_cut", {0,1});
  addTH1D("config_c_tag_working_point"    , {0,1}); // 0: loose, 1: medium, 2: tight, 3: reshaping

  // ----- read the config file and set constants ----- //
  std::map<std::string, std::string> config_map = AnalysisDriverZPlusCharm01::read_config();

  // ----- paper requirements ----- //
  std::istringstream(config_map["is_MC_analysis_"]) >> std::boolalpha >> is_MC_analysis_;
  std::istringstream(config_map["with_pileup_reweighting_"]) >> std::boolalpha >> with_pileup_reweighting_;
  std::istringstream(config_map["with_c_tag_weights_"]) >> std::boolalpha >> with_c_tag_weights_;
  muon_iso_tightness_      = std::stof(config_map["muon_iso_tightness_"     ]);
  muon_pt_leading_         = std::stof(config_map["muon_pt_leading_"        ]);
  muon_pt_subleading_      = std::stof(config_map["muon_pt_subleading_"     ]);
  muon_eta_                = std::stof(config_map["muon_eta_"               ]);
  muon_Z_margin_           = std::stof(config_map["muon_Z_margin_"          ]);
  elec_iso_tightness_      = std::stof(config_map["elec_iso_tightness_"     ]);
  elec_pt_leading_         = std::stof(config_map["elec_pt_leading_"        ]);
  elec_pt_subleading_      = std::stof(config_map["elec_pt_subleading_"     ]);
  elec_eta_                = std::stof(config_map["elec_eta_"               ]);
  elec_Z_margin_           = std::stof(config_map["elec_Z_margin_"          ]);
  least_jet_Id_            = std::stoi(config_map["least_jet_Id_"           ]); // https://twiki.cern.ch/twiki/bin/view/CMS/JetID
  least_jet_puId_          = std::stoi(config_map["least_jet_puId_"         ]); // 0=nothing, 4=loose, 6=medium, 7=tight
  jet_pt_cut_              = std::stof(config_map["jet_pt_cut_"             ]); // in Z+c papar at 30GeV
  jet_eta_cut_             = std::stof(config_map["jet_eta_cut_"            ]);
  deltaR_cut_              = std::stof(config_map["deltaR_cut_"             ]);
  genjet_pt_cut_           = std::stof(config_map["genjet_pt_cut_"          ]);
  genjet_eta_cut_          = std::stof(config_map["jet_eta_cut_"            ]);
  DeepCSV_b_tag_cut_       = std::stof(config_map["DeepCSV_b_tag_cut_"      ]);
  DeepCSV_CvsL_c_tag_cut_  = std::stof(config_map["DeepCSV_CvsL_c_tag_cut_" ]);
  DeepCSV_CvsB_c_tag_cut_  = std::stof(config_map["DeepCSV_CvsB_c_tag_cut_" ]);
  DeepFlav_b_tag_cut_      = std::stof(config_map["DeepFlav_b_tag_cut_"     ]);
  DeepFlav_CvsL_c_tag_cut_ = std::stof(config_map["DeepFlav_CvsL_c_tag_cut_"]);
  DeepFlav_CvsB_c_tag_cut_ = std::stof(config_map["DeepFlav_CvsB_c_tag_cut_"]);
  c_tag_working_point_     = std::stof(config_map["c_tag_working_point_"    ]); // 0: loose, 1: medium, 2: tight, 3: reshaping
      
  oss << "------ paper analysis requirements applied: ------" << std::endl;
  oss << "is_MC_analysis_          = " << std::boolalpha << is_MC_analysis_ << std::endl;
  oss << "with_pileup_reweighting_ = " << std::boolalpha << with_pileup_reweighting_ << std::endl;
  oss << "with_c_tag_weights_      = " << std::boolalpha << with_c_tag_weights_ << std::endl;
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
  oss << "c_tag_working_point_     = " << c_tag_working_point_     << std::endl; // 0: loose, 1: medium, 2: tight, 3: reshaping
  oss << "--------------------------------------------------" << std::endl;

  // fill config histograms 
  H1("config_is_MC_analysis"         )->Fill(0.5, int(is_MC_analysis_         ));
  H1("config_with_pileup_reweighting")->Fill(0.5, int(with_pileup_reweighting_));
  H1("config_with_c_tag_weights"     )->Fill(0.5, int(with_c_tag_weights_     ));
  H1("config_muon_iso_tightness"     )->Fill(0.5, muon_iso_tightness_          );
  H1("config_muon_pt_leading"        )->Fill(0.5, muon_pt_leading_             );
  H1("config_muon_pt_subleading"     )->Fill(0.5, muon_pt_subleading_          );
  H1("config_muon_eta"               )->Fill(0.5, muon_eta_                    );
  H1("config_muon_Z_margin"          )->Fill(0.5, muon_Z_margin_               );
  H1("config_elec_iso_tightness"     )->Fill(0.5, elec_iso_tightness_          );
  H1("config_elec_pt_leading"        )->Fill(0.5, elec_pt_leading_             );
  H1("config_elec_pt_subleading"     )->Fill(0.5, elec_pt_subleading_          );
  H1("config_elec_eta"               )->Fill(0.5, elec_eta_                    );
  H1("config_elec_Z_margin"          )->Fill(0.5, elec_Z_margin_               );
  H1("config_least_jet_Id"           )->Fill(0.5, least_jet_Id_                );
  H1("config_least_jet_puId"         )->Fill(0.5, least_jet_puId_              );
  H1("config_jet_pt_cut"             )->Fill(0.5, jet_pt_cut_                  );
  H1("config_jet_eta_cut"            )->Fill(0.5, jet_eta_cut_                 );
  H1("config_deltaR_cut"             )->Fill(0.5, deltaR_cut_                  );
  H1("config_genjet_pt_cut"          )->Fill(0.5, genjet_pt_cut_               );
  H1("config_genjet_eta_cut"         )->Fill(0.5, genjet_eta_cut_              );
  H1("config_DeepCSV_b_tag_cut"      )->Fill(0.5, DeepCSV_b_tag_cut_           );
  H1("config_DeepCSV_CvsL_c_tag_cut" )->Fill(0.5, DeepCSV_CvsL_c_tag_cut_      );
  H1("config_DeepCSV_CvsB_c_tag_cut" )->Fill(0.5, DeepCSV_CvsB_c_tag_cut_      );
  H1("config_DeepFlav_b_tag_cut"     )->Fill(0.5, DeepFlav_b_tag_cut_          );
  H1("config_DeepFlav_CvsL_c_tag_cut")->Fill(0.5, DeepFlav_CvsL_c_tag_cut_     );
  H1("config_DeepFlav_CvsB_c_tag_cut")->Fill(0.5, DeepFlav_CvsB_c_tag_cut_     );
  H1("config_c_tag_working_point"    )->Fill(0.5, c_tag_working_point_         ); // 0: loose, 1: medium, 2: tight, 3: reshaping

  
  // ----- Weights ------ //
  if(is_MC_analysis_){
    std::string nTrueInt_file = outputFilePath_.substr(0, outputFilePath_.find("out.")) + "nTrueInt.root";
    PUCalc_.reset(
      new PileupWeightCalculator(
        "pileup_hist_2016.root", "pileup", 
        nTrueInt_file, "nTrueInt_hist",
        true, 
        "PileupWeight", false 
      )
    );
  }

  // ----- Pile-Up ----- //
  addTH1D("Pileup_nTrueInt", linspace(0, 100, 101));
  addTH1D("Pileup_nTrueInt_PUreweighted", linspace(0, 100, 101));
  addTH1D("Pileup_weight", linspace(0, 2, 101));


  // ----- Tagging efficiency ----- //
  std::vector<float> SF_bin_edges = {20, 25, 35, 50, 70, 100, 140, 200, 300, 600, 1000};

  addTH2D("Good_Jets_all",               linspace(-muon_eta_, muon_eta_, 11), SF_bin_edges);//linspace(0, 500, 101));
  addTH2D("Good_Jets_c_tagged_DeepCSV",  linspace(-muon_eta_, muon_eta_, 11), SF_bin_edges);//linspace(0, 500, 101));
  addTH2D("Good_Jets_c_tagged_DeepFlav", linspace(-muon_eta_, muon_eta_, 11), SF_bin_edges);//linspace(0, 500, 101));
  
  addTH2D("Good_true_c_Jets_all",               linspace(-muon_eta_, muon_eta_, 11), SF_bin_edges);//linspace(0, 500, 101));
  addTH2D("Good_true_c_Jets_c_tagged_DeepCSV",  linspace(-muon_eta_, muon_eta_, 11), SF_bin_edges);//linspace(0, 500, 101));
  addTH2D("Good_true_c_Jets_c_tagged_DeepFlav", linspace(-muon_eta_, muon_eta_, 11), SF_bin_edges);//linspace(0, 500, 101));
  
  addTH2D("Good_true_b_Jets_all",               linspace(-muon_eta_, muon_eta_, 11), SF_bin_edges);//linspace(0, 500, 101));
  addTH2D("Good_true_b_Jets_c_tagged_DeepCSV",  linspace(-muon_eta_, muon_eta_, 11), SF_bin_edges);//linspace(0, 500, 101));
  addTH2D("Good_true_b_Jets_c_tagged_DeepFlav", linspace(-muon_eta_, muon_eta_, 11), SF_bin_edges);//linspace(0, 500, 101));
  
  addTH2D("Good_true_light_Jets_all",               linspace(-muon_eta_, muon_eta_, 11), SF_bin_edges);//linspace(0, 500, 101));
  addTH2D("Good_true_light_Jets_c_tagged_DeepCSV",  linspace(-muon_eta_, muon_eta_, 11), SF_bin_edges);//linspace(0, 500, 101));
  addTH2D("Good_true_light_Jets_c_tagged_DeepFlav", linspace(-muon_eta_, muon_eta_, 11), SF_bin_edges);//linspace(0, 500, 101));
  
  std::cout << oss.str();
}

// event analysis: function executed inside the event loop
void AnalysisDriverTaggingEfficiency01::analyze() {
  std::ostringstream oss;

  bool analyze_this_event = true;
  
  if (!is_MC_analysis_) {
    auto const run(*value_ptr<uint>("run", true));
    auto const luminosityBlock(*value_ptr<uint>("luminosityBlock", true));
    analyze_this_event = AnalysisDriverZPlusCharm01::is_in_lumi_block(golden_json_, std::to_string(run), luminosityBlock);
  }

  H1("eventsProcessed")->Fill(0.5, 1.);

  // ----- Weights ----- //
  double weight;
  if(is_MC_analysis_){
    double pileup_weight;
    if(with_pileup_reweighting_){
      auto const Pileup_nTrueInt(*value_ptr<float>("Pileup_nTrueInt", true));
      pileup_weight = PUCalc_->weight(Pileup_nTrueInt);
      H1("Pileup_nTrueInt")->Fill(Pileup_nTrueInt);
      H1("Pileup_weight")->Fill(pileup_weight);
      H1("Pileup_nTrueInt_PUreweighted")->Fill(Pileup_nTrueInt, pileup_weight);
    } else pileup_weight = 1;

    auto const Generator_weight(*value_ptr<float>("Generator_weight", true));
    H1("eventsProcessed_genweighted")->Fill(0.5, Generator_weight);

    // ----- combine weights ----- //
    weight = pileup_weight * Generator_weight;
  } else weight = 1;

  // printMuons("Muon", muonPt_min_);
  // printMuons("Electron", muonPt_min_);
  if (analyze_this_event) {
    H1("eventsProcessed")->Fill(0.5, 1.);
    tagging_efficiency_analysis(is_MC_analysis_,
                                weight,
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
  }
  //TestFile_->cd();
  //TestTree_->Write();
  
  std::cout << oss.str();
}

void AnalysisDriverTaggingEfficiency01::Fill_tagging_efficiency_histo(const std::string& histo_key,
                                                                      const size_t jet_index,
                                                                      const double weight){
  auto const* Jet_pt   (array_ptr<float>("Jet_pt"    , true));
  auto const* Jet_eta  (array_ptr<float>("Jet_eta"   , true));

  float jet_pt = Jet_pt->At(jet_index);
  float jet_eta = Jet_eta->At(jet_index);

  H2(histo_key)->Fill(jet_eta, jet_pt, weight);
}

// ----- The main analysis function ----- //
void AnalysisDriverTaggingEfficiency01::tagging_efficiency_analysis(const bool  is_MC_analysis,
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
                                                                    const float DeepCSV_b_tag_cut,
                                                                    const float DeepCSV_CvsL_c_tag_cut,
                                                                    const float DeepCSV_CvsB_c_tag_cut,
                                                                    const float DeepFlav_b_tag_cut,
                                                                    const float DeepFlav_CvsL_c_tag_cut,
                                                                    const float DeepFlav_CvsB_c_tag_cut) {
  std::ostringstream oss;

  std::string boson = "Z";

  std::string event_flavour;
  if(is_MC_analysis == true) event_flavour = GenJetFlavour(genjet_pt_cut, genjet_eta_cut);
  else event_flavour = "Data";

  std::string channel = "MuCh";

  std::string bos_flav_ch = boson + "_" + event_flavour + "_" + channel + "_";

  // ----- get muon indices ----- //
  //auto const nMuon(*value_ptr<uint>("nMuon", true));
  //std::vector<size_t> Muon_indices; 
  //for(size_t i = 0; i < nMuon; ++i) {
  //  Muon_indices.push_back(i);
  //}
  
  // ----- get jet indices ----- //
  auto const nJet(*value_ptr<uint>("nJet", true));
  std::vector<size_t> Jet_indices; 
  for(size_t i = 0; i < nJet; ++i) {
    Jet_indices.push_back(i);
  }


  // ----- Muon selection for Z boson ----- //
  //std::vector<size_t> Good_muons = Muon_cut_flow(Muon_indices,
  //                                               weight,
  //                                               muon_iso_tightness,
  //                                               muon_pt_leading, 
  //                                               muon_pt_subleading, 
  //                                               muon_eta_cut);

  //std::vector<size_t> Good_muon_pair;
  //std::vector<size_t> Z_muon_pair;
  //if(Good_muons.size() == 2){
  //  Good_muon_pair = Good_muons;
  //  Z_muon_pair = Cut_muon_Z_mass_window(Good_muon_pair, muon_Z_margin);
  //}

  // ----- Combine jets with Z event selection ----- //
  //if(Z_muon_pair.size() == 2) {
  if(true) {
    //temporary hack: set leading and sub_leading to the some value and skip the muon cleaning in Jet_cut_flow()
    size_t leading_signal_muon_Idx  = 255;//Z_muon_pair[0];
    size_t sub_leading_signal_muon_Idx  = 255;//Z_muon_pair[1];
    std::string accompanying_boson = "Z";

    // ----- get good jets ----- //
    std::vector<size_t> Good_Jets = Jet_cut_flow(bos_flav_ch, 
                                                 Jet_indices,
                                                 leading_signal_muon_Idx,
                                                 sub_leading_signal_muon_Idx,
                                                 weight,
                                                 least_jet_Id,
                                                 least_jet_puId,
                                                 jet_pt_cut,
                                                 jet_eta_cut,
                                                 deltaR_cut,
                                                 false,//dont fill histograms
                                                 false//dont do the muon cleaning
                                                 ); 


    if(Good_Jets.size() > 0) {
      auto const* Jet_hadronFlavour (array_ptr<int>("Jet_hadronFlavour" , true));

      for(const auto& good_jet_Idx : Good_Jets){
        Fill_tagging_efficiency_histo("Good_Jets_all", good_jet_Idx, weight); 
        if(Jet_hadronFlavour->At(good_jet_Idx) == 4){
          Fill_tagging_efficiency_histo("Good_true_c_Jets_all", good_jet_Idx, weight); 
        }
        else if(Jet_hadronFlavour->At(good_jet_Idx) == 5){
          Fill_tagging_efficiency_histo("Good_true_b_Jets_all", good_jet_Idx, weight); 
        }
        else {
          Fill_tagging_efficiency_histo("Good_true_light_Jets_all", good_jet_Idx, weight); 
        }
      }
      // ----- get jet tag ----- //
      std::vector<size_t> good_c_tagged_jets_DeepCSV;
      std::vector<size_t> good_c_tagged_jets_DeepFlav;
      for(const auto& good_jet_Idx : Good_Jets) {
        std::vector<std::string> tag = Get_tag_flavour(good_jet_Idx,
                                                       DeepCSV_b_tag_cut,
                                                       DeepCSV_CvsL_c_tag_cut,
                                                       DeepCSV_CvsB_c_tag_cut,
                                                       DeepFlav_b_tag_cut,
                                                       DeepFlav_CvsL_c_tag_cut,
                                                       DeepFlav_CvsB_c_tag_cut);
        if(tag[0] == "c") good_c_tagged_jets_DeepCSV.push_back(good_jet_Idx); // only DeepFalvour
        if(tag[1] == "c") good_c_tagged_jets_DeepFlav.push_back(good_jet_Idx); // only DeepFalvour
      }
      
      if(good_c_tagged_jets_DeepCSV.size() > 0){
        for(const auto& good_cjet_Idx : good_c_tagged_jets_DeepCSV){
          Fill_tagging_efficiency_histo("Good_Jets_c_tagged_DeepCSV", good_cjet_Idx, weight); 
          if(Jet_hadronFlavour->At(good_cjet_Idx) == 4){
            Fill_tagging_efficiency_histo("Good_true_c_Jets_c_tagged_DeepCSV", good_cjet_Idx, weight); 
          }
          else if(Jet_hadronFlavour->At(good_cjet_Idx) == 5){
            Fill_tagging_efficiency_histo("Good_true_b_Jets_c_tagged_DeepCSV", good_cjet_Idx, weight); 
          }
          else {
            Fill_tagging_efficiency_histo("Good_true_light_Jets_c_tagged_DeepCSV", good_cjet_Idx, weight); 
          }
        }
      } // endif(good_c_tagged_jets_DeepCSV.size() > 0)

      if(good_c_tagged_jets_DeepFlav.size() > 0){
        for(const auto& good_cjet_Idx : good_c_tagged_jets_DeepFlav){
          Fill_tagging_efficiency_histo("Good_Jets_c_tagged_DeepFlav", good_cjet_Idx, weight); 
          if(Jet_hadronFlavour->At(good_cjet_Idx) == 4){
            Fill_tagging_efficiency_histo("Good_true_c_Jets_c_tagged_DeepFlav", good_cjet_Idx, weight); 
          }
          else if(Jet_hadronFlavour->At(good_cjet_Idx) == 5){
            Fill_tagging_efficiency_histo("Good_true_b_Jets_c_tagged_DeepFlav", good_cjet_Idx, weight); 
          }
          else {
            Fill_tagging_efficiency_histo("Good_true_light_Jets_c_tagged_DeepFlav", good_cjet_Idx, weight); 
          }
        }
      } // endif(good_c_tagged_jets_DeepFlav.size() > 0)
    } // endif(Good_Jets.size() > 0)
  } // endif(Z_muon_pair.size() == 2)
  std::cout << oss.str();
}
