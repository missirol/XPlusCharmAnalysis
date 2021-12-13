#ifndef XPlusCharmAnalysis_ZPlusCharmAnalysis_AnalysisDriverTaggingEfficiency_h
#define XPlusCharmAnalysis_ZPlusCharmAnalysis_AnalysisDriverTaggingEfficiency_h

#include <vector>

#include <XPlusCharmAnalysis/Core/interface/AnalysisDriverBase.h>
#include <XPlusCharmAnalysis/ZPlusCharmAnalysis/interface/Weights.h>
#include <XPlusCharmAnalysis/ZPlusCharmAnalysis/interface/AnalysisDriverZPlusCharm01.h>

#include "XPlusCharmAnalysis/ZPlusCharmAnalysis/interface/nlohmann/json.hpp"

class AnalysisDriverTaggingEfficiency01 : public AnalysisDriverZPlusCharm01 {
public:
  explicit AnalysisDriverTaggingEfficiency01(const std::string& outputFilePath = "", const std::string& outputFileMode = "recreate");
  explicit AnalysisDriverTaggingEfficiency01(const std::string& tfile,
                                             const std::string& ttree,
                                             const std::string& outputFilePath,
                                             const std::string& outputFileMode = "recreate");
  ~AnalysisDriverTaggingEfficiency01() override {}

  void init() override;
  void analyze() override;
protected:
  std::map<std::string,std::string> read_config();
  bool is_in_lumi_block(nlohmann::json j, std::string run_number, int lumi_number);
  std::unique_ptr<PileupWeightCalculator> PUCalc_;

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
  float genjet_pt_cut_;
  float genjet_eta_cut_;
  float DeepCSV_b_tag_cut_;
  float DeepCSV_CvsL_c_tag_cut_;
  float DeepCSV_CvsB_c_tag_cut_;
  float DeepFlav_b_tag_cut_;
  float DeepFlav_CvsL_c_tag_cut_;
  float DeepFlav_CvsB_c_tag_cut_;
  size_t c_tag_working_point_;

  void Fill_tagging_efficiency_histo(const std::string& histo_key,
                                     const size_t jet_index,
                                     const double weight);

  void tagging_efficiency_analysis(const bool  is_MC_analysis,
                                   const double weight,
                                   const float muon_iso_tightness,
                                   const float muon_pt_leading, 
                                   const float muon_pt_subleading,
                                   const float muon_eta,
                                   const float muon_Z_margin,
                                   const float elec_iso_tightness,
                                   const float elec_pt_leading,
                                   const float elec_pt_subleading,
                                   const float elec_eta,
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
                                   const float DeepFlav_CvsB_c_tag_cut);
};

#endif
