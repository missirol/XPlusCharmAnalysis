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


class Lepton_pair : public AnalysisDriverBase {
public:
  int lepton1Idx;
  int lepton2Idx;
  float lepton1pt;
  float lepton2pt;
  float lepton1eta;
  float lepton2eta;
  float lepton1phi;
  float lepton2phi;
protected:
  float invariant_mass;
  invariant_mass = sqrt(2 * lepton1pt * lepton2pt * (cosh(lepton1eta - lepton2eta) - cos(lepton1phi - lepton2phi));
  float phi;
  phi = (lepton1phi + lepton2phi)%(2*M_PI);
  // theta = 2*arctan(exp(-eta)
  // eta = -ln(tan(theta/2))
  float eta;
  float theta;
  theta = (2 * arctan(exp(-1 * lepton1eta)) + 2 * arctan(exp(-1 * lepton2eta)))%(2 * M_PI);
  eta = -ln(tan(theta/2));
  
}
#endif
