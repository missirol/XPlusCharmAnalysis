#include <iostream>
#include <sstream>
#include <algorithm>
#include <numeric>
#include <cmath>

#include <Math/GenVector/VectorUtil.h>

#include "XPlusCharmAnalysis/HPlusCharm/interface/AnalysisDriverHggPlusCharmGENLevel.h"
#include "XPlusCharmAnalysis/Core/interface/Utils.h"

AnalysisDriverHggPlusCharmGENLevel::AnalysisDriverHggPlusCharmGENLevel(const std::string& tfile, const std::string& ttree, const std::string& outputFilePath, const std::string& outputFileMode) : AnalysisDriverHggPlusCharmGENLevel(outputFilePath, outputFileMode) {
  setInputTTree(tfile, ttree);

  includeScaleVars_ = true;
  includePDFVars_ = true;
}

AnalysisDriverHggPlusCharmGENLevel::AnalysisDriverHggPlusCharmGENLevel(const std::string& outputFilePath, const std::string& outputFileMode)
  : AnalysisDriverBase(outputFilePath, outputFileMode) {}

void AnalysisDriverHggPlusCharmGENLevel::init() {

  // event-counter histograms (unweighted and weighted)
  addTH1D("eventsProcessed", {0, 1});
  addTH1D("eventsProcessedWeighted", utils::linvec(0, 1, 111));

  // histograms for all the reconstructed jets selected for the analysis
  bookGENHistos("NoCuts", includeScaleVars_, includePDFVars_);
  bookGENHistos("HasValidGenHgg", includeScaleVars_, includePDFVars_);
  bookGENHistos("AfterGenHggPhotonEtaCut", includeScaleVars_, includePDFVars_);
  bookGENHistos("AfterGenHggPhotonPtEtaCut", includeScaleVars_, includePDFVars_);
  bookGENHistos("HasGenHggAndCharmGenJetPt10", includeScaleVars_, includePDFVars_);
  bookGENHistos("HasGenHggAndCharmGenJetPt25", includeScaleVars_, includePDFVars_);
  bookGENHistos("HasGenHggAndBottomGenJetPt10", includeScaleVars_, includePDFVars_);
  bookGENHistos("HasGenHggAndBottomGenJetPt25", includeScaleVars_, includePDFVars_);
}

