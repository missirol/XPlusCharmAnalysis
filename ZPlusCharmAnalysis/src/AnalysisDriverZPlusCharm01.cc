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


// ----- Scale factor reader ----- //
//#include "CondFormats/BTauObjects/interface/BTagCalibration.h"
//#include "CondTools/BTau/interface/BTagCalibrationReader.h"
// without CMSSW / standalone:
#include "XPlusCharmAnalysis/ZPlusCharmAnalysis/interface/BTagCalibrationStandalone.h"
//#include "BTagCalibrationStandalone.cpp"

AnalysisDriverZPlusCharm01::AnalysisDriverZPlusCharm01(const std::string& tfile,
                                           const std::string& ttree,
                                           const std::string& outputFilePath,
                                           const std::string& outputFileMode)
    : AnalysisDriverZPlusCharm01(outputFilePath, outputFileMode) {
  setInputTTree(tfile, ttree);
}

AnalysisDriverZPlusCharm01::AnalysisDriverZPlusCharm01(const std::string& outputFilePath, 
                                           const std::string& outputFileMode)
    : AnalysisDriverBase(outputFilePath, outputFileMode) {}

// pre-event-loop initialization
//   - actions prior to event loop, e.g.
//     creation of output histograms/trees,
//     configuration of global parameters
void AnalysisDriverZPlusCharm01::init() {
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
  addTH1D("config_jet_SV_deltaR_cut"      , {0,1});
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
  std::map<std::string, std::string> config_map = read_config();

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
  jet_SV_deltaR_cut_       = std::stof(config_map["jet_SV_deltaR_cut_"      ]);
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
  oss << "jet_SV_deltaR_cut        = " << jet_SV_deltaR_cut_       << std::endl;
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
  H1("config_jet_SV_deltaR_cut"      )->Fill(0.5, jet_SV_deltaR_cut_           );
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
    // Pile-Up reweighting
    std::string nTrueInt_file = outputFilePath_.substr(0, outputFilePath_.find("out.")) + "nTrueInt.root";
    PUCalc_.reset(
      new PileupWeightCalculator(
        "pileup_hist_2016.root", "pileup", 
        nTrueInt_file, "nTrueInt_hist",
        true, 
        "PileupWeight", false 
      )
    );

    // c-tagging weights
    std::string file_path_c_tagging_efficiency_mapping = "c_tagging_efficiency_mapping.root";

    std::string key_c_tagging_true_c_efficiency_mapping_DeepCSV  = "Good_true_c_Jets_c_tagged_DeepCSV";
    std::string key_c_tagging_true_c_efficiency_mapping_DeepFlav = "Good_true_c_Jets_c_tagged_DeepFlav";

    std::string key_c_tagging_true_b_efficiency_mapping_DeepCSV  = "Good_true_b_Jets_c_tagged_DeepCSV";
    std::string key_c_tagging_true_b_efficiency_mapping_DeepFlav = "Good_true_b_Jets_c_tagged_DeepFlav";

    std::string key_c_tagging_true_light_efficiency_mapping_DeepCSV  = "Good_true_light_Jets_c_tagged_DeepCSV";
    std::string key_c_tagging_true_light_efficiency_mapping_DeepFlav = "Good_true_light_Jets_c_tagged_DeepFlav";

    TFile* tfile_c_tagging_efficiency_mapping = TFile::Open(file_path_c_tagging_efficiency_mapping.c_str());
    if(tfile_c_tagging_efficiency_mapping == nullptr)
    {
      throw std::runtime_error(" -- failed to open TFile with path "+file_path_c_tagging_efficiency_mapping);
    }

    th2_c_tagging_true_c_efficiency_mapping_DeepCSV_ = dynamic_cast<TH2*>(tfile_c_tagging_efficiency_mapping->Get(key_c_tagging_true_c_efficiency_mapping_DeepCSV.c_str()));
    if(th2_c_tagging_true_c_efficiency_mapping_DeepCSV_ == nullptr)
    {
      throw std::runtime_error(" -- target TH2 object (key="+key_c_tagging_true_c_efficiency_mapping_DeepCSV+") not found in input file "+file_path_c_tagging_efficiency_mapping);
    }

    th2_c_tagging_true_c_efficiency_mapping_DeepFlav_ = dynamic_cast<TH2*>(tfile_c_tagging_efficiency_mapping->Get(key_c_tagging_true_c_efficiency_mapping_DeepFlav.c_str()));
    if(th2_c_tagging_true_c_efficiency_mapping_DeepFlav_ == nullptr)
    {
      throw std::runtime_error(" -- target TH2 object (key="+key_c_tagging_true_c_efficiency_mapping_DeepFlav+") not found in input file "+file_path_c_tagging_efficiency_mapping);
    }

    th2_c_tagging_true_b_efficiency_mapping_DeepCSV_ = dynamic_cast<TH2*>(tfile_c_tagging_efficiency_mapping->Get(key_c_tagging_true_b_efficiency_mapping_DeepCSV.c_str()));
    if(th2_c_tagging_true_b_efficiency_mapping_DeepCSV_ == nullptr)
    {
      throw std::runtime_error(" -- target TH2 object (key="+key_c_tagging_true_b_efficiency_mapping_DeepCSV+") not found in input file "+file_path_c_tagging_efficiency_mapping);
    }

    th2_c_tagging_true_b_efficiency_mapping_DeepFlav_ = dynamic_cast<TH2*>(tfile_c_tagging_efficiency_mapping->Get(key_c_tagging_true_b_efficiency_mapping_DeepFlav.c_str()));
    if(th2_c_tagging_true_b_efficiency_mapping_DeepFlav_ == nullptr)
    {
      throw std::runtime_error(" -- target TH2 object (key="+key_c_tagging_true_b_efficiency_mapping_DeepFlav+") not found in input file "+file_path_c_tagging_efficiency_mapping);
    }

    th2_c_tagging_true_light_efficiency_mapping_DeepCSV_ = dynamic_cast<TH2*>(tfile_c_tagging_efficiency_mapping->Get(key_c_tagging_true_light_efficiency_mapping_DeepCSV.c_str()));
    if(th2_c_tagging_true_light_efficiency_mapping_DeepCSV_ == nullptr)
    {
      throw std::runtime_error(" -- target TH2 object (key="+key_c_tagging_true_light_efficiency_mapping_DeepCSV+") not found in input file "+file_path_c_tagging_efficiency_mapping);
    }

    th2_c_tagging_true_light_efficiency_mapping_DeepFlav_ = dynamic_cast<TH2*>(tfile_c_tagging_efficiency_mapping->Get(key_c_tagging_true_light_efficiency_mapping_DeepFlav.c_str()));
    if(th2_c_tagging_true_light_efficiency_mapping_DeepFlav_ == nullptr)
    {
      throw std::runtime_error(" -- target TH2 object (key="+key_c_tagging_true_light_efficiency_mapping_DeepFlav+") not found in input file "+file_path_c_tagging_efficiency_mapping);
    }

    th2_c_tagging_true_c_efficiency_mapping_DeepCSV_ ->SetDirectory(0);
    th2_c_tagging_true_c_efficiency_mapping_DeepFlav_->SetDirectory(0);

    th2_c_tagging_true_b_efficiency_mapping_DeepCSV_ ->SetDirectory(0);
    th2_c_tagging_true_b_efficiency_mapping_DeepFlav_->SetDirectory(0);

    th2_c_tagging_true_light_efficiency_mapping_DeepCSV_ ->SetDirectory(0);
    th2_c_tagging_true_light_efficiency_mapping_DeepFlav_->SetDirectory(0);

    tfile_c_tagging_efficiency_mapping->Close(); 

    // setup calibrations + readers
    BTagCalibration DeepCSV_calib("DeepCSVc_2016LegacySF_V1", "DeepCSVc_2016LegacySF_V1.csv");
    BTagCalibration DeepFlav_calib("DeepJetc_2016LegacySF_V1", "DeepJetc_2016LegacySF_V1.csv");

    //BTagEntry::OperatingPoint working_point;
    auto working_point = BTagEntry::OP_TIGHT;
    if(c_tag_working_point_ == 0) working_point = BTagEntry::OP_LOOSE;
    else if(c_tag_working_point_ == 1) working_point = BTagEntry::OP_MEDIUM;
    else if(c_tag_working_point_ == 2) working_point = BTagEntry::OP_TIGHT;
    else if(c_tag_working_point_ == 3) working_point = BTagEntry::OP_RESHAPING;

    DeepCSV_true_c_c_tag_reader_.reset(
      new BTagCalibrationReader(working_point,  // operating point
                                "central",            // central sys type
                                {"up", "down"})       // other sys types
    );

    DeepCSV_true_c_c_tag_reader_->load(DeepCSV_calib,         // calibration instance
                                BTagEntry::FLAV_C,    // ctag flavour
                                "comb");              // measurement type


    DeepFlav_true_c_c_tag_reader_.reset(
      new BTagCalibrationReader(working_point,  // operating point
                                "central",            // central sys type
                                {"up", "down"})       // other sys types
    );

    DeepFlav_true_c_c_tag_reader_->load(DeepFlav_calib,       // calibration instance
                                 BTagEntry::FLAV_C,    // ctag flavour
                                 "comb");              // measurement type


    DeepCSV_true_b_c_tag_reader_.reset(
      new BTagCalibrationReader(working_point,  // operating point
                                "central",            // central sys type
                                {"up", "down"})       // other sys types
    );
    DeepCSV_true_b_c_tag_reader_->load(DeepCSV_calib,         // calibration instance
                                BTagEntry::FLAV_B,    // ctag flavour
                                "TnP");              // measurement type

    DeepFlav_true_b_c_tag_reader_.reset(
      new BTagCalibrationReader(working_point,  // operating point
                                "central",            // central sys type
                                {"up", "down"})       // other sys types
    );
    DeepFlav_true_b_c_tag_reader_->load(DeepFlav_calib,       // calibration instance
                                 BTagEntry::FLAV_B,    // ctag flavour
                                 "TnP");              // measurement type


    DeepCSV_true_light_c_tag_reader_.reset(
      new BTagCalibrationReader(working_point,  // operating point
                                "central",            // central sys type
                                {"up", "down"})       // other sys types
    );
    DeepCSV_true_light_c_tag_reader_->load(DeepCSV_calib,         // calibration instance
                                BTagEntry::FLAV_UDSG,    // ctag flavour
                                "incl");              // measurement type

    DeepFlav_true_light_c_tag_reader_.reset(
      new BTagCalibrationReader(working_point,  // operating point
                                "central",            // central sys type
                                {"up", "down"})       // other sys types
    );
    DeepFlav_true_light_c_tag_reader_->load(DeepFlav_calib,       // calibration instance
                                 BTagEntry::FLAV_UDSG,    // ctag flavour
                                 "incl");              // measurement type
  }

  // ----- Pile-Up ----- //
  addTH1D("Pileup_nTrueInt", linspace(0, 100, 101));
  addTH1D("Pileup_nTrueInt_PUreweighted", linspace(0, 100, 101));
  addTH1D("Pileup_weight", linspace(0, 2, 101));

  // ----- c-tagging ----- //
  addTH1D("Scale_Factors", linspace(0, 2, 101));
  addTH2D("Scale_Factors_vs_pt" , linspace(0, 2, 101), linspace(0, 500, 101));
  addTH2D("Scale_Factors_vs_eta", linspace(0, 2, 101), linspace(-1*jet_eta_cut_, jet_eta_cut_, 101));
  addTH1D("C_Tagging_weight", linspace(0, 2, 101));
  addTH2D("C_Tagging_weight_vs_amount_of_c_tagged_jets", linspace(0, 2, 101), linspace(0, 21, 22));
  addTH1D("Is_leading_jet_c_tagged", linspace(0,2,3));
  
  addTH1D("All_weights", linspace(-1000000000, 1000000000, 1001));

  // ----- paper analysis histograms ----- //
  // hierarchy:
  //    * boson: Z, Higgs, ...
  //    * event flavour: Data, light, c, cc, b, none
  //    * channel: muon, electron
  //    * additional information: after_muon_cuts, after_jet_cuts, leading_jet, c_tagged, leading_c_tagged)
  //    * object: lepton1, lepton2, lepton_plus, ... , Z, jet, PV, good_PV
  //    * observable: mass, pt, eta, phi, amount_per_event

  std::vector<std::string> bosons = {"Z"};
  std::vector<std::string> event_flavours = {"Data", "none", "b", "c", "cc", "light"};
  std::vector<std::string> channels = {"MuCh"}; // {"MuCh", "ElCh"}
  std::vector<std::string> add_infos = {"before_any_cut",
                                        "after_muon_cuts",
                                        "before_Z_mass_window",
                                        "after_Z_mass_window",
                                        "before_jet_cuts", 
                                        "after_jet_Id_cut", 
                                        "after_jet_puId_cut",
                                        "after_jet_eta_cut",      
                                        "after_jet_pt_cut",       
                                        "after_jet_deltaRmuon_cut",
                                        "after_jet_cuts", 
                                        "leading_jet", 
                                        "c_tagged_jets", 
                                        "leading_c_tagged_jet"}; 

  for(const auto& boson : bosons) {
    for(const auto& event_flavour : event_flavours) {
      for(const auto& channel : channels) {
        for(const auto& add_info : add_infos) {
          std::string prefix = boson + "_" + event_flavour + "_" + channel + "_" + add_info + "_";

          // ----- lepton part ----- //
          addTH1D(prefix + "lepton1_pt",       linspace(   0, 250, 101));
          addTH1D(prefix + "lepton1_eta",      linspace(-2.5, 2.5, 101));
          addTH1D(prefix + "lepton1_phi",      linspace(  -4,   4, 101));
          addTH1D(prefix + "lepton2_pt",       linspace(   0, 250, 101));
          addTH1D(prefix + "lepton2_eta",      linspace(-2.5, 2.5, 101));
          addTH1D(prefix + "lepton2_phi",      linspace(  -4,   4, 101));
          addTH1D(prefix + "lepton_plus_pt",   linspace(   0, 250, 101));
          addTH1D(prefix + "lepton_plus_eta",  linspace(-2.5, 2.5, 101));
          addTH1D(prefix + "lepton_plus_phi",  linspace(  -4,   4, 101));
          addTH1D(prefix + "lepton_minus_pt",  linspace(   0, 250, 101));
          addTH1D(prefix + "lepton_minus_eta", linspace(-2.5, 2.5, 101));
          addTH1D(prefix + "lepton_minus_phi", linspace(  -4,   4, 101));
          addTH1D(prefix + "Z_mass",           linspace(  70, 110, 101));
          addTH1D(prefix + "Z_pt",             linspace(   0, 500, 101));
          addTH1D(prefix + "Z_eta",            linspace(  -6,   6, 101));
          addTH1D(prefix + "Z_phi",            linspace(  -4,   4, 101));

          addTH1D(prefix + "muon_amount_per_event", linspace(0, 10, 11));

          // ----- primary vertex ----- //
          addTH1D(prefix + "PV_amount_per_event", linspace(0, 121, 122));
          addTH1D(prefix + "good_PV_amount_per_event", linspace(0, 121, 122));

          // ------ gen jets ----- //
          addTH1D(prefix + "genjet_amount_per_event",          linspace(0, 21, 22));
          addTH1D(prefix + "cgenjet_amount_per_event",     linspace(0, 21, 22));
          addTH1D(prefix + "bgenjet_amount_per_event",     linspace(0, 21, 22));
          addTH1D(prefix + "lightgenjet_amount_per_event", linspace(0, 21, 22));

          addTH1D(prefix + "goodgenjet_amount_per_event",      linspace(0, 21, 22));
          addTH1D(prefix + "goodcgenjet_amount_per_event",     linspace(0, 21, 22));
          addTH1D(prefix + "goodbgenjet_amount_per_event",     linspace(0, 21, 22));
          addTH1D(prefix + "goodlightgenjet_amount_per_event", linspace(0, 21, 22));

          init_mass_kin_histos(prefix + "genjet");
          init_mass_kin_histos(prefix + "cgenjet");
          init_mass_kin_histos(prefix + "bgenjet");
          init_mass_kin_histos(prefix + "lightgenjet");

          init_mass_kin_histos(prefix + "goodgenjet");
          init_mass_kin_histos(prefix + "goodcgenjet");
          init_mass_kin_histos(prefix + "goodbgenjet");
          init_mass_kin_histos(prefix + "goodlightgenjet");

          // ----- jets ----- //
          addTH1D(prefix + "jet_hadronFlavour", linspace(0, 21, 22));
          addTH1D(prefix + "jet_amount_per_event", linspace(0, 21, 22));

          // ----- jet discriminators ----- //
          addTH1D(prefix + "jet" + "_DeepCSV_CvsB", linspace(-1, 1, 201));
          addTH1D(prefix + "jet" + "_DeepCSV_CvsL", linspace(-1, 1, 201));
          addTH1D(prefix + "jet" + "_DeepFlav_CvsB", linspace(0, 1, 101));
          addTH1D(prefix + "jet" + "_DeepFlav_CvsL", linspace(0, 1, 101));

          addTH2D(prefix + "jet" + "_DeepCSV_CvsL_CvsB", linspace(0, 1, 101), linspace(0, 1, 101));
          addTH2D(prefix + "jet" + "_DeepFlav_CvsL_CvsB", linspace(0, 1, 101), linspace(0, 1, 101));

          // ----- jet kinematics ----- //
          init_mass_kin_histos(prefix + "jet");

          init_mass_kin_histos(prefix + "SV");

          // ----- with true flavour ----- //
          std::vector<std::string> true_flavs = {"true_b",
                                                 "true_c",
                                                 "true_other"};

          for(const auto& true_flav : true_flavs) {
            // ----- jet discriminators ----- //
            addTH1D(prefix + true_flav + "_jet" + "_DeepCSV_CvsB", linspace(-1, 1, 201));
            addTH1D(prefix + true_flav + "_jet" + "_DeepCSV_CvsL", linspace(-1, 1, 201));
            addTH1D(prefix + true_flav + "_jet" + "_DeepFlav_CvsB", linspace(0, 1, 101));
            addTH1D(prefix + true_flav + "_jet" + "_DeepFlav_CvsL", linspace(0, 1, 101));

            addTH2D(prefix + true_flav + "_jet" + "_DeepCSV_CvsL_CvsB",  linspace(0, 1, 101), linspace(0, 1, 101));
            addTH2D(prefix + true_flav + "_jet" + "_DeepFlav_CvsL_CvsB", linspace(0, 1, 101), linspace(0, 1, 101));

            // ----- jet kinematics ----- //
            init_mass_kin_histos(prefix + true_flav + "_jet");

            init_mass_kin_histos(prefix + true_flav + "_SV");

          }

          // ----- with tags ----- //
          std::vector<std::string> tags = {"DeepCSV_tag_b",
                                           "DeepCSV_tag_c",
                                           "DeepCSV_tag_other",
                                           "DeepFlav_tag_b",
                                           "DeepFlav_tag_c",
                                           "DeepFlav_tag_other"};

          for(const auto& tag : tags) {
            // ----- jet discriminators ----- //
            addTH1D(prefix + tag + "_jet" + "_DeepCSV_CvsB", linspace(-1, 1, 201));
            addTH1D(prefix + tag + "_jet" + "_DeepCSV_CvsL", linspace(-1, 1, 201));
            addTH1D(prefix + tag + "_jet" + "_DeepFlav_CvsB", linspace(0, 1, 101));
            addTH1D(prefix + tag + "_jet" + "_DeepFlav_CvsL", linspace(0, 1, 101));

            addTH2D(prefix + tag + "_jet" + "_DeepCSV_CvsL_CvsB",  linspace(0, 1, 101), linspace(0, 1, 101));
            addTH2D(prefix + tag + "_jet" + "_DeepFlav_CvsL_CvsB", linspace(0, 1, 101), linspace(0, 1, 101));

            // ----- jet kinematics ----- //
            init_mass_kin_histos(prefix + tag + "_jet");

            init_mass_kin_histos(prefix + tag + "_SV");

          }

          // ----- with true flavour and tags ----- //
          for(const auto& true_flav : true_flavs) {
            for(const auto& tag : tags) {
              // ----- jet discriminators ----- //
              addTH1D(prefix + true_flav + "_" + tag + "_jet" + "_DeepCSV_CvsB", linspace(-1, 1, 201));
              addTH1D(prefix + true_flav + "_" + tag + "_jet" + "_DeepCSV_CvsL", linspace(-1, 1, 201));
              addTH1D(prefix + true_flav + "_" + tag + "_jet" + "_DeepFlav_CvsB", linspace(0, 1, 101));
              addTH1D(prefix + true_flav + "_" + tag + "_jet" + "_DeepFlav_CvsL", linspace(0, 1, 101));

              addTH2D(prefix + true_flav + "_" + tag + "_jet" + "_DeepCSV_CvsL_CvsB",  linspace(0, 1, 101), linspace(0, 1, 101));
              addTH2D(prefix + true_flav + "_" + tag + "_jet" + "_DeepFlav_CvsL_CvsB", linspace(0, 1, 101), linspace(0, 1, 101));

              // ----- jet kinematics ----- //
              init_mass_kin_histos(prefix + true_flav + "_" + tag + "_jet");

              init_mass_kin_histos(prefix + true_flav + "_" + tag + "_SV");

            }
          }
        } // endfor(const auto& add_info : add_infos)
      } // endfor(const auto& channel : channels)
    } // endfor(const auto& event_flavour: event_flavours)
  } // endfor(const auto& boson : bosons)
  std::cout << oss.str();
}

