#ifndef XPlusCharmAnalysis_HPlusCharm_AnalysisDriverHggPlusCharmGENLevelV2_h
#define XPlusCharmAnalysis_HPlusCharm_AnalysisDriverHggPlusCharmGENLevelV2_h

#include <XPlusCharmAnalysis/Core/interface/AnalysisDriverBase.h>
#include <Math/Vector4D.h>
#include <vector>

class AnalysisDriverHggPlusCharmGENLevelV2 : public AnalysisDriverBase {
public:
  explicit AnalysisDriverHggPlusCharmGENLevelV2(const std::string& outputFilePath = "", const std::string& outputFileMode = "recreate");
  explicit AnalysisDriverHggPlusCharmGENLevelV2(const std::string& tfile, const std::string& ttree, const std::string& outputFilePath, const std::string& outputFileMode = "recreate");

  void init() override;
  void analyze() override;

protected:

  bool includeScaleVars_;
  bool includePDFVars_;

  struct Weights {
    float nominal;
    std::vector<float> LHEScale;
    std::vector<float> LHEPdf;
  };

  struct GenHiggs {
  public:
    ROOT::Math::PtEtaPhiMVector p4;
    std::vector<ROOT::Math::PtEtaPhiMVector> p4_daughters;
    bool valid;
  };

  struct GenJet {
  public:
    ROOT::Math::PtEtaPhiMVector p4;
    int hadronFlavour;
  };

  // function that returns a vector of GenJets passing pT and |eta| cuts
  std::vector<GenJet> getGenJets(float const minPt, float const maxAbsEta, std::vector<ROOT::Math::PtEtaPhiMVector> const& p4Vetos = std::vector<ROOT::Math::PtEtaPhiMVector>(), float const minOverlapDeltaR = 0.4f, bool const sortByPt = true);

  void bookGENHistos(std::string const& h_prefix, bool const includeScaleVars, bool const includePDFVars);

  template<typename VARTYPE>
  void FillH1(std::string const& h_name, VARTYPE const var, Weights const& weights, bool const includeScaleVars, bool const includePDFVars);

  void FillGENHistos(std::string const& h_prefix, GenHiggs const& genHiggs, std::vector<GenJet> const& genJets, Weights const& weights, bool const includeScaleVars, bool const includePDFVars);

  void FillHistos_GenJets(std::string const& h_prefix, std::vector<GenJet> const& genjets, Weights const& weights, bool const includeScaleVars, bool const includePDFVars);
  void FillHistos_GenJets(std::string const& h_prefix, std::vector<GenJet> const& genjets, std::vector<size_t> const& idxs, Weights const& weights, bool const includeScaleVars, bool const includePDFVars);

};

template<typename VARTYPE>
void AnalysisDriverHggPlusCharmGENLevelV2::FillH1(std::string const& h_name, VARTYPE const var, AnalysisDriverHggPlusCharmGENLevelV2::Weights const& weights, bool const includeScaleVars, bool const includePDFVars) {
  H1("Nominal/"+h_name)->Fill(var, weights.nominal);

  if(includeScaleVars){
    for(uint idx=0; idx<9; ++idx){
      H1("LHEScale"+std::to_string(idx)+"/"+h_name)->Fill(var, weights.LHEScale.at(idx));
    }
  }

  if(includePDFVars){
    for(uint idx=0; idx<101; ++idx){
      H1("LHEPdf"+std::to_string(idx)+"/"+h_name)->Fill(var, weights.LHEPdf.at(idx));
    }
  }
}

#endif