// event analysis: function executed inside the event loop
void AnalysisDriverHggPlusCharmGENLevel::analyze() {
  H1("eventsProcessed")->Fill(0.5);

  auto const Generator_weight = *value_ptr<float>("Generator_weight", true);

  auto const nLHEScaleWeight = *value_ptr<UInt_t>("nLHEScaleWeight", true);
  auto const* LHEScaleWeight = array_ptr<float>("LHEScaleWeight", true);

  if(!LHEScaleWeight or nLHEScaleWeight != 9){
    throw std::runtime_error("invalid LHEScaleWeight");
  }

  auto const nLHEPdfWeight = *value_ptr<UInt_t>("nLHEPdfWeight", true);
  auto const* LHEPdfWeight = array_ptr<float>("LHEPdfWeight", true);

  if(!LHEPdfWeight or nLHEPdfWeight != 101){
    throw std::runtime_error("invalid LHEPdfWeight");
  }

  Weights wgt;
  wgt.nominal = Generator_weight;

  H1("eventsProcessedWeighted")->Fill(0.5, wgt.nominal);

  wgt.LHEScale.clear();
  for(uint idx=0; idx<nLHEScaleWeight; ++idx){
    wgt.LHEScale.emplace_back(Generator_weight * LHEScaleWeight->At(idx));
  }

  for(size_t idx=0; idx<wgt.LHEScale.size(); ++idx){
    H1("eventsProcessedWeighted")->Fill(1.5 + idx, wgt.LHEScale[idx]);
  }

  wgt.LHEPdf.clear();
  for(uint idx=0; idx<nLHEPdfWeight; ++idx){
    wgt.LHEPdf.emplace_back(Generator_weight * LHEPdfWeight->At(idx));
  }

  for(size_t idx=0; idx<wgt.LHEPdf.size(); ++idx){
    H1("eventsProcessedWeighted")->Fill(10.5 + idx, wgt.LHEPdf[idx]);
  }

  // GenHiggs
  auto const nGenPart = *value_ptr<uint>("nGenPart", true);
  auto const* GenPart_pt = array_ptr<float>("GenPart_pt", true);
  auto const* GenPart_eta = array_ptr<float>("GenPart_eta", true);
  auto const* GenPart_phi = array_ptr<float>("GenPart_phi", true);
  auto const* GenPart_mass = array_ptr<float>("GenPart_mass", true);
  auto const* GenPart_pdgId = array_ptr<int>("GenPart_pdgId", true);
  auto const* GenPart_genPartIdxMother = array_ptr<int>("GenPart_genPartIdxMother", true);

  GenHiggs genHiggs;
  genHiggs.valid = false;
  genHiggs.p4_daughters.clear();
  genHiggs.p4_daughters.reserve(10);
  for (uint idx = 0; idx < nGenPart; ++idx) {
    if (std::abs(GenPart_pdgId->At(idx)) == 22 and GenPart_pdgId->At(GenPart_genPartIdxMother->At(idx)) == 25) {
      genHiggs.p4_daughters.emplace_back(ROOT::Math::PtEtaPhiMVector(GenPart_pt->At(idx), GenPart_eta->At(idx), GenPart_phi->At(idx), GenPart_mass->At(idx)));
    }
  }

  // GenHiggs - p4 and validity flag
  if(genHiggs.p4_daughters.size() == 2){
    genHiggs.valid = true;
    genHiggs.p4 = genHiggs.p4_daughters[0] + genHiggs.p4_daughters[1];
  }

  // GenHiggs - sort daughters by decreasing pT
  if (genHiggs.p4_daughters.size() > 1) {
    std::sort(genHiggs.p4_daughters.begin(), genHiggs.p4_daughters.end(), [](auto const& lhs, auto const& rhs) {
      return lhs.pt() > rhs.pt();
    });
  }

  // GenJets
  auto const genJets_pt10 = getGenJets(10., 2.5, genHiggs.p4_daughters, true);
  auto const genJets_pt25 = getGenJets(25., 2.5, genHiggs.p4_daughters, true);

  // Event Selection: No Cuts
  FillGENHistos("NoCuts", genHiggs, genJets_pt10, wgt, includeScaleVars_, includePDFVars_);

  // Event Selection: Valid GEN Higgs
  if(not genHiggs.valid) return;
  FillGENHistos("HasValidGenHgg", genHiggs, genJets_pt10, wgt, includeScaleVars_, includePDFVars_);

  // Event Selection: Valid GEN Higgs with both photons passing |eta| cuts
  auto const genPhotonsFromHiggsPassEtaCut = std::abs(genHiggs.p4_daughters[0].eta()) < 2.5 and std::abs(genHiggs.p4_daughters[1].eta()) < 2.5;
  if(not genPhotonsFromHiggsPassEtaCut) return;
  FillGENHistos("AfterGenHggPhotonEtaCut", genHiggs, genJets_pt10, wgt, includeScaleVars_, includePDFVars_);

  // Event Selection: Valid GEN Higgs with both photons passing pT and |eta| cuts
  auto const genPhotonsFromHiggsPassPtCut = genHiggs.p4_daughters[0].pt() > 25 and genHiggs.p4_daughters[1].pt() > 25;
  if(not genPhotonsFromHiggsPassPtCut) return;
  FillGENHistos("AfterGenHggPhotonPtEtaCut", genHiggs, genJets_pt10, wgt, includeScaleVars_, includePDFVars_);

  // Event Selection: at least 1 Charm-GenJet with pT>10 GeV
  bool hasGenJetC_pt10{false};
  for(auto const& gj : genJets_pt10){
    if(std::abs(gj.hadronFlavour) == 4){
      hasGenJetC_pt10 = true;
      break;
    }
  }

  if(hasGenJetC_pt10){
    FillGENHistos("HasGenHggAndCharmGenJetPt10", genHiggs, genJets_pt10, wgt, includeScaleVars_, includePDFVars_);
  }

  // Event Selection: at least 1 Charm-GenJet with pT>25 GeV
  bool hasGenJetC_pt25{false};
  for(auto const& gj : genJets_pt25){
    if(std::abs(gj.hadronFlavour) == 4){
      hasGenJetC_pt25 = true;
      break;
    }
  }

  if(hasGenJetC_pt25){
    FillGENHistos("HasGenHggAndCharmGenJetPt25", genHiggs, genJets_pt25, wgt, includeScaleVars_, includePDFVars_);
  }

  // Event Selection: at least 1 Bottom-GenJet with pT>10 GeV
  bool hasGenJetB_pt10{false};
  for(auto const& gj : genJets_pt10){
    if(std::abs(gj.hadronFlavour) == 5){
      hasGenJetB_pt10 = true;
      break;
    }
  }

  if(hasGenJetB_pt10){
    FillGENHistos("HasGenHggAndBottomGenJetPt10", genHiggs, genJets_pt10, wgt, includeScaleVars_, includePDFVars_);
  }

  // Event Selection: at least 1 Bottom-GenJet with pT>25 GeV
  bool hasGenJetB_pt25{false};
  for(auto const& gj : genJets_pt25){
    if(std::abs(gj.hadronFlavour) == 5){
      hasGenJetB_pt25 = true;
      break;
    }
  }

  if(hasGenJetB_pt25){
    FillGENHistos("HasGenHggAndBottomGenJetPt25", genHiggs, genJets_pt25, wgt, includeScaleVars_, includePDFVars_);
  }
}

