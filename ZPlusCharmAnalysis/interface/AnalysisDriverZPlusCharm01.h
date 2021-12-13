#ifndef XPlusCharmAnalysis_ZPlusCharmAnalysis_AnalysisDriverZPlusCharm01_h
#define XPlusCharmAnalysis_ZPlusCharmAnalysis_AnalysisDriverZPlusCharm01_h

#include <vector>

#include <XPlusCharmAnalysis/Core/interface/AnalysisDriverBase.h>
#include <XPlusCharmAnalysis/ZPlusCharmAnalysis/interface/Weights.h>

#include "XPlusCharmAnalysis/ZPlusCharmAnalysis/interface/nlohmann/json.hpp"


// ----- Scale factor reader ----- //
//#include "CondFormats/BTauObjects/interface/BTagCalibration.h"
//#include "CondTools/BTau/interface/BTagCalibrationReader.h"
// without CMSSW / standalone:
#include "BTagCalibrationStandalone.h"
//#include "BTagCalibrationStandalone.cpp"


class AnalysisDriverZPlusCharm01 : public AnalysisDriverBase {
public:
  explicit AnalysisDriverZPlusCharm01(const std::string& outputFilePath = "", const std::string& outputFileMode = "recreate");
  explicit AnalysisDriverZPlusCharm01(const std::string& tfile,
                                const std::string& ttree,
                                const std::string& outputFilePath,
                                const std::string& outputFileMode = "recreate");
  ~AnalysisDriverZPlusCharm01() override {}

  void init() override;
  void analyze() override;
protected:
  std::map<std::string,std::string> read_config();
  bool is_in_lumi_block(nlohmann::json j, std::string run_number, int lumi_number);
  std::unique_ptr<PileupWeightCalculator> PUCalc_;

  TH2* th2_c_tagging_true_light_efficiency_mapping_DeepCSV_;
  TH2* th2_c_tagging_true_light_efficiency_mapping_DeepFlav_;

  TH2* th2_c_tagging_true_c_efficiency_mapping_DeepCSV_;
  TH2* th2_c_tagging_true_c_efficiency_mapping_DeepFlav_;

  TH2* th2_c_tagging_true_b_efficiency_mapping_DeepCSV_;
  TH2* th2_c_tagging_true_b_efficiency_mapping_DeepFlav_;

  std::unique_ptr<BTagCalibrationReader> DeepCSV_true_c_c_tag_reader_;
  std::unique_ptr<BTagCalibrationReader> DeepFlav_true_c_c_tag_reader_;

  std::unique_ptr<BTagCalibrationReader> DeepCSV_true_b_c_tag_reader_;
  std::unique_ptr<BTagCalibrationReader> DeepFlav_true_b_c_tag_reader_;

  std::unique_ptr<BTagCalibrationReader> DeepCSV_true_light_c_tag_reader_;
  std::unique_ptr<BTagCalibrationReader> DeepFlav_true_light_c_tag_reader_;

  nlohmann::json golden_json_;
  float muonPt_min_;
  // ### paper requirements ###
  bool is_MC_analysis_;
  bool with_pileup_reweighting_;
  bool with_c_tag_weights_;
  float muon_iso_tightness_;
  float muon_pt_leading_;
  float muon_pt_subleading_;
  float muon_eta_;
  float muon_Z_margin_;
  float elec_iso_tightness_;
  float elec_pt_leading_;
  float elec_pt_subleading_;
  float elec_eta_;
  float elec_Z_margin_;
  int least_jet_Id_;
  int least_jet_puId_;
  float jet_pt_cut_;
  float jet_eta_cut_;
  float deltaR_cut_;
  float jet_SV_deltaR_cut_;
  float genjet_pt_cut_;
  float genjet_eta_cut_;
  float DeepCSV_b_tag_cut_;
  float DeepCSV_CvsL_c_tag_cut_;
  float DeepCSV_CvsB_c_tag_cut_;
  float DeepFlav_b_tag_cut_;
  float DeepFlav_CvsL_c_tag_cut_;
  float DeepFlav_CvsB_c_tag_cut_;
  size_t c_tag_working_point_;

  void printMuons(const std::string&, const float muonPtMin = -1.);

  std::vector<float> linspace(float, float, size_t );

