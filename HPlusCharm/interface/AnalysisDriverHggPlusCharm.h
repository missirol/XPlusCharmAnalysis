#ifndef XPlusCharmAnalysis_HPlusCharm_AnalysisDriverHggPlusCharm_h
#define XPlusCharmAnalysis_HPlusCharm_AnalysisDriverHggPlusCharm_h

#include <XPlusCharmAnalysis/Core/interface/AnalysisDriverBase.h>
#include <Math/Vector4D.h>
#include <vector>

class AnalysisDriverHggPlusCharm : public AnalysisDriverBase {
public:
  explicit AnalysisDriverHggPlusCharm(const std::string& outputFilePath = "",
                                      const std::string& outputFileMode = "recreate");
  explicit AnalysisDriverHggPlusCharm(const std::string& tfile,
                                      const std::string& ttree,
                                      const std::string& outputFilePath,
                                      const std::string& outputFileMode = "recreate");
  ~AnalysisDriverHggPlusCharm() override {}

  void init() override;
  void analyze() override;

protected:
  float photonPt1_min_;
  float photonPt2_min_;
  float diphotonMass_min_;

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

  std::vector<float> linvec(float const, float const, uint const) const;
  void bookHistos_diphoton(std::string const&);
  void fillHistos_diphoton(std::string const&, Photons<16> const&, uint const, uint const, float const);

  bool hasGoodPhotonPair(Photons<16> const&, uint&, uint&, bool const requireID = false) const;
};

#endif