std::vector<AnalysisDriverHggPlusCharmGENLevel::GenJet> AnalysisDriverHggPlusCharmGENLevel::getGenJets(float const minPt, float const maxAbsEta, std::vector<ROOT::Math::PtEtaPhiMVector> const& p4Vetos, float const minOverlapDeltaR, bool const sortByPt) {
  auto const nGenJet = *value_ptr<uint>("nGenJet", true);
  auto const* GenJet_pt = array_ptr<float>("GenJet_pt", true);
  auto const* GenJet_eta = array_ptr<float>("GenJet_eta", true);
  auto const* GenJet_phi = array_ptr<float>("GenJet_phi", true);
  auto const* GenJet_mass = array_ptr<float>("GenJet_mass", true);
  auto const* GenJet_hadronFlavour = array_ptr<unsigned char>("GenJet_hadronFlavour", true);

  std::vector<GenJet> genJets;
  genJets.reserve(nGenJet);
  for (uint genJetIdx = 0; genJetIdx < nGenJet; ++genJetIdx) {
    if (GenJet_pt->At(genJetIdx) > minPt and std::abs(GenJet_eta->At(genJetIdx)) < maxAbsEta) {
      auto const gj_p4 = ROOT::Math::PtEtaPhiMVector(GenJet_pt->At(genJetIdx), GenJet_eta->At(genJetIdx), GenJet_phi->At(genJetIdx), GenJet_mass->At(genJetIdx));

      bool hasOverlap = false;
      for(auto const& p4veto : p4Vetos){
        if(ROOT::Math::VectorUtil::DeltaR(gj_p4, p4veto) < minOverlapDeltaR){
          hasOverlap = true;
          break;
        }
      }
      if(hasOverlap) continue;

      genJets.emplace_back();
      genJets.back().p4 = gj_p4;
      genJets.back().hadronFlavour = GenJet_hadronFlavour->At(genJetIdx);
    }
  }

  if (sortByPt) {
    std::sort(genJets.begin(), genJets.end(), [](GenJet const lhs, GenJet const rhs) {
      return lhs.p4.pt() > rhs.p4.pt();
    });
  }

  return genJets;
}

