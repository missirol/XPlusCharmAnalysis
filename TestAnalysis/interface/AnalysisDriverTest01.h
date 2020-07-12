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

  void printMuons(const std::string&, const float muonPtMin = -1.);
};

#endif
