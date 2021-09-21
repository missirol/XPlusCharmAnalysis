#ifndef XPlusCharmAnalysis_HPlusCharm_AnalysisDriverHggPlusCharm_GENlevel_h
#define XPlusCharmAnalysis_HPlusCharm_AnalysisDriverHggPlusCharm_GENlevel_h

#include <XPlusCharmAnalysis/Core/interface/AnalysisDriverBase.h>
#include <Math/Vector4D.h>
#include <vector>

class AnalysisDriverHggPlusCharm_GENlevel : public AnalysisDriverBase {
public:
  explicit AnalysisDriverHggPlusCharm_GENlevel(const std::string& outputFilePath = "",
                                      const std::string& outputFileMode = "recreate");
  explicit AnalysisDriverHggPlusCharm_GENlevel(const std::string& tfile,
                                      const std::string& ttree,
                                      const std::string& outputFilePath,
                                      const std::string& outputFileMode = "recreate");
  ~AnalysisDriverHggPlusCharm_GENlevel() override {}

  void init() override;
  void analyze() override;

protected:
  float photonPt1_min_;
  float weights[7];
  ROOT::Math::PtEtaPhiMVector photon_4V[3]; //0,1: photons; 2: diphoton

  template <int N>
  struct Photons {
    ROOT::Math::PtEtaPhiMVector p4[N];
    bool isScEtaEB[N];
    bool isScEtaEE[N];
    bool mvaID[N];
    bool electronVeto[N];
    float r9[N];
    uint size;
  };

};

#endif