  void init_kin_histos(const std::string& prefix);
  void init_mass_kin_histos(const std::string& prefix);

  void fill_kin_histos(const std::string& prefix, const double weight, const float pt, const float eta, const float phi);
  void fill_mass_kin_histos(const std::string& prefix, const double weight, const float mass, const float pt, const float eta, const float phi);

  double Get_tagging_weight(const std::vector<size_t>& jet_indices, 
                            const std::vector<size_t>& tagged_jet_indices, 
                            //const std::unique_ptr<BTagCalibrationReader>& reader, 
                            TH2* th2_true_light_efficiency_mapping,
                            TH2* th2_true_c_efficiency_mapping,
                            TH2* th2_true_b_efficiency_mapping
                            );

  std::vector<size_t> Muon_cut_flow(const std::vector<size_t>& muon_indices,
                                    const double weight,
                                    const float muon_iso_tightness,
                                    const float muon_pt_leading, 
                                    const float muon_pt_subleading, 
                                    const float muon_eta_cut);

  std::vector<size_t> Cut_muon_Z_mass_window(const std::vector<size_t>& muon_indices, const float muon_Z_margin);

  void Fill_muon_histograms(const std::string& prefix, size_t muon1Idx, size_t muon2Idx, const double weight, const float muon_Z_margin);

  double DeepCSV_CvsB (const double, const double);
  double DeepCSV_CvsL (const double, const double);
  double DeepFlav_CvsB(const double, const double);
  double DeepFlav_CvsL(const double, const double);
  
  std::vector<size_t> Jet_cut_flow(const std::string& prefix, 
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
                                   const bool do_muon_cleaning); 

  std::string GenJetFlavour(const float, const float); 

  std::vector<size_t> GenJet_sieve(const std::vector<size_t>& genjet_indices,
                                   const size_t genjet_pt_cut,
                                   const size_t genjet_eta_cut);

  void Fill_GenJet_Histograms(const std::string& prefix,
                              const std::vector<size_t>& genjet_indices,
                              const double weight);
  
  std::vector<std::string> Get_tag_flavour(const size_t jet_Idx,
                                           const float DeepCSV_b_tag_cut,
                                           const float DeepCSV_CvsL_c_tag_cut,
                                           const float DeepCSV_CvsB_c_tag_cut,
                                           const float DeepFlav_b_tag_cut,
                                           const float DeepFlav_CvsL_c_tag_cut,
                                           const float DeepFlav_CvsB_c_tag_cut);

  std::string Get_true_hadron_flavour(const size_t jet_Idx);

  size_t Get_leading_jet(const std::vector<size_t>& Jet_indices);
  std::vector<size_t> Match_SV_to_jet(const size_t jet_Idx, const float jet_SV_deltaR_cut);

  void fill_discriminator_histograms(const std::string& prefix,
                                     const float CSV_CvsB,
                                     const float CSV_CvsL,
                                     const float Flav_CvsB,
                                     const float Flav_CvsL,
                                     const double weight);

  void Fill_Jet_histograms(const bool is_MC_analysis,
                           const std::string& prefix, 
                           const std::vector<size_t>& Jet_indices,
                           const double weight,
                           const float jet_SV_deltaR_cut,
                           const float DeepCSV_b_tag_cut,
                           const float DeepCSV_CvsL_c_tag_cut,
                           const float DeepCSV_CvsB_c_tag_cut,
                           const float DeepFlav_b_tag_cut,
                           const float DeepFlav_CvsL_c_tag_cut,
                           const float DeepFlav_CvsB_c_tag_cut);

  void Primary_Vertices(const std::string& prefix, const double weight);

  void paper_analysis(const bool  is_MC_analysis,
                      const double weight,
                      const float muon_iso_tightness, // 0.25 in the paper and 0.15 in the analysis notes
                      const float muon_pt_leading, // 26GeV
                      const float muon_pt_subleading, // 10GeV
                      const float muon_eta, // 2.4
                      const float muon_Z_margin, // +- 20GeV arround Z mass
                      const float elec_iso_tightness, // not described in paper
                      const float elec_pt_leading, // 29GeV
                      const float elec_pt_subleading,// 10GeV
                      const float elec_eta, // 2.4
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
                      const float DeepFlav_CvsB_c_tag_cut); // +- 20GeV arround Z mass
};

#endif