void AnalysisDriverHggPlusCharmGENLevel::bookGENHistos(std::string const& h_prefix, bool const includeScaleVars, bool const includePDFVars) {

  std::vector<std::string> dirNames({"Nominal"});

  if(includeScaleVars){
    dirNames.reserve(dirNames.size() + 9);
    for(uint idx=0; idx<9; ++idx){
      dirNames.emplace_back("LHEScale"+std::to_string(idx));
    }
  }

  if(includePDFVars){
    dirNames.reserve(dirNames.size() + 101);
    for(uint idx=0; idx<101; ++idx){
      dirNames.emplace_back("LHEPdf"+std::to_string(idx));
    }
  }

  for(auto const& dirName : dirNames){
    addTH1D(dirName + "/" + h_prefix + "_Yield", {0, 1});

    addTH1D(dirName + "/" + h_prefix + "_GenHiggs_pt", utils::linvec(0, 5, 48));
    addTH1D(dirName + "/" + h_prefix + "_GenHiggs_eta", utils::linvec(-6, 0.1, 120));
    addTH1D(dirName + "/" + h_prefix + "_GenHiggs_phi", utils::linvec(-3.15, 0.1, 63));
    addTH1D(dirName + "/" + h_prefix + "_GenHiggs_mass", utils::linvec(100, 0.5, 100));

    addTH1D(dirName + "/" + h_prefix + "_GenHiggsDaughter0_pt", utils::linvec(0, 5, 48));
    addTH1D(dirName + "/" + h_prefix + "_GenHiggsDaughter0_eta", utils::linvec(-3, 0.1, 60));
    addTH1D(dirName + "/" + h_prefix + "_GenHiggsDaughter0_phi", utils::linvec(-3.15, 0.1, 63));

    addTH1D(dirName + "/" + h_prefix + "_GenHiggsDaughter1_pt", utils::linvec(0, 5, 48));
    addTH1D(dirName + "/" + h_prefix + "_GenHiggsDaughter1_eta", utils::linvec(-3, 0.1, 60));
    addTH1D(dirName + "/" + h_prefix + "_GenHiggsDaughter1_phi", utils::linvec(-3.15, 0.1, 63));

    addTH1D(dirName + "/" + h_prefix + "_GenHiggsDaughtersDeltaR", utils::linvec(0, 0.1, 60));

    for(auto const& jetFlav : {"", "B", "C", "L"}){
      addTH1D(dirName + "/" + h_prefix + "_GenJet"+jetFlav+"_n", utils::linvec(0, 1, 20));
      addTH1D(dirName + "/" + h_prefix + "_GenJet"+jetFlav+"_pt", utils::linvec(0, 5, 48));
      addTH1D(dirName + "/" + h_prefix + "_GenJet"+jetFlav+"_eta", utils::linvec(-3, 0.1, 60));
      addTH1D(dirName + "/" + h_prefix + "_GenJet"+jetFlav+"_phi", utils::linvec(-3.15, 0.1, 63));
      addTH1D(dirName + "/" + h_prefix + "_GenJet"+jetFlav+"_mass", utils::linvec(0, 5, 30));
      addTH1D(dirName + "/" + h_prefix + "_GenJet"+jetFlav+"_hadronFlavour", utils::linvec(0, 1, 7));

      addTH1D(dirName + "/" + h_prefix + "_GenJet"+jetFlav+"0_pt", utils::linvec(0, 5, 48));
      addTH1D(dirName + "/" + h_prefix + "_GenJet"+jetFlav+"0_eta", utils::linvec(-3, 0.1, 60));
      addTH1D(dirName + "/" + h_prefix + "_GenJet"+jetFlav+"0_phi", utils::linvec(-3.15, 0.1, 63));
      addTH1D(dirName + "/" + h_prefix + "_GenJet"+jetFlav+"0_mass", utils::linvec(0, 5, 30));
      addTH1D(dirName + "/" + h_prefix + "_GenJet"+jetFlav+"0_hadronFlavour", utils::linvec(0, 1, 7));

      addTH1D(dirName + "/" + h_prefix + "_GenJet"+jetFlav+"1_pt", utils::linvec(0, 5, 48));
      addTH1D(dirName + "/" + h_prefix + "_GenJet"+jetFlav+"1_eta", utils::linvec(-3, 0.1, 60));
      addTH1D(dirName + "/" + h_prefix + "_GenJet"+jetFlav+"1_phi", utils::linvec(-3.15, 0.1, 63));
      addTH1D(dirName + "/" + h_prefix + "_GenJet"+jetFlav+"1_mass", utils::linvec(0, 5, 30));
      addTH1D(dirName + "/" + h_prefix + "_GenJet"+jetFlav+"1_hadronFlavour", utils::linvec(0, 1, 7));
    }
  }
}