// event analysis: function executed inside the event loop
void AnalysisDriverZPlusCharm01::analyze() {
  std::ostringstream oss;

  bool analyze_this_event = true;
  
  if (!is_MC_analysis_) {
    auto const run(*value_ptr<uint>("run", true));
    auto const luminosityBlock(*value_ptr<uint>("luminosityBlock", true));
    analyze_this_event = is_in_lumi_block(golden_json_, std::to_string(run), luminosityBlock);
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
    paper_analysis(is_MC_analysis_,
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
                   jet_SV_deltaR_cut_,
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

std::map<std::string,std::string> AnalysisDriverZPlusCharm01::read_config() {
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
    std::cerr << "\e[1;33m" << "Couldn't open config file." << "\e[0m" << "\n";
  }
  return constants_mapping; 
}

bool AnalysisDriverZPlusCharm01::is_in_lumi_block(nlohmann::json j, std::string run_number, int lumi_number) {
  bool output = false;
  for(auto& el : j.items()) {
    if(run_number.c_str() != el.key()) continue;
    for(const auto& range : el.value()){
      if(lumi_number < range.at(0)) continue;
      if(lumi_number > range.at(1)) continue;
      output = true;
    }
  }
  return output;
}


void AnalysisDriverZPlusCharm01::printMuons(const std::string& collectionName, const float minPt) {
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


std::vector<float> AnalysisDriverZPlusCharm01::linspace(float start, float end, size_t num_steps) {
  float step_size = (end - start)/(num_steps - 1);
  std::vector<float> return_vec;
  for(size_t i = 0; i < num_steps; ++i) {
    return_vec.push_back(start + i*step_size);
  }
  return return_vec;
}

void AnalysisDriverZPlusCharm01::init_kin_histos(const std::string& prefix) {
      addTH1D(prefix + "_pt",   linspace(0, 500, 101));
      addTH1D(prefix + "_eta",  linspace(-6, 6, 101));
      addTH1D(prefix + "_phi",  linspace(-4, 4, 101));
}

void AnalysisDriverZPlusCharm01::init_mass_kin_histos(const std::string& prefix) {
      addTH1D(prefix + "_mass", linspace(0, 100, 101));
      init_kin_histos(prefix);
}

void AnalysisDriverZPlusCharm01::fill_kin_histos( const std::string& prefix, const double weight, const float pt, const float eta, const float phi) {
  H1(prefix + "_pt") ->Fill(pt, weight);
  H1(prefix + "_eta")->Fill(eta, weight);
  H1(prefix + "_phi")->Fill(phi, weight);
}

void AnalysisDriverZPlusCharm01::fill_mass_kin_histos( const std::string& prefix, const double weight, const float mass, const float pt, const float eta, const float phi) {
  H1(prefix + "_mass")->Fill(mass, weight);
  fill_kin_histos(prefix, weight, pt, eta, phi);
}

double AnalysisDriverZPlusCharm01::Get_tagging_weight(const std::vector<size_t>& jet_indices, 
                                                      const std::vector<size_t>& tagged_jet_indices, 
                                                      //const std::unique_ptr<BTagCalibrationReader>& reader, 
                                                      TH2* th2_true_light_efficiency_mapping,
                                                      TH2* th2_true_c_efficiency_mapping,
                                                      TH2* th2_true_b_efficiency_mapping
                                                     ) {
  auto const* Jet_pt   (array_ptr<float>("Jet_pt" , true));
  auto const* Jet_eta  (array_ptr<float>("Jet_eta", true));
  auto const* Jet_hadronFlavour (array_ptr<int>("Jet_hadronFlavour", true));

  double propability_data = 1;
  double propability_mc = 1;

  for(const auto& jet_idx : jet_indices) {
    if(tagged_jet_indices.empty()){
      propability_data = 0;
      propability_mc   = 0;
      break;
    } 
    else {

      double scale_factor;
      double efficiency;

      if(Jet_hadronFlavour->At(jet_idx) == 4) {
        scale_factor = DeepFlav_true_c_c_tag_reader_->eval_auto_bounds(
          "central",
          BTagEntry::FLAV_C,
          Jet_eta->At(jet_idx),
          Jet_pt->At(jet_idx)
        );
        efficiency = th2_true_c_efficiency_mapping->GetBinContent(th2_true_c_efficiency_mapping->FindBin(Jet_eta->At(jet_idx), Jet_pt->At(jet_idx)));
      } 
      else if(Jet_hadronFlavour->At(jet_idx) == 5) {
        scale_factor = DeepFlav_true_b_c_tag_reader_->eval_auto_bounds(
          "central",
          BTagEntry::FLAV_B,
          Jet_eta->At(jet_idx),
          Jet_pt->At(jet_idx)
        );
        efficiency = th2_true_b_efficiency_mapping->GetBinContent(th2_true_b_efficiency_mapping->FindBin(Jet_eta->At(jet_idx), Jet_pt->At(jet_idx)));
      }
      else {
        scale_factor = DeepFlav_true_light_c_tag_reader_->eval_auto_bounds(
          "central",
          BTagEntry::FLAV_UDSG,
          Jet_eta->At(jet_idx),
          Jet_pt->At(jet_idx)
        );
        efficiency = th2_true_light_efficiency_mapping->GetBinContent(th2_true_light_efficiency_mapping->FindBin(Jet_eta->At(jet_idx), Jet_pt->At(jet_idx)));
      }

      H1("Scale_Factors")->Fill(scale_factor);
      H2("Scale_Factors_vs_pt" )->Fill(scale_factor, Jet_pt ->At(jet_idx));
      H2("Scale_Factors_vs_eta")->Fill(scale_factor, Jet_eta->At(jet_idx));

      // tagged propability
      if(std::find(tagged_jet_indices.begin(), tagged_jet_indices.end(), jet_idx) != tagged_jet_indices.end()) {
        propability_data = propability_data * efficiency * scale_factor;
        propability_mc   = propability_mc   * efficiency;
      }
      // not tagged propability
      else {
        propability_data = propability_data * (1 - efficiency * scale_factor);
        propability_mc   = propability_mc   * (1 - efficiency);
      }
    }
  }

  double tag_weight = propability_data / propability_mc;
  return tag_weight;
}


// ----- Muon selection ----- //
std::vector<size_t> AnalysisDriverZPlusCharm01::Muon_cut_flow(const std::vector<size_t>& muon_indices,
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
  return better_muons;
}



// ----- Mass window ----- //
std::vector<size_t> AnalysisDriverZPlusCharm01::Cut_muon_Z_mass_window( const std::vector<size_t>& muon_indices, const float muon_Z_margin) {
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
void AnalysisDriverZPlusCharm01::Fill_muon_histograms(const std::string& prefix,
                                                      const size_t muon1Idx, 
                                                      const size_t muon2Idx, 
                                                      const double weight, 
                                                      const float muon_Z_margin) {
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
    fill_kin_histos(prefix + "lepton1", weight, Muon1pt, Muon1eta, Muon1phi);
    fill_kin_histos(prefix + "lepton2", weight, Muon2pt, Muon2eta, Muon2phi);
    if(Muon1charge > 0) {
      fill_kin_histos(prefix + "lepton_plus", weight, Muon1pt, Muon1eta, Muon1phi);
    }else if(Muon1charge < 0) {
      fill_kin_histos(prefix + "lepton_minus", weight, Muon1pt, Muon1eta, Muon1phi);
    }

    if(Muon2charge > 0) {
      fill_kin_histos(prefix + "lepton_plus", weight, Muon2pt, Muon2eta, Muon2phi);
    }else if(Muon2charge < 0) {
      fill_kin_histos(prefix + "lepton_minus", weight, Muon2pt, Muon2eta, Muon2phi);
    }
    fill_mass_kin_histos(prefix + "Z", weight, muon_pair_p4.M(), muon_pair_p4.Pt(), muon_pair_p4.Eta(), muon_pair_p4.Phi());
  }
}

double AnalysisDriverZPlusCharm01::DeepCSV_CvsB(const double Pc, const double Pb_bb) {
  if(Pc < 0 || Pb_bb < 0) return -1;
  else return Pc/(Pc+Pb_bb);
}

double AnalysisDriverZPlusCharm01::DeepCSV_CvsL(const double Pc, const double Pb_bb) {
  if(Pc < 0 || Pb_bb < 0) {
    return -1;
  } else {
    double Pudsg = 1 - Pc - Pb_bb;
    return Pc/(Pc+Pudsg);
  }
}

double AnalysisDriverZPlusCharm01::DeepFlav_CvsB(const double Pc, const double Pb_bb_lepb) {
  return Pc/(Pc+Pb_bb_lepb);
}

double AnalysisDriverZPlusCharm01::DeepFlav_CvsL(const double Pc, const double Pb_bb_lepb) {
  double Pudsg = 1 - Pc - Pb_bb_lepb;
  return Pc/(Pc+Pudsg);
}



// ----- Jet selection ----- //
std::vector<size_t> AnalysisDriverZPlusCharm01::Jet_cut_flow(const std::string& prefix, 
                                                             const std::vector<size_t>& Jet_indices,
                                                             const size_t leading_signal_muon_Idx,
                                                             const size_t sub_leading_signal_muon_Idx,
                                                             const double weight,
                                                             const int least_jet_Id,
                                                             const int least_jet_puId,
                                                             const float jet_pt_cut,
                                                             const float jet_eta_cut,
                                                             const float deltaR_cut,
                                                             const bool fill_histograms,
                                                             const bool do_muon_cleaning) {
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
    bool pass_puId;
    if(jet_pt < 50.) pass_puId = (jet_puId >= least_jet_puId); // recommendation from https://twiki.cern.ch/twiki/bin/viewauth/CMS/PileupJetID
    else pass_puId = true;
    bool pass_jet_eta_cut = std::abs(jet_eta) < jet_eta_cut;
    bool pass_jet_pt_cut  = jet_pt > jet_pt_cut;

    // muon cleaning
    bool intersec_signal_muon = false;
    if(do_muon_cleaning) {
      float const     leading_signal_muon_eta = (muon_eta->At(    leading_signal_muon_Idx));
      float const sub_leading_signal_muon_eta = (muon_eta->At(sub_leading_signal_muon_Idx));    
      float const     leading_signal_muon_phi = (muon_phi->At(    leading_signal_muon_Idx));
      float const sub_leading_signal_muon_phi = (muon_phi->At(sub_leading_signal_muon_Idx));    
      float const     leading_deltaR = sqrt(utils::deltaR2(jet_eta, jet_phi,     leading_signal_muon_eta,     leading_signal_muon_phi));
      float const sub_leading_deltaR = sqrt(utils::deltaR2(jet_eta, jet_phi, sub_leading_signal_muon_eta, sub_leading_signal_muon_phi));
      if(leading_deltaR < deltaR_cut || sub_leading_deltaR < deltaR_cut) {
        intersec_signal_muon = true;
      } else {
        intersec_signal_muon = false;
      }
    }
    
    bool intersec_muons = intersec_signal_muon;
    
    // check all cuts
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

  if(fill_histograms == true){
    // fill histograms for cut flow
    std::string obj_obs = "jet_amount_per_event";
    H1(prefix + "before_jet_cuts"         + "_" + obj_obs)->Fill(vec_jet_passed_0_cuts.size(), weight);
    H1(prefix + "after_jet_Id_cut"   + "_" + obj_obs)->Fill(vec_jet_passed_1_cuts.size(), weight);
    H1(prefix + "after_jet_puId_cut" + "_" + obj_obs)->Fill(vec_jet_passed_2_cuts.size(), weight);
    H1(prefix + "after_jet_eta_cut"        + "_" + obj_obs)->Fill(vec_jet_passed_3_cuts.size(), weight);
    H1(prefix + "after_jet_pt_cut"         + "_" + obj_obs)->Fill(vec_jet_passed_4_cuts.size(), weight);
    H1(prefix + "after_jet_deltaRmuon_cut" + "_" + obj_obs)->Fill(vec_jet_passed_5_cuts.size(), weight);
  }
  return vec_jet_passed_5_cuts;
}

// ----- Define event flavour ----- //
std::string AnalysisDriverZPlusCharm01::GenJetFlavour(const float genjet_pt_cut, const float genjet_eta_cut) {
  std::ostringstream oss;
  auto const  nGenJet             (*value_ptr<uint>("nGenJet" , true));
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

std::vector<size_t> AnalysisDriverZPlusCharm01::GenJet_sieve(const std::vector<size_t>& genjet_indices,
                                                             const size_t genjet_pt_cut,
                                                             const size_t genjet_eta_cut) {
  //auto const  nGenJet   (*value_ptr<uint>("nGenJet", true));
  //auto const* GenJet_hadronFlavour(array_ptr<unsigned char> ("GenJet_hadronFlavour" , true));
  auto const* GenJet_eta(array_ptr<float>("GenJet_eta", true));
  auto const* GenJet_pt (array_ptr<float>("GenJet_pt" , true));
    
  std::vector<size_t> good_genjet_indices;

  for(const auto& genjet_Idx : genjet_indices) {
      if(std::abs(GenJet_eta->At(genjet_Idx)) > genjet_eta_cut) continue;
      if(GenJet_pt->At(genjet_Idx) < genjet_pt_cut) continue;
      good_genjet_indices.push_back(genjet_Idx);
  }
  return good_genjet_indices;
}

void AnalysisDriverZPlusCharm01::Fill_GenJet_Histograms(const std::string& prefix,
                                                        const std::vector<size_t>& genjet_indices,
                                                        const double weight) {
  auto const  nGenJet    (*value_ptr<uint>("nGenJet",     true));
  auto const* GenJet_mass(array_ptr<float>("GenJet_mass", true));
  auto const* GenJet_pt  (array_ptr<float>("GenJet_pt"  , true));
  auto const* GenJet_phi (array_ptr<float>("GenJet_phi" , true));
  auto const* GenJet_eta (array_ptr<float>("GenJet_eta" , true));

  auto const* GenJet_hadronFlavour(array_ptr<unsigned char> ("GenJet_hadronFlavour" , true));
  
  size_t n_c_genjets = 0;
  size_t n_b_genjets = 0;
  size_t n_light_genjets = 0;
  size_t n_good_c_genjets = 0;
  size_t n_good_b_genjets = 0;
  size_t n_good_light_genjets = 0;

  for(size_t genjet_Idx = 0; genjet_Idx < nGenJet; ++genjet_Idx) {
    fill_mass_kin_histos(prefix + "genjet", 
                         weight,
                         GenJet_mass->At(genjet_Idx), GenJet_pt->At(genjet_Idx), GenJet_eta->At(genjet_Idx), GenJet_phi->At(genjet_Idx));
    if(GenJet_hadronFlavour->At(genjet_Idx) == 4) {
        ++n_c_genjets;
        fill_mass_kin_histos(prefix + "cgenjet",
                             weight,
                             GenJet_mass->At(genjet_Idx), GenJet_pt->At(genjet_Idx), GenJet_eta->At(genjet_Idx), GenJet_phi->At(genjet_Idx));
    }else if(GenJet_hadronFlavour->At(genjet_Idx) == 5) {
        ++n_b_genjets;
        fill_mass_kin_histos(prefix + "bgenjet",
                             weight,
                             GenJet_mass->At(genjet_Idx), GenJet_pt->At(genjet_Idx), GenJet_eta->At(genjet_Idx), GenJet_phi->At(genjet_Idx));
    } else {
        ++n_light_genjets;
        fill_mass_kin_histos(prefix + "lightgenjet",
                             weight,
                             GenJet_mass->At(genjet_Idx), GenJet_pt->At(genjet_Idx), GenJet_eta->At(genjet_Idx), GenJet_phi->At(genjet_Idx));
    }
  }
  for(const auto& genjet_Idx: genjet_indices) {
    fill_mass_kin_histos(prefix + "goodgenjet", 
                         weight,
                         GenJet_mass->At(genjet_Idx), GenJet_pt->At(genjet_Idx), GenJet_eta->At(genjet_Idx), GenJet_phi->At(genjet_Idx));
    if(GenJet_hadronFlavour->At(genjet_Idx) == 4) {
        ++n_good_c_genjets;
        fill_mass_kin_histos(prefix + "goodcgenjet",
                             weight,
                             GenJet_mass->At(genjet_Idx), GenJet_pt->At(genjet_Idx), GenJet_eta->At(genjet_Idx), GenJet_phi->At(genjet_Idx));
    }else if(GenJet_hadronFlavour->At(genjet_Idx) == 5) {
        ++n_good_b_genjets;
        fill_mass_kin_histos(prefix + "goodbgenjet",
                             weight,
                             GenJet_mass->At(genjet_Idx), GenJet_pt->At(genjet_Idx), GenJet_eta->At(genjet_Idx), GenJet_phi->At(genjet_Idx));
    } else {
        ++n_good_light_genjets;
        fill_mass_kin_histos(prefix + "goodlightgenjet",
                             weight,
                             GenJet_mass->At(genjet_Idx), GenJet_pt->At(genjet_Idx), GenJet_eta->At(genjet_Idx), GenJet_phi->At(genjet_Idx));
    }
  }

  H1(prefix + "genjet_amount_per_event"         )->Fill(nGenJet              ,weight);
  H1(prefix + "goodgenjet_amount_per_event"     )->Fill(genjet_indices.size(),weight);

  H1(prefix + "cgenjet_amount_per_event"    )->Fill(n_c_genjets    ,weight);
  H1(prefix + "bgenjet_amount_per_event"    )->Fill(n_b_genjets    ,weight);
  H1(prefix + "lightgenjet_amount_per_event")->Fill(n_light_genjets,weight);

  H1(prefix + "goodcgenjet_amount_per_event"    )->Fill(n_good_c_genjets    ,weight);
  H1(prefix + "goodbgenjet_amount_per_event"    )->Fill(n_good_b_genjets    ,weight);
  H1(prefix + "goodlightgenjet_amount_per_event")->Fill(n_good_light_genjets,weight);

}


// ----- Jet tagging ----- //
std::vector<std::string> AnalysisDriverZPlusCharm01::Get_tag_flavour(const size_t jet_Idx,
                                                                     const float DeepCSV_b_tag_cut,
                                                                     const float DeepCSV_CvsL_c_tag_cut,
                                                                     const float DeepCSV_CvsB_c_tag_cut,
                                                                     const float DeepFlav_b_tag_cut,
                                                                     const float DeepFlav_CvsL_c_tag_cut,
                                                                     const float DeepFlav_CvsB_c_tag_cut) {
  auto const* Jet_btagDeepB     (array_ptr<float>("Jet_btagDeepB"     , true)); 
  auto const* Jet_btagDeepC     (array_ptr<float>("Jet_btagDeepC"     , true)); 
  auto const* Jet_btagDeepFlavB (array_ptr<float>("Jet_btagDeepFlavB" , true)); 
  auto const* Jet_btagDeepFlavC (array_ptr<float>("Jet_btagDeepFlavC" , true)); 
  
  double btagDeep_CvsB = DeepCSV_CvsB(Jet_btagDeepC->At(jet_Idx), Jet_btagDeepB->At(jet_Idx));
  double btagDeep_CvsL = DeepCSV_CvsL(Jet_btagDeepC->At(jet_Idx), Jet_btagDeepB->At(jet_Idx));
  double btagDeepFlav_CvsB = DeepFlav_CvsB(Jet_btagDeepFlavC->At(jet_Idx), Jet_btagDeepFlavB->At(jet_Idx));
  double btagDeepFlav_CvsL = DeepFlav_CvsL(Jet_btagDeepFlavC->At(jet_Idx), Jet_btagDeepFlavB->At(jet_Idx));

  bool DeepCSV_b_tag  = Jet_btagDeepB->At(jet_Idx)     > DeepCSV_b_tag_cut;
  bool DeepFlav_b_tag = Jet_btagDeepFlavB->At(jet_Idx) > DeepFlav_b_tag_cut;
  bool DeepCSV_c_tag  = btagDeep_CvsL     > DeepCSV_CvsL_c_tag_cut  && btagDeep_CvsB     > DeepCSV_CvsB_c_tag_cut;
  bool DeepFlav_c_tag = btagDeepFlav_CvsL > DeepFlav_CvsL_c_tag_cut && btagDeepFlav_CvsB > DeepFlav_CvsB_c_tag_cut;


  std::string CSV_tag;
  if(DeepCSV_b_tag) CSV_tag = "b";
  else if(DeepCSV_c_tag) CSV_tag = "c";
  else CSV_tag = "other";

  std::string Flav_tag;
  if(DeepFlav_b_tag) Flav_tag = "b";
  else if(DeepFlav_c_tag) Flav_tag = "c";
  else Flav_tag = "other";

  std::vector<std::string> output = {CSV_tag, Flav_tag};
  return output;
}


std::string AnalysisDriverZPlusCharm01::Get_true_hadron_flavour(const size_t jet_Idx) {
  auto const* Jet_hadronFlavour (array_ptr<int>("Jet_hadronFlavour"   , true));

  if(Jet_hadronFlavour->At(jet_Idx) == 5) return "b";
  else if(Jet_hadronFlavour->At(jet_Idx) == 4) return "c";
  else return "other";
}

// ----- leading Jet ----- //
size_t AnalysisDriverZPlusCharm01::Get_leading_jet(const std::vector<size_t>& Jet_indices) {
  auto const* Jet_pt      (array_ptr<float>("Jet_pt"   , true)); 

  size_t leading_jet = Jet_indices[0];

  for( const auto& jet_Idx : Jet_indices) {
    if(Jet_pt->At(jet_Idx) <= Jet_pt->At(leading_jet)) continue;
    leading_jet = jet_Idx;
  } // does not catch the case if two have exactly the same pt
    // if this happens, the leading jet stays the same jet

  return leading_jet;
}


std::vector<size_t> AnalysisDriverZPlusCharm01::Match_SV_to_jet(const size_t jet_Idx, const float jet_SV_deltaR_cut) {
  auto const* Jet_eta(array_ptr<float>("Jet_eta", true)); 
  auto const* Jet_phi(array_ptr<float>("Jet_phi", true)); 
  
  auto const* SV_eta (array_ptr<float>("SV_eta" , true)); 
  auto const* SV_phi (array_ptr<float>("SV_phi" , true)); 

  auto const nSV(*value_ptr<uint>("nSV", true));

  float const jet_eta = Jet_eta->At(jet_Idx);
  float const jet_phi = Jet_phi->At(jet_Idx);

  std::vector<std::pair<size_t,float>> matching_SVs;
  for(size_t SV_Idx = 0; SV_Idx < nSV; ++SV_Idx) {
    float const jet_SV_deltaR = sqrt(utils::deltaR2(jet_eta, jet_phi, SV_eta->At(SV_Idx), SV_phi->At(SV_Idx)));
    if(jet_SV_deltaR < jet_SV_deltaR_cut) {
        std::pair<size_t,float> tmp_pair(SV_Idx,jet_SV_deltaR);
        matching_SVs.push_back(tmp_pair);
    }
  }

  std::vector<size_t> only_SV_indices;

  if(matching_SVs.empty()) {
    return only_SV_indices;
  } else {
    std::sort(matching_SVs.begin(), // sort secondary vertices for deltaR to the jet, small to large deltaR
              matching_SVs.end(),
              []( std::pair<size_t,float> a, std::pair<size_t,float> b) {return std::get<1>(a) < std::get<1>(b);}
    );

    for(const auto& matching_SV: matching_SVs) {
      only_SV_indices.push_back(std::get<0>(matching_SV));
    }
    return only_SV_indices;
  }
}

// ----- Discriminator Histograms ----- //
void AnalysisDriverZPlusCharm01::fill_discriminator_histograms(const std::string& prefix,
                                                               const float CSV_CvsB,
                                                               const float CSV_CvsL,
                                                               const float Flav_CvsB,
                                                               const float Flav_CvsL,
                                                               const double weight) {
  H1(prefix + "_DeepCSV_CvsB")      ->Fill(CSV_CvsB, weight);
  H1(prefix + "_DeepCSV_CvsL")      ->Fill(CSV_CvsL, weight);
  H1(prefix + "_DeepFlav_CvsB")     ->Fill(Flav_CvsB, weight);
  H1(prefix + "_DeepFlav_CvsL")     ->Fill(Flav_CvsL, weight);
  H2(prefix + "_DeepCSV_CvsL_CvsB") ->Fill(CSV_CvsL, CSV_CvsB, weight);
  H2(prefix + "_DeepFlav_CvsL_CvsB")->Fill(Flav_CvsL, Flav_CvsB, weight);
}


// ----- Jet Histograms ----- //
void AnalysisDriverZPlusCharm01::Fill_Jet_histograms(const bool is_MC_analysis,
                                                     const std::string& prefix,
                                                     const std::vector<size_t>& Jet_indices,
                                                     const double weight,
                                                     const float jet_SV_deltaR_cut,
                                                     const float DeepCSV_b_tag_cut,
                                                     const float DeepCSV_CvsL_c_tag_cut,
                                                     const float DeepCSV_CvsB_c_tag_cut,
                                                     const float DeepFlav_b_tag_cut,
                                                     const float DeepFlav_CvsL_c_tag_cut,
                                                     const float DeepFlav_CvsB_c_tag_cut) {
  auto const* Jet_mass(array_ptr<float>("Jet_mass", true)); 
  auto const* Jet_pt  (array_ptr<float>("Jet_pt"  , true)); 
  auto const* Jet_eta (array_ptr<float>("Jet_eta" , true)); 
  auto const* Jet_phi (array_ptr<float>("Jet_phi" , true)); 
  
  auto const* SV_mass(array_ptr<float>("SV_mass", true)); 
  auto const* SV_pt  (array_ptr<float>("SV_pt"  , true)); 
  auto const* SV_eta (array_ptr<float>("SV_eta" , true)); 
  auto const* SV_phi (array_ptr<float>("SV_phi" , true)); 

  auto const* Jet_btagDeepB    (array_ptr<float>("Jet_btagDeepB"    , true)); 
  auto const* Jet_btagDeepC    (array_ptr<float>("Jet_btagDeepC"    , true)); 
  auto const* Jet_btagDeepFlavB(array_ptr<float>("Jet_btagDeepFlavB", true)); 
  auto const* Jet_btagDeepFlavC(array_ptr<float>("Jet_btagDeepFlavC", true)); 

  
  for( const auto& jet_Idx: Jet_indices) {
      float sv_mass = -1.0; // put these values out of range if there is no secondary vertex
      float sv_pt   = -1.0; // put these values out of range if there is no secondary vertex
      float sv_eta  = -6.0; // put these values out of range if there is no secondary vertex
      float sv_phi  = -6.0; // put these values out of range if there is no secondary vertex
    if(!Match_SV_to_jet(jet_Idx, jet_SV_deltaR_cut).empty()) { // set values if there is a matching SV
      size_t SV_Idx = Match_SV_to_jet(jet_Idx, jet_SV_deltaR_cut)[0]; 
      sv_mass = SV_mass->At(SV_Idx);
      sv_pt   = SV_pt  ->At(SV_Idx);
      sv_eta  = SV_eta ->At(SV_Idx);
      sv_phi  = SV_phi ->At(SV_Idx);
    }

    fill_mass_kin_histos(prefix + "jet", 
                         weight,
                         Jet_mass->At(jet_Idx), Jet_pt->At(jet_Idx), Jet_eta->At(jet_Idx), Jet_phi ->At(jet_Idx));

    fill_mass_kin_histos(prefix + "SV", 
                         weight,
                         sv_mass, sv_pt, sv_eta,sv_phi);

    // ----- discriminators ----- //
    double btagDeep_CvsB = DeepCSV_CvsB(Jet_btagDeepC->At(jet_Idx), Jet_btagDeepB->At(jet_Idx));
    double btagDeep_CvsL = DeepCSV_CvsL(Jet_btagDeepC->At(jet_Idx), Jet_btagDeepB->At(jet_Idx));
    double btagDeepFlav_CvsB = DeepFlav_CvsB(Jet_btagDeepFlavC->At(jet_Idx), Jet_btagDeepFlavB->At(jet_Idx));
    double btagDeepFlav_CvsL = DeepFlav_CvsL(Jet_btagDeepFlavC->At(jet_Idx), Jet_btagDeepFlavB->At(jet_Idx));

    fill_discriminator_histograms(prefix + "jet", 
                                  btagDeep_CvsB, btagDeep_CvsL, 
                                  btagDeepFlav_CvsB, btagDeepFlav_CvsL,
                                  weight);

    // ----- fill histos for tagging ----- //
    std::vector<std::string> jet_tags = Get_tag_flavour(jet_Idx, // [0]: DeepCSV tag; [1]: DeepFlav
                                                        DeepCSV_b_tag_cut,
                                                        DeepCSV_CvsL_c_tag_cut,
                                                        DeepCSV_CvsB_c_tag_cut,
                                                        DeepFlav_b_tag_cut,
                                                        DeepFlav_CvsL_c_tag_cut,
                                                        DeepFlav_CvsB_c_tag_cut);

    fill_mass_kin_histos(prefix + "DeepCSV_tag_" + jet_tags[0] + "_" + "jet", 
                         weight,
                         Jet_mass->At(jet_Idx), 
                         Jet_pt  ->At(jet_Idx), 
                         Jet_eta ->At(jet_Idx), 
                         Jet_phi ->At(jet_Idx));

    fill_mass_kin_histos(prefix + "DeepCSV_tag_" + jet_tags[0] + "_" + "SV", 
                         weight,
                         sv_mass, 
                         sv_pt  , 
                         sv_eta , 
                         sv_phi );

    fill_mass_kin_histos(prefix + "DeepFlav_tag_" + jet_tags[1] + "_" + "jet", 
                         weight,
                         Jet_mass->At(jet_Idx), 
                         Jet_pt  ->At(jet_Idx), 
                         Jet_eta ->At(jet_Idx), 
                         Jet_phi ->At(jet_Idx));

    fill_mass_kin_histos(prefix + "DeepFlav_tag_" + jet_tags[1] + "_" + "SV", 
                         weight,
                         sv_mass, 
                         sv_pt  , 
                         sv_eta , 
                         sv_phi );

    // ----- MC jet hadron flavour ----- //        
    if(is_MC_analysis) {
      std::string true_hadr_flav = "true_" + Get_true_hadron_flavour(jet_Idx);

      fill_discriminator_histograms(prefix + true_hadr_flav + "_" + "jet", 
                                    btagDeep_CvsB, btagDeep_CvsL, 
                                    btagDeepFlav_CvsB, btagDeepFlav_CvsL,
                                    weight);

      fill_mass_kin_histos(prefix + true_hadr_flav + "_" + "jet", 
                           weight,
                           Jet_mass->At(jet_Idx), 
                           Jet_pt  ->At(jet_Idx), 
                           Jet_eta ->At(jet_Idx), 
                           Jet_phi ->At(jet_Idx));

      fill_mass_kin_histos(prefix + true_hadr_flav + "_" + "SV", 
                           weight,
                           sv_mass, 
                           sv_pt  , 
                           sv_eta , 
                           sv_phi );

      // ----- fill histos for hadron flavour and tagging ----- //
      fill_discriminator_histograms(prefix + true_hadr_flav + "_" + "DeepCSV_tag" + "_" + jet_tags[0] + "_" + "jet", 
                                    btagDeep_CvsB, btagDeep_CvsL, 
                                    btagDeepFlav_CvsB, btagDeepFlav_CvsL,
                                    weight);

      fill_mass_kin_histos(prefix + true_hadr_flav + "_" + "DeepCSV_tag" + "_"  + jet_tags[0] + "_" + "jet", 
                           weight,
                           Jet_mass->At(jet_Idx), 
                           Jet_pt  ->At(jet_Idx), 
                           Jet_eta ->At(jet_Idx), 
                           Jet_phi ->At(jet_Idx));

      fill_mass_kin_histos(prefix + true_hadr_flav + "_" + "DeepCSV_tag" + "_"  + jet_tags[0] + "_" + "SV", 
                           weight,
                           sv_mass, 
                           sv_pt  , 
                           sv_eta , 
                           sv_phi );

      fill_discriminator_histograms(prefix + true_hadr_flav + "_" + "DeepFlav_tag" + "_" + jet_tags[1] + "_" + "jet", 
                                    btagDeep_CvsB, btagDeep_CvsL, 
                                    btagDeepFlav_CvsB, btagDeepFlav_CvsL,
                                    weight);

      fill_mass_kin_histos(prefix + true_hadr_flav + "_" + "DeepFlav_tag" + "_"  + jet_tags[1] + "_" + "jet", 
                           weight,
                           Jet_mass->At(jet_Idx), 
                           Jet_pt  ->At(jet_Idx), 
                           Jet_eta ->At(jet_Idx), 
                           Jet_phi ->At(jet_Idx));

      fill_mass_kin_histos(prefix + true_hadr_flav + "_" + "DeepFlav_tag" + "_"  + jet_tags[1] + "_" + "SV", 
                           weight,
                           sv_mass, 
                           sv_pt  , 
                           sv_eta , 
                           sv_phi );
    }
  }
}

void AnalysisDriverZPlusCharm01::Primary_Vertices(const std::string& prefix, const double weight) {
  auto const PV_npvs    (*value_ptr<int>("PV_npvs"    , true));
  auto const PV_npvsGood(*value_ptr<int>("PV_npvsGood", true));
  H1(prefix + "PV_amount_per_event"     )->Fill(PV_npvs, weight);
  H1(prefix + "good_PV_amount_per_event")->Fill(PV_npvsGood, weight);
}

// ----- The main analysis function ----- //
void AnalysisDriverZPlusCharm01::paper_analysis(const bool  is_MC_analysis,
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
                                          const float jet_SV_deltaR_cut,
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
  auto const nMuon(*value_ptr<uint>("nMuon", true));
  std::vector<size_t> Muon_indices; 
  for(size_t i = 0; i < nMuon; ++i) {
    Muon_indices.push_back(i);
  }
  
  // ----- get jet indices ----- //
  auto const nJet(*value_ptr<uint>("nJet", true));
  std::vector<size_t> Jet_indices; 
  for(size_t i = 0; i < nJet; ++i) {
    Jet_indices.push_back(i);
  }

  if(is_MC_analysis == true) {
    // ----- get gen jet indices ----- //
    auto const nGenJet(*value_ptr<uint>("nGenJet", true));
    std::vector<size_t> GenJet_indices; 
    for(size_t i = 0; i < nGenJet; ++i) {
      GenJet_indices.push_back(i);
    }

    // ----- good gen jets ----- //
    std::vector<size_t> GoodGenJet_indices = GenJet_sieve(GenJet_indices,
                                                          genjet_pt_cut,
                                                          genjet_eta_cut);

    // ----- gen jet histograms ----- //
    Fill_GenJet_Histograms(bos_flav_ch + "before_any_cut" + "_",
                           GoodGenJet_indices,
                           weight);
  }

  H1(bos_flav_ch + "before_any_cut" + "_" + "jet" + "_" + "amount_per_event")->Fill(Jet_indices.size(), weight);

  // ----- Muon selection for Z boson ----- //
  std::vector<size_t> Good_muons = Muon_cut_flow(Muon_indices,
                                                 weight,
                                                 muon_iso_tightness,
                                                 muon_pt_leading, 
                                                 muon_pt_subleading, 
                                                 muon_eta_cut);

  H1(bos_flav_ch + "after_muon_cuts" + "_" + "muon_amount_per_event")->Fill(Good_muons.size(), weight);
  H1(bos_flav_ch + "after_muon_cuts" + "_" + "jet_amount_per_event")->Fill(Jet_indices.size(), weight);

  std::vector<size_t> Good_muon_pair;
  std::vector<size_t> Z_muon_pair;
  if(Good_muons.size() == 2){
    Good_muon_pair = Good_muons;
    //H1(event_flavour + "_event_Muon_pair_counter")->Fill(0., weight);
    Fill_muon_histograms(bos_flav_ch + "before_Z_mass_window" + "_", Good_muon_pair[0], Good_muon_pair[1], weight, muon_Z_margin);
    Z_muon_pair = Cut_muon_Z_mass_window(Good_muon_pair, muon_Z_margin);
    if(Z_muon_pair.size() == 2) {
      //H1(event_flavour + "_event_Muon_pair_counter")->Fill(1., weight);
      Fill_muon_histograms(bos_flav_ch + "after_Z_mass_window" + "_", Z_muon_pair[0], Z_muon_pair[1], weight, muon_Z_margin);
      Primary_Vertices(bos_flav_ch + "after_Z_mass_window" + "_", weight);
      H1(bos_flav_ch + "after_Z_mass_window" + "_" + "jet_amount_per_event")->Fill(Jet_indices.size(), weight);
    }
  }

  // ----- Combine jets with Z event selection ----- //
  if(Z_muon_pair.size() == 2) {
    size_t leading_signal_muon_Idx  = Z_muon_pair[0];
    size_t sub_leading_signal_muon_Idx  = Z_muon_pair[1];
    std::string accompanying_boson = "Z";

    H1(bos_flav_ch + "before_jet_cuts" + "_" + "jet_amount_per_event")->Fill(Jet_indices.size(), weight);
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
                                                 true,
                                                 true); 

    // ----- hadron flavour distribution plots ----- //
    if(is_MC_analysis) {
      auto const* Jet_hadronFlavour (array_ptr<int>("Jet_hadronFlavour",true));
      for(const auto& jet_Idx: Jet_indices) {
        H1(bos_flav_ch + "before_jet_cuts" + "_" + "jet_hadronFlavour")->Fill(Jet_hadronFlavour->At(jet_Idx), weight);
      }
      for(const auto& jet_Idx: Good_Jets) {
        H1(bos_flav_ch + "after_jet_cuts" + "_" + "jet_hadronFlavour")->Fill(Jet_hadronFlavour->At(jet_Idx), weight);
      }
    }

    if(Good_Jets.size() > 0) {
      H1(bos_flav_ch + "after_jet_cuts" + "_" + "jet_amount_per_event")->Fill(Good_Jets.size(), weight);
      Fill_muon_histograms(bos_flav_ch + "after_jet_cuts" + "_", Z_muon_pair[0], Z_muon_pair[1], weight, muon_Z_margin);
      // ----- fill jet histograms after requirements ----- //
      Fill_Jet_histograms(is_MC_analysis, 
                          bos_flav_ch + "after_jet_cuts" + "_",
                          Good_Jets,
                          weight,
                          jet_SV_deltaR_cut,
                          DeepCSV_b_tag_cut,
                          DeepCSV_CvsL_c_tag_cut,
                          DeepCSV_CvsB_c_tag_cut,
                          DeepFlav_b_tag_cut,
                          DeepFlav_CvsL_c_tag_cut,
                          DeepFlav_CvsB_c_tag_cut);
      
      // ----- fill leading jet histograms ----- //
      std::vector<size_t> leading_jet_Idx = {Get_leading_jet(Good_Jets)};
      Fill_Jet_histograms(is_MC_analysis, 
                          bos_flav_ch + "leading_jet" + "_",
                          leading_jet_Idx,
                          weight,
                          jet_SV_deltaR_cut,
                          DeepCSV_b_tag_cut,
                          DeepCSV_CvsL_c_tag_cut,
                          DeepCSV_CvsB_c_tag_cut,
                          DeepFlav_b_tag_cut,
                          DeepFlav_CvsL_c_tag_cut,
                          DeepFlav_CvsB_c_tag_cut);
      
      // ----- get jet tag ----- //
      std::vector<size_t> good_c_tagged_jets;
      for(const auto& good_jet_Idx : Good_Jets) {
          std::vector<std::string> tag = Get_tag_flavour(good_jet_Idx,
                                                         DeepCSV_b_tag_cut,
                                                         DeepCSV_CvsL_c_tag_cut,
                                                         DeepCSV_CvsB_c_tag_cut,
                                                         DeepFlav_b_tag_cut,
                                                         DeepFlav_CvsL_c_tag_cut,
                                                         DeepFlav_CvsB_c_tag_cut);
        if(tag[1] == "c") good_c_tagged_jets.push_back(good_jet_Idx); // only DeepFalvour
      }

      if(good_c_tagged_jets.size() > 0){


        double c_tagging_weight = 1;
        if(with_c_tag_weights_ == true){
          c_tagging_weight = Get_tagging_weight(Good_Jets, good_c_tagged_jets,// DeepFlav_c_tag_reader_,
                                                th2_c_tagging_true_light_efficiency_mapping_DeepFlav_,
                                                th2_c_tagging_true_c_efficiency_mapping_DeepFlav_,
                                                th2_c_tagging_true_b_efficiency_mapping_DeepFlav_
                                                );
        }
        //std::cout << "c_tagging_weight: " << c_tagging_weight << std::endl;
        //std::cout << "weight*c_tagging_weight: " << weight*c_tagging_weight << std::endl;
        H1("C_Tagging_weight")->Fill(c_tagging_weight);
        H2("C_Tagging_weight_vs_amount_of_c_tagged_jets")->Fill(c_tagging_weight, good_c_tagged_jets.size());
        H1("All_weights")->Fill(weight*c_tagging_weight);

        H1(bos_flav_ch + "c_tagged_jets" + "_" + "jet_amount_per_event")->Fill(good_c_tagged_jets.size(), weight*c_tagging_weight);
        Fill_muon_histograms(bos_flav_ch + "c_tagged_jets" + "_", Z_muon_pair[0], Z_muon_pair[1], weight*c_tagging_weight, muon_Z_margin);
        // ----- fill c-tagged jet histograms ----- //
        Fill_Jet_histograms(is_MC_analysis, 
                            bos_flav_ch + "c_tagged_jets" + "_",
                            good_c_tagged_jets,
                            weight*c_tagging_weight,
                            jet_SV_deltaR_cut,
                            DeepCSV_b_tag_cut,
                            DeepCSV_CvsL_c_tag_cut,
                            DeepCSV_CvsB_c_tag_cut,
                            DeepFlav_b_tag_cut,
                            DeepFlav_CvsL_c_tag_cut,
                            DeepFlav_CvsB_c_tag_cut);
        
        // ----- fill leading c-tagged jet histograms ----- //
        std::vector<size_t> leading_c_tagged_jet_Idx = {Get_leading_jet(good_c_tagged_jets)};
        if(leading_jet_Idx == leading_c_tagged_jet_Idx) {
          H1("Is_leading_jet_c_tagged")->Fill(1.5, weight*c_tagging_weight);
        } else {
          H1("Is_leading_jet_c_tagged")->Fill(0.5, weight*c_tagging_weight);
        }

        Fill_Jet_histograms(is_MC_analysis, 
                            bos_flav_ch + "leading_c_tagged_jet" + "_",
                            leading_c_tagged_jet_Idx,
                            weight*c_tagging_weight,
                            jet_SV_deltaR_cut,
                            DeepCSV_b_tag_cut,
                            DeepCSV_CvsL_c_tag_cut,
                            DeepCSV_CvsB_c_tag_cut,
                            DeepFlav_b_tag_cut,
                            DeepFlav_CvsL_c_tag_cut,
                            DeepFlav_CvsB_c_tag_cut);
      } // endif(good_c_tagged_jets.size() > 0)
    } // endif(Good_Jets.size() > 0)
  } // endif(Z_muon_pair.size() == 2)
  std::cout << oss.str();
}
