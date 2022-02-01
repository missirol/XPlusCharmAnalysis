#ifndef XPlusCharmAnalysis_HPlusCharm_AnalysisDriverHggPlusCharmGENLevel_h
#define XPlusCharmAnalysis_HPlusCharm_AnalysisDriverHggPlusCharmGENLevel_h

#include <XPlusCharmAnalysis/Core/interface/AnalysisDriverBase.h>
#include <Math/Vector4D.h>
#include <vector>

class AnalysisDriverHggPlusCharmGENLevel : public AnalysisDriverBase {
public:
  explicit AnalysisDriverHggPlusCharmGENLevel(const std::string& outputFilePath = "", const std::string& outputFileMode = "recreate");
  explicit AnalysisDriverHggPlusCharmGENLevel(const std::string& tfile, const std::string& ttree, const std::string& outputFilePath, const std::string& outputFileMode = "recreate");
 
  void init() override;
  void analyze() override;

protected:

  bool includeScaleVars_;
  bool includePDFVars_;
  bool parton_search_;
  int EVENT_;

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

  struct GenPart {
  public:
    ROOT::Math::PtEtaPhiMVector p4;
    int pdgId;
    int status;
    int mother_pdgId;
    int mother_indx;
    int idx;
  };

  // function that returns a vector of GenJets passing pT and |eta| cuts
  std::vector<GenJet> getGenJets(float const minPt, float const maxAbsEta, std::vector<ROOT::Math::PtEtaPhiMVector> const& p4Vetos = std::vector<ROOT::Math::PtEtaPhiMVector>(), float const minOverlapDeltaR = 0.4f, bool const sortByPt = true);

  void bookGENHistos(std::string const& h_prefix, bool const includeScaleVars, bool const includePDFVars);

  template<typename VARTYPE>
  void FillH1(std::string const& h_name, VARTYPE const var, Weights const& weights, bool const includeScaleVars, bool const includePDFVars);

  void FillGENHistos(std::string const& h_prefix, GenHiggs const& genHiggs, std::vector<GenJet> const& genJets, std::vector<GenPart> const& ME_partons, std::vector<std::vector<GenPart>> const& GenHads, Weights const& weights, bool const includeScaleVars, bool const includePDFVars);

  void FillHistos_GenJets(std::string const& h_prefix, std::vector<GenJet> const& genjets, Weights const& weights, bool const includeScaleVars, bool const includePDFVars);
  void FillHistos_GenJets(std::string const& h_prefix, std::vector<GenJet> const& genjets, std::vector<size_t> const& idxs, Weights const& weights, bool const includeScaleVars, bool const includePDFVars);
  void FillHistos_GenPartons(std::string const& h_prefix, std::vector<GenPart> const& genpartons, Weights const& weights, bool const includeScaleVars, bool const includePDFVars);
  void FillHistos_GenHadrons(std::string const& h_prefix, std::vector<GenPart> const& genhadrons, Weights const& weights, bool const includeScaleVars, bool const includePDFVars);

  Int_t parentalControl(Int_t mom_pdgId);
  Int_t ParticleID(Int_t pdgId); 
 

};

template<typename VARTYPE>
void AnalysisDriverHggPlusCharmGENLevel::FillH1(std::string const& h_name, VARTYPE const var, AnalysisDriverHggPlusCharmGENLevel::Weights const& weights, bool const includeScaleVars, bool const includePDFVars) {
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
