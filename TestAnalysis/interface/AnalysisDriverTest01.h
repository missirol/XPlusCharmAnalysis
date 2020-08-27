#ifndef XPlusCharmAnalysis_TestAnalysis_AnalysisDriverTest01_h
#define XPlusCharmAnalysis_TestAnalysis_AnalysisDriverTest01_h

#include <vector>

#include <XPlusCharmAnalysis/Core/interface/AnalysisDriverBase.h>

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
  float muonPt_min_;
  float pt_cut_;
  float eta_cut_;

  void printMuons(const std::string&, const float muonPtMin = -1.);
  void jet_mass(const std::string&);
  void di_lepton_mass(const std::string&, const float pt_cut = -1., const float eta_cut = 2.4);
};

#endif
