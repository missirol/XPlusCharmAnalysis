#ifndef XPlusCharmAnalysis_HPlusCharm_AnalysisDriverHggPlusCharmGENLevel_h
#define XPlusCharmAnalysis_HPlusCharm_AnalysisDriverHggPlusCharmGENLevel_h

#include <XPlusCharmAnalysis/Core/interface/AnalysisDriverBase.h>
#include <Math/Vector4D.h>
#include <vector>

class AnalysisDriverHggPlusCharmGENLevel : public AnalysisDriverBase {
public:
  explicit AnalysisDriverHggPlusCharmGENLevel(const std::string& outputFilePath = "",
                                      const std::string& outputFileMode = "recreate");
  explicit AnalysisDriverHggPlusCharmGENLevel(const std::string& tfile,
                                      const std::string& ttree,
                                      const std::string& outputFilePath,
                                      const std::string& outputFileMode = "recreate");
  ~AnalysisDriverHggPlusCharmGENLevel() override {}

  void init() override;
  void analyze() override;

protected:
  float photonPt1_min_;
  ROOT::Math::PtEtaPhiMVector photon_4V[3]; //0,1: photons; 2: diphoton

  template <int N>
  struct Photons {
    bool isScEtaEB[N];
    bool isScEtaEE[N];
    bool mvaID[N];
    bool electronVeto[N];
    float r9[N];
    uint size;
  };

};

#endif