void AnalysisDriverHggPlusCharmGENLevel::FillGENHistos(std::string const& h_prefix, AnalysisDriverHggPlusCharmGENLevel::GenHiggs const& genHiggs, std::vector<AnalysisDriverHggPlusCharmGENLevel::GenJet> const& genJets, AnalysisDriverHggPlusCharmGENLevel::Weights const& weights, bool const includeScaleVars, bool const includePDFVars) {
  FillH1(h_prefix + "_Yield", 0.5, weights, includeScaleVars, includePDFVars);

  FillH1(h_prefix + "_GenHiggs_pt", genHiggs.p4.pt(), weights, includeScaleVars, includePDFVars);
  FillH1(h_prefix + "_GenHiggs_eta", genHiggs.p4.eta(), weights, includeScaleVars, includePDFVars);
  FillH1(h_prefix + "_GenHiggs_phi", genHiggs.p4.phi(), weights, includeScaleVars, includePDFVars);
  FillH1(h_prefix + "_GenHiggs_mass", genHiggs.p4.mass(), weights, includeScaleVars, includePDFVars);

  if(genHiggs.p4_daughters.size() > 1){

    FillH1(h_prefix + "_GenHiggsDaughter0_pt", genHiggs.p4_daughters[0].pt(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + "_GenHiggsDaughter0_eta", genHiggs.p4_daughters[0].eta(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + "_GenHiggsDaughter0_phi", genHiggs.p4_daughters[0].phi(), weights, includeScaleVars, includePDFVars);

    FillH1(h_prefix + "_GenHiggsDaughter1_pt", genHiggs.p4_daughters[1].pt(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + "_GenHiggsDaughter1_eta", genHiggs.p4_daughters[1].eta(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + "_GenHiggsDaughter1_phi", genHiggs.p4_daughters[1].phi(), weights, includeScaleVars, includePDFVars);

    auto const genHiggs_daughtersDeltaR = ROOT::Math::VectorUtil::DeltaR(genHiggs.p4_daughters[0], genHiggs.p4_daughters[1]);
    FillH1(h_prefix + "_GenHiggsDaughtersDeltaR", genHiggs_daughtersDeltaR, weights, includeScaleVars, includePDFVars);
  }

  std::vector<size_t> GenJetIdxs_L{}, GenJetIdxs_C{}, GenJetIdxs_B{};
  GenJetIdxs_L.reserve(genJets.size());
  GenJetIdxs_C.reserve(genJets.size());
  GenJetIdxs_B.reserve(genJets.size());

  for (size_t idx=0; idx<genJets.size(); ++idx) {
    auto const hadronFlavour = std::abs(genJets[idx].hadronFlavour); 

    if(hadronFlavour == 5){
      GenJetIdxs_B.emplace_back(idx);
    }
    else if(hadronFlavour == 4){
      GenJetIdxs_C.emplace_back(idx);
    }
    else {
      GenJetIdxs_L.emplace_back(idx);
    }
  }

  FillHistos_GenJets(h_prefix+"_GenJet", genJets, weights, includeScaleVars, includePDFVars);
  FillHistos_GenJets(h_prefix+"_GenJetL", genJets, GenJetIdxs_L, weights, includeScaleVars, includePDFVars);
  FillHistos_GenJets(h_prefix+"_GenJetC", genJets, GenJetIdxs_C, weights, includeScaleVars, includePDFVars);
  FillHistos_GenJets(h_prefix+"_GenJetB", genJets, GenJetIdxs_B, weights, includeScaleVars, includePDFVars);
}

void AnalysisDriverHggPlusCharmGENLevel::FillHistos_GenJets(std::string const& h_prefix, std::vector<AnalysisDriverHggPlusCharmGENLevel::GenJet> const& genjets, AnalysisDriverHggPlusCharmGENLevel::Weights const& weights, bool const includeScaleVars, bool const includePDFVars) {
  FillH1(h_prefix + "_n", genjets.size(), weights, includeScaleVars, includePDFVars);
  int idx = -1;
  for (auto const& genjet : genjets) {
    ++idx;

    FillH1(h_prefix + "_pt", genjet.p4.pt(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + "_eta", genjet.p4.eta(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + "_phi", genjet.p4.phi(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + "_mass", genjet.p4.mass(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + "_hadronFlavour", genjet.hadronFlavour, weights, includeScaleVars, includePDFVars);

    if(idx > 1) continue;

    auto const idxStr = std::to_string(idx);
    FillH1(h_prefix + idxStr + "_pt", genjet.p4.pt(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + idxStr + "_eta", genjet.p4.eta(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + idxStr + "_phi", genjet.p4.phi(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + idxStr + "_mass", genjet.p4.mass(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + idxStr + "_hadronFlavour", genjet.hadronFlavour, weights, includeScaleVars, includePDFVars);
  }
}

void AnalysisDriverHggPlusCharmGENLevel::FillHistos_GenJets(std::string const& h_prefix, std::vector<AnalysisDriverHggPlusCharmGENLevel::GenJet> const& genjets, std::vector<size_t> const& idxs, AnalysisDriverHggPlusCharmGENLevel::Weights const& weights, bool const includeScaleVars, bool const includePDFVars) {
  FillH1(h_prefix + "_n", idxs.size(), weights, includeScaleVars, includePDFVars);
  for (size_t idx = 0; idx < idxs.size(); ++idx) {
    assert(idxs.at(idx) < genjets.size());
    auto const& genjet = genjets.at(idxs.at(idx));

    FillH1(h_prefix + "_pt", genjet.p4.pt(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + "_eta", genjet.p4.eta(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + "_phi", genjet.p4.phi(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + "_mass", genjet.p4.mass(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + "_hadronFlavour", genjet.hadronFlavour, weights, includeScaleVars, includePDFVars);

    if(idx > 1) continue;

    auto const idxStr = std::to_string(idx);
    FillH1(h_prefix + idxStr + "_pt", genjet.p4.pt(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + idxStr + "_eta", genjet.p4.eta(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + idxStr + "_phi", genjet.p4.phi(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + idxStr + "_mass", genjet.p4.mass(), weights, includeScaleVars, includePDFVars);
    FillH1(h_prefix + idxStr + "_hadronFlavour", genjet.hadronFlavour, weights, includeScaleVars, includePDFVars);
  }
}
