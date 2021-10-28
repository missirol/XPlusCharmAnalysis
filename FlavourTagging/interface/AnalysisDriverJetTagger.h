#ifndef XPlusCharmAnalysis_FlavourTagging_AnalysisDriverJetTagger_h
#define XPlusCharmAnalysis_FlavourTagging_AnalysisDriverJetTagger_h

#include <XPlusCharmAnalysis/Core/interface/AnalysisDriverBase.h>
#include <Math/Vector4D.h>
#include <vector>

class AnalysisDriverJetTagger : public AnalysisDriverBase {
public:
  explicit AnalysisDriverJetTagger(const std::string& outputFilePath = "",
                                   const std::string& outputFileMode = "recreate");
  explicit AnalysisDriverJetTagger(const std::string& tfile,
                                   const std::string& ttree,
                                   const std::string& outputFilePath,
                                   const std::string& outputFileMode = "recreate");
  ~AnalysisDriverJetTagger() override {}

  // init: function used once, before looping on the events;
  // use this function to create histograms in the output file
  void init() override;

  // analyze: function used on each event
  void analyze() override;

protected:

  // RecoJet: object that represents a reconstructed jet in AnalysisDriverJetTagger.cc
  struct RecoJet {
  public:
    ROOT::Math::PtEtaPhiMVector p4;
    int hadronFlavour;
    float btagCSVV2;
    float btagDeepB;
    float btagDeepFlavB;
    float btagDeepCvL;
    float btagDeepCvB;
    float btagDeepFlavCvL;
    float btagDeepFlavCvB;
  };

  // function that returns a vector of RecoJets passing pT and |eta| cuts
  std::vector<RecoJet> getRecoJets(float const minPt, float const maxAbsEta, bool const sortByPt = true);

  void bookHistos_RecoJets(std::string const&);
};

#endif
