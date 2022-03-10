#ifndef XPlusCharmAnalysis_FlavourTagging_AnalysisDriverPartTagger_h
#define XPlusCharmAnalysis_FlavourTagging_AnalysisDriverPartTagger_h

#include <XPlusCharmAnalysis/Core/interface/AnalysisDriverBase.h>
#include <Math/Vector4D.h>
#include <vector>

class AnalysisDriverPartTagger : public AnalysisDriverBase {
 public:
   explicit AnalysisDriverPartTagger(const std::string& outputFilePath = "",
                                     const std::string& outputFileMode = "recreate");
   explicit AnalysisDriverPartTagger(const std::string& tfile,
                                     const std::string& ttree,
                                     const std::string& outputFilePath,
                                     const std::string& outputFileMode = "recreate");
  ~AnalysisDriverPartTagger() override {}

  void init() override;
  void analyze() override;

 protected:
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
    float dlenSig;
    float pAngle;
    int hadronFlavour;
    int ntracks;
    float ndof;
  };

  struct GenPart {
  public:
    ROOT::Math::PtEtaPhiMVector p4;
    float mass;
    int pdgId;
    int status;
  };

  std::vector<float> linvec(float const, float const, uint const) const;

  std::vector<RecoJet> getRecoJets(float const minPt, float const maxAbsEta, bool const sort = true);
  std::vector<SV> getSVs(float const minPt, float const maxAbsEta, bool const sort = true);
  std::vector<GenPart> getGenParts(float const minPt, bool const sort = true);

  void bookHistos_RecoJets(std::string const&);
  void fillHistos_RecoJets(std::string const&, std::vector<RecoJet> const&, float const);

  void bookHistos_SVs(std::string const&);
  void fillHistos_SVs(std::string const&, std::vector<SV> const&, float const);
  void fillHistos_SVs(std::string const&, std::vector<SV> const&, std::vector<uint> const&, float const);

  void bookHistos_GenParts(std::string const&);
  void fillHistos_GenParts(std::string const&, std::vector<GenPart> const&, float const);
  void fillHistos_GenParts(std::string const&, std::vector<GenPart> const&, std::vector<uint> const&, float const);
};

#endif
