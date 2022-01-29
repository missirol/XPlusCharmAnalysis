#ifndef XPlusCharmAnalysis_FlavourTagging_AnalysisDriverSVTagger_h
#define XPlusCharmAnalysis_FlavourTagging_AnalysisDriverSVTagger_h

#include <XPlusCharmAnalysis/Core/interface/AnalysisDriverBase.h>
#include <Math/Vector4D.h>
#include <vector>

class AnalysisDriverSVTagger : public AnalysisDriverBase {
public:
  explicit AnalysisDriverSVTagger(const std::string& outputFilePath = "",
                                  const std::string& outputFileMode = "recreate");
  explicit AnalysisDriverSVTagger(const std::string& tfile,
                                  const std::string& ttree,
                                  const std::string& outputFilePath,
                                  const std::string& outputFileMode = "recreate");
  ~AnalysisDriverSVTagger() override {}

  void init() override;
  void analyze() override;

protected:
  struct GenJet {
  public:
    ROOT::Math::PtEtaPhiMVector p4;
    int hadronFlavour;
  };

  struct RecoJet {
  public:
    ROOT::Math::PtEtaPhiMVector p4;
    int hadronFlavour;
  };

  struct SV {
  public:
    ROOT::Math::PtEtaPhiMVector p4;
    float dxy;
    float dxySig;
    float pAngle;
    float dlenSig;
    int hadronFlavour; 
    int ntracks;
    float ndof;
 };

  std::vector<float> linvec(float const, float const, uint const) const;

  std::vector<GenJet> getGenJets(float const minPt, float const maxAbsEta, bool const sort = true);
  std::vector<RecoJet> getRecoJets(float const minPt, float const maxAbsEta, bool const sort = true);
  std::vector<SV> getSVs(float const minPt, float const maxAbsEta, bool const sort = true);

  void bookHistos_GenJets(std::string const&);
  void fillHistos_GenJets(std::string const&, std::vector<GenJet> const&, float const);
  void fillHistos_GenJets(std::string const&, std::vector<GenJet> const&, std::vector<uint> const&, float const);

  void bookHistos_RecoJets(std::string const&);
  void fillHistos_RecoJets(std::string const&, std::vector<RecoJet> const&, float const);

  void bookHistos_SVs(std::string const&);
  void fillHistos_SVs(std::string const&, std::vector<SV> const&, float const);
  void fillHistos_SVs(std::string const&, std::vector<SV> const&, std::vector<uint> const&, float const);
};

#endif
