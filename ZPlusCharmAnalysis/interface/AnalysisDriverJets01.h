#ifndef XPlusCharmAnalysis_ZPlusCharmAnalysis_AnalysisDriverJets01_h
#define XPlusCharmAnalysis_ZPlusCharmAnalysis_AnalysisDriverJets01_h

#include <vector>

#include <XPlusCharmAnalysis/Core/interface/AnalysisDriverBase.h>
#include <XPlusCharmAnalysis/ZPlusCharmAnalysis/interface/Weights.h>

class AnalysisDriverJets01 : public AnalysisDriverBase {
public:
  explicit AnalysisDriverJets01(const std::string& outputFilePath = "", const std::string& outputFileMode = "recreate");
  explicit AnalysisDriverJets01(const std::string& tfile,
                                const std::string& ttree,
                                const std::string& outputFilePath,
                                const std::string& outputFileMode = "recreate");
  ~AnalysisDriverJets01() override {}

  void init() override;
  void analyze() override;
protected:
  std::map<std::string,std::string> read_config();
  std::unique_ptr<PileupWeightCalculator> PUCalc_;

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

  std::vector<float> linspace(float, float, size_t );
  void fill_kin_histos(std::string prefix, const double weight, const float pt, const float eta, const float phi);
  void fill_mass_kin_histos(std::string prefix, const double weight, const float mass, const float pt, const float eta, const float phi);


  double DeepCSV_CvsB (double, double);
  double DeepCSV_CvsL (double, double);
  double DeepFlav_CvsB(double, double);
  double DeepFlav_CvsL(double, double);
  
  std::vector<size_t> Jet_cut_flow(std::string event_type,
                                   std::string event_flavour, 
                                   std::vector<size_t> Jet_indices,
                                   std::vector<size_t> Muon_indices,
                                   std::vector<size_t> Electron_indices,
                                   const double weight,
                                   const int least_jet_Id,
                                   const int least_jet_puId,
                                   const float jet_pt_cut,
                                   const float jet_eta_cut,
                                   const float deltaR_cut); 
  std::string GenJetFlavour(const float, const float); 
  
  void Fill_Jet_histograms(bool is_MC_analysis,
                           std::string event_type,
                           std::string event_flavour, 
                           std::vector<size_t> Jet_indices,
                           const double weight);
  
  void MC_Jet_analysis(std::string event_type,
                       std::string event_flavour,
                       std::vector<size_t> Jet_indices,
                       std::vector<size_t> Muon_indices,
                       std::vector<size_t> Electron_indices,
                       const double weight,
                       const int least_jet_Id,
                       const int least_jet_puId,
                       const float jet_pt_cut,
                       const float jet_eta_cut,
                       const float deltaR_cut); 
  
  void Data_Jet_analysis(std::string event_type,
                         std::vector<size_t> Jet_indices,
                         std::vector<size_t> Muon_indices,
                         std::vector<size_t> Electron_indices,
                         const double weight,
                         const int least_jet_Id,
                         const int least_jet_puId,
                         const float jet_pt_cut,
                         const float jet_eta_cut,
                         const float deltaR_cut); 


  void Primary_Vertices(std::string event_type,
                        std::string event_flavour,
                        const double weight);

  //void jet_mass(const std::string&);
  //void di_lepton_mass(const std::string&, const float pt_cut = -1., const float eta_cut = 2.4);
  void jet_analysis(const bool  is_MC_analysis,
                    const double weight,
                    const float muon_iso_tightness, // 0.25 in the paper and 0.15 in the analysis notes
                    const float muon_pt_leading, // 26GeV
                    const float muon_pt_subleading, // 10GeV
                    const float muon_eta, // 2.4
                    const float elec_iso_tightness, // not described in paper
                    const float elec_pt_leading, // 29GeV
                    const float elec_pt_subleading,// 10GeV
                    const float elec_eta, // 2.4
                    const int   least_jet_Id,
                    const int   least_jet_puId,
                    const float jet_pt_cut,
                    const float jet_eta_cut,
                    const float deltaR_cut,
                    const float genjet_pt_cut,
                    const float genjet_eta_cut); 
};

#endif
