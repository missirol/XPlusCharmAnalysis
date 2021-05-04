#ifndef XPlusCharmAnalysis_TestAnalysis_AnalysisDriverTest01_h
#define XPlusCharmAnalysis_TestAnalysis_AnalysisDriverTest01_h

#include <vector>

#include <XPlusCharmAnalysis/Core/interface/AnalysisDriverBase.h>
#include <XPlusCharmAnalysis/TestAnalysis/interface/Weights.h>

class AnalysisDriverTest01 : public AnalysisDriverBase {
public:
  explicit AnalysisDriverTest01(const std::string& outputFilePath = "", const std::string& outputFileMode = "recreate");
  explicit AnalysisDriverTest01(const std::string& tfile,
                                const std::string& ttree,
                                const std::string& outputFilePath,
                                const std::string& outputFileMode = "recreate");
  ~AnalysisDriverTest01() override {}

  void init() override;
  void analyze() override;
protected:
  std::map<std::string,std::string> read_config();
  std::unique_ptr<PileupWeightCalculator> PUCalc_;

  //TTree* TestTree_;
  int B_event_flavour_;
  double B_Z_x_;
  double B_Z_y_;
  double B_Z_z_;
  double B_Z_phi_;
  double B_Z_theta_;
  double B_Z_eta_;
  double B_Z_pt_;
  double B_Z_mass_;
  size_t B_nJet_;
  double B_Jet_x_[20];
  double B_Jet_y_[20];
  double B_Jet_z_[20];
  double B_Jet_phi_[20];
  double B_Jet_theta_[20];
  double B_Jet_eta_[20];
  double B_Jet_pt_[20];
  double B_Jet_mass_[20];
  int B_Jet_hadron_flavour_[20];

  //TFile* TestFile_ = new TFile("TestFile.root", "RECREATE");

  float muonPt_min_;
  // ### paper requirements ###
  bool is_MC_analysis_;
  bool with_pileup_reweighting_;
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

  void printMuons(const std::string&, const float muonPtMin = -1.);
  std::vector<float> linspace(float, float, size_t );
  void fill_kin_histos(std::string prefix, const double weight, const float pt, const float eta, const float phi);
  void fill_mass_kin_histos(std::string prefix, const double weight, const float mass, const float pt, const float eta, const float phi);

  std::vector<size_t> Marinos_Muon_cut_flow(std::string event_flavour,
                                            std::vector<size_t> muon_indices,
                                            const double weight,
                                            const float muon_iso_tightness,
                                            const float muon_pt_leading, 
                                            const float muon_pt_subleading, 
                                            const float muon_eta_cut);

  std::vector<size_t> Cut_muon_Z_mass_window(std::vector<size_t> muon_indices, const float muon_Z_margin);

  void Fill_muon_histograms(std::string event_flavour, size_t muon1Idx, size_t muon2Idx, const double weight, const float muon_Z_margin);

  double DeepCSV_CvsB (double, double);
  double DeepCSV_CvsL (double, double);
  double DeepFlav_CvsB(double, double);
  double DeepFlav_CvsL(double, double);
  
  std::vector<size_t> Jet_cut_flow(std::string accompanying_boson,
                                   std::string event_flavour, 
                                   std::vector<size_t> Jet_indices,
                                   size_t leading_signal_muon_Idx,
                                   size_t sub_leading_signal_muon_Idx,
                                   const double weight,
                                   const int least_jet_Id,
                                   const int least_jet_puId,
                                   const float jet_pt_cut,
                                   const float jet_eta_cut,
                                   const float deltaR_cut); 
  std::string GenJetFlavour(const float, const float); 
  
  void Fill_Jet_histograms(bool is_MC_analysis,
                           std::string accompanying_boson,
                           std::string event_flavour, 
                           std::vector<size_t> Jet_indices,
                           const double weight,
                           float DeepCSV_b_tag_cut,
                           float DeepCSV_CvsL_c_tag_cut,
                           float DeepCSV_CvsB_c_tag_cut,
                           float DeepFlav_b_tag_cut,
                           float DeepFlav_CvsL_c_tag_cut,
                           float DeepFlav_CvsB_c_tag_cut);
  
  void MC_Jet_analysis(std::string accompanying_boson,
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
                       float DeepFlav_CvsB_c_tag_cut); 
  
  void Data_Jet_analysis(std::string accompanying_boson,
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
                         float DeepFlav_CvsB_c_tag_cut); 



  void Primary_Vertices(std::string accompanying_boson,
                        std::string event_flavour,
                        const double weight);
  void Fill_branches(std::string event_flavour,
                                         std::vector<size_t> muon_indices,
                                         std::vector<size_t> Jet_indices);
  //void jet_mass(const std::string&);
  //void di_lepton_mass(const std::string&, const float pt_cut = -1., const float eta_cut = 2.4);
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
                      const float genjet_pt_cut,
                      const float genjet_eta_cut,
                      float DeepCSV_b_tag_cut,
                      float DeepCSV_CvsL_c_tag_cut,
                      float DeepCSV_CvsB_c_tag_cut,
                      float DeepFlav_b_tag_cut,
                      float DeepFlav_CvsL_c_tag_cut,
                      float DeepFlav_CvsB_c_tag_cut); // +- 20GeV arround Z mass
};

#endif
