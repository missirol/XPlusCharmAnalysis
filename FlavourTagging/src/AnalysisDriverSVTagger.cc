#include <XPlusCharmAnalysis/FlavourTagging/interface/AnalysisDriverSVTagger.h>
#include <XPlusCharmAnalysis/Core/interface/Utils.h>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <numeric>
#include <cmath>

#include <Math/GenVector/VectorUtil.h>

AnalysisDriverSVTagger::AnalysisDriverSVTagger(const std::string& tfile,
                                               const std::string& ttree,
                                               const std::string& outputFilePath,
                                               const std::string& outputFileMode)
    : AnalysisDriverSVTagger(outputFilePath, outputFileMode) {
  setInputTTree(tfile, ttree);
}

AnalysisDriverSVTagger::AnalysisDriverSVTagger(const std::string& outputFilePath, const std::string& outputFileMode)
    : AnalysisDriverBase(outputFilePath, outputFileMode) {}

// pre-event-loop initialization
//   - actions prior to event loop, e.g.
//     creation of output histograms/trees,
//     configuration of global parameters
void AnalysisDriverSVTagger::init() {
  // histogram: events counter
  addTH1D("eventsProcessed", {0, 1});

  bookHistos_GenJets("AllGood");
  bookHistos_GenJets("MatchedToSV");
  bookHistos_GenJets("MatchedToSV_L");
  bookHistos_GenJets("MatchedToSV_C");
  bookHistos_GenJets("MatchedToSV_B");

  bookHistos_RecoJets("AllGood");
  bookHistos_GenJets("NoOverlapWithGoodRecoJet");

  bookHistos_SVs("AllGood");
  bookHistos_SVs("NotMatchedToRecoJet_NotMatchedToGenJet");
  bookHistos_SVs("NotMatchedToRecoJet_MatchedToGenJetL");
  bookHistos_SVs("NotMatchedToRecoJet_MatchedToGenJetC");
  bookHistos_SVs("NotMatchedToRecoJet_MatchedToGenJetB");
}

// event analysis: function executed inside the event loop
void AnalysisDriverSVTagger::analyze() {
  H1("eventsProcessed")->Fill(0.5, 1.);

  auto const genWeight = *value_ptr<float>("genWeight", true);

  auto weight = genWeight;

  // GenJets: pT>10, |eta|<3
  auto const goodGenJets = getGenJets(10., 3.0, true);
  fillHistos_GenJets("AllGood", goodGenJets, weight);

  // RecoJets: pT>20, |eta|<2.5
  auto const goodRecoJets = getRecoJets(20., 2.5, true);
  fillHistos_RecoJets("AllGood", goodRecoJets, weight);

  // GenJets not matched to RecoJets
  auto const minDeltaR_GenJet_RecoJet = 0.4;

  std::vector<GenJet> goodGenJetsNotMatchedToRecoJet;
  goodGenJetsNotMatchedToRecoJet.reserve(goodGenJets.size());

  for (auto const& genjet : goodGenJets) {
    bool overlaps = false;
    for (auto const& recojet : goodRecoJets) {
      if (ROOT::Math::VectorUtil::DeltaR(genjet.p4, recojet.p4) < minDeltaR_GenJet_RecoJet) {
        overlaps = true;
        break;
      }
    }
    if (overlaps)
      continue;
    goodGenJetsNotMatchedToRecoJet.emplace_back(genjet);
  }

  fillHistos_GenJets("NoOverlapWithGoodRecoJet", goodGenJetsNotMatchedToRecoJet, weight);

  // SVs

  auto const goodSVs = getSVs(-1., 3.0, true);

  fillHistos_SVs("AllGood", goodSVs, weight);

  std::vector<uint> goodSVIdxs_NotMatchedToGenJet, goodSVIdxs_MatchedToGenJetL, goodSVIdxs_MatchedToGenJetC,
    goodSVIdxs_MatchedToGenJetB,goodGenJetIdxs_MatchedToSV,goodGenJetIdxs_MatchedToSV_L,goodGenJetIdxs_MatchedToSV_C,goodGenJetIdxs_MatchedToSV_B;

  goodSVIdxs_NotMatchedToGenJet.reserve(goodSVs.size());
  goodSVIdxs_MatchedToGenJetL.reserve(goodSVs.size());
  goodSVIdxs_MatchedToGenJetC.reserve(goodSVs.size());
  goodSVIdxs_MatchedToGenJetB.reserve(goodSVs.size());
  
  goodGenJetIdxs_MatchedToSV.reserve(goodGenJets.size()); 
  goodGenJetIdxs_MatchedToSV_L.reserve(goodGenJets.size());
  goodGenJetIdxs_MatchedToSV_C.reserve(goodGenJets.size());
  goodGenJetIdxs_MatchedToSV_B.reserve(goodGenJets.size());

  for (uint sv_idx = 0; sv_idx < goodSVs.size(); ++sv_idx) {
    auto const& sv = goodSVs.at(sv_idx);

    bool hasOverlapWithRecoJet = false;
    for (auto const& rjet : goodRecoJets) {
      if (ROOT::Math::VectorUtil::DeltaR(sv.p4, rjet.p4) < 0.4) {
        hasOverlapWithRecoJet = true;
        break;
      }
    }
    if (hasOverlapWithRecoJet)
      continue;

    int matchedGenJet_hadronFlavour = -99999;
    float minDeltaR = 0.;
    for (uint gj_i = 0; gj_i < goodGenJets.size(); ++gj_i) {
      auto const& gjet = goodGenJets.at(gj_i);
      auto const dr = ROOT::Math::VectorUtil::DeltaR(sv.p4, gjet.p4);

      if (gj_i == 0 or dr < minDeltaR) {
        minDeltaR = dr;

        if (minDeltaR < 0.4)
          matchedGenJet_hadronFlavour = std::abs(gjet.hadronFlavour);
      }
    }
 
    if (matchedGenJet_hadronFlavour == 5)
      goodSVIdxs_MatchedToGenJetB.emplace_back(sv_idx);
    else if (matchedGenJet_hadronFlavour == 4)
      goodSVIdxs_MatchedToGenJetC.emplace_back(sv_idx);
    else if (matchedGenJet_hadronFlavour == 0)
      goodSVIdxs_MatchedToGenJetL.emplace_back(sv_idx);
    else
      goodSVIdxs_NotMatchedToGenJet.emplace_back(sv_idx);

  }
    
  for (uint gjet_idx = 0; gjet_idx < goodGenJets.size(); ++gjet_idx) {
      auto const& gjet = goodGenJets.at(gjet_idx);

      int GenJet_hadronFlavour = -99999;
      float minDeltaR = 0.;

      for (uint gk_l = 0; gk_l < goodSVs.size(); ++gk_l) {
	
        auto const& sv = goodSVs.at(gk_l);

	bool hasOverlapWithRecoJet = false;
	for (auto const& rjet : goodRecoJets) {
	  if (ROOT::Math::VectorUtil::DeltaR(sv.p4, rjet.p4) < 0.4) {
	    hasOverlapWithRecoJet = true;
	    break;
	  }
	}

	if (hasOverlapWithRecoJet)
	  continue;
       
	auto const dr = ROOT::Math::VectorUtil::DeltaR( gjet.p4,sv.p4);
       
        if (gk_l == 0 or dr < minDeltaR) {
          minDeltaR = dr;

	  if (minDeltaR < 0.4)
	    GenJet_hadronFlavour = std::abs(gjet.hadronFlavour);
	}
      }

    if (GenJet_hadronFlavour == 5)
      goodGenJetIdxs_MatchedToSV_B.emplace_back(gjet_idx);
    else if (GenJet_hadronFlavour == 4)
      goodGenJetIdxs_MatchedToSV_C.emplace_back(gjet_idx);
    else if (GenJet_hadronFlavour == 0)
      goodGenJetIdxs_MatchedToSV_L.emplace_back(gjet_idx);
    else
      goodGenJetIdxs_MatchedToSV.emplace_back(gjet_idx);
  }

  fillHistos_SVs("NotMatchedToRecoJet_NotMatchedToGenJet", goodSVs, goodSVIdxs_NotMatchedToGenJet, weight);
  fillHistos_SVs("NotMatchedToRecoJet_MatchedToGenJetL", goodSVs, goodSVIdxs_MatchedToGenJetL, weight);
  fillHistos_SVs("NotMatchedToRecoJet_MatchedToGenJetC", goodSVs, goodSVIdxs_MatchedToGenJetC, weight);
  fillHistos_SVs("NotMatchedToRecoJet_MatchedToGenJetB", goodSVs, goodSVIdxs_MatchedToGenJetB, weight);

  fillHistos_GenJets("MatchedToSV", goodGenJets, goodGenJetIdxs_MatchedToSV, weight);
  fillHistos_GenJets("MatchedToSV_L", goodGenJets, goodGenJetIdxs_MatchedToSV_L, weight);
  fillHistos_GenJets("MatchedToSV_C", goodGenJets, goodGenJetIdxs_MatchedToSV_C, weight);
  fillHistos_GenJets("MatchedToSV_B", goodGenJets, goodGenJetIdxs_MatchedToSV_B, weight);

}

  
std::vector<float> AnalysisDriverSVTagger::linvec(float const start, float const step, uint const nsteps) const {
  std::vector<float> ret(nsteps + 1);
  for (uint idx = 0; idx <= nsteps; ++idx) {
    ret.at(idx) = start + step * idx;
  }

  return ret;
}


void AnalysisDriverSVTagger::bookHistos_GenJets(std::string const& h_prefix) {
  addTH1D(h_prefix + "_GenJet_pt", linvec(0, 5, 48));
  addTH1D(h_prefix + "_GenJet_eta", linvec(-3, 0.1, 60));
  addTH1D(h_prefix + "_GenJet_phi", linvec(-3.15, 0.1, 63));
  addTH1D(h_prefix + "_GenJet_mass", linvec(0, 5, 30));
  addTH1D(h_prefix + "_GenJet_hadronFlavour", linvec(0, 1, 7));
}

void AnalysisDriverSVTagger::fillHistos_GenJets(std::string const& h_prefix,
                                                std::vector<AnalysisDriverSVTagger::GenJet> const& genjets,
                                                float const weight) {
  for (auto const& gjet : genjets) {
    H1(h_prefix + "_GenJet_pt")->Fill(gjet.p4.pt(), weight);
    H1(h_prefix + "_GenJet_eta")->Fill(gjet.p4.eta(), weight);
    H1(h_prefix + "_GenJet_phi")->Fill(gjet.p4.phi(), weight);
    H1(h_prefix + "_GenJet_mass")->Fill(gjet.p4.mass(), weight);
    H1(h_prefix + "_GenJet_hadronFlavour")->Fill(gjet.hadronFlavour, weight);
  }
}

void AnalysisDriverSVTagger::fillHistos_GenJets(std::string const& h_prefix,
                                            std::vector<AnalysisDriverSVTagger::GenJet> const& genjets,
  					    std::vector<uint> const& idxs,
					    float const weight) {

  for (uint idx = 0; idx < idxs.size(); ++idx) {
    assert(idxs.at(idx) < genjets.size());
    auto const& gjet = genjets.at(idxs.at(idx));
     H1(h_prefix + "_GenJet_pt")->Fill(gjet.p4.pt(), weight);
     H1(h_prefix + "_GenJet_eta")->Fill(gjet.p4.eta(), weight);
     H1(h_prefix + "_GenJet_phi")->Fill(gjet.p4.phi(), weight);
     H1(h_prefix + "_GenJet_mass")->Fill(gjet.p4.mass(), weight);
     H1(h_prefix + "_GenJet_hadronFlavour")->Fill(gjet.hadronFlavour, weight);
  }
}

void AnalysisDriverSVTagger::bookHistos_RecoJets(std::string const& h_prefix) {
  addTH1D(h_prefix + "_RecoJet_pt", linvec(0, 5, 48));
  addTH1D(h_prefix + "_RecoJet_eta", linvec(-3, 0.1, 60));
  addTH1D(h_prefix + "_RecoJet_phi", linvec(-3.15, 0.1, 63));
  addTH1D(h_prefix + "_RecoJet_mass", linvec(0, 5, 30));
  addTH1D(h_prefix + "_RecoJet_hadronFlavour", linvec(0, 1, 7));
}

void AnalysisDriverSVTagger::fillHistos_RecoJets(std::string const& h_prefix,
                                                 std::vector<AnalysisDriverSVTagger::RecoJet> const& recojets,
                                                 float const weight) {
  for (auto const& rjet : recojets) {
    H1(h_prefix + "_RecoJet_pt")->Fill(rjet.p4.pt(), weight);
    H1(h_prefix + "_RecoJet_eta")->Fill(rjet.p4.eta(), weight);
    H1(h_prefix + "_RecoJet_phi")->Fill(rjet.p4.phi(), weight);
    H1(h_prefix + "_RecoJet_mass")->Fill(rjet.p4.mass(), weight);
    H1(h_prefix + "_RecoJet_hadronFlavour")->Fill(rjet.hadronFlavour, weight);
  }
}

void AnalysisDriverSVTagger::bookHistos_SVs(std::string const& h_prefix) {
  addTH1D(h_prefix + "_SV_n", linvec(-10, 1, 20));
  addTH1D(h_prefix + "_SV_pt", linvec(0, 5, 48));
  addTH1D(h_prefix + "_SV_pt_num", linvec(0, 5, 48));
  addTH1D(h_prefix + "_SV_eta", linvec(-3, 0.1, 60));
  addTH1D(h_prefix + "_SV_eta_num", linvec(-3, 0.1, 60));
  addTH1D(h_prefix + "_SV_phi", linvec(-3.15, 0.1, 63));
  addTH1D(h_prefix + "_SV_phi_num", linvec(-3.15, 0.1, 63));
  addTH1D(h_prefix + "_SV_mass", linvec(0,0.1,65));
  addTH1D(h_prefix + "_SV_mass_num", linvec(0, 5, 30));
  addTH1D(h_prefix + "_SV_dxy", linvec(0,0.1 ,50));
  addTH1D(h_prefix + "_SV_dxySig", linvec(0,1,30));
  addTH1D(h_prefix + "_SV_pAngle", linvec(-10,0.10,1000));
  addTH1D(h_prefix + "_SV_ntracks", linvec(0,1,20));
}

void AnalysisDriverSVTagger::fillHistos_SVs(std::string const& h_prefix,
                                            std::vector<AnalysisDriverSVTagger::SV> const& svs,
                                            float const weight) {
  H1(h_prefix + "_SV_n")->Fill(svs.size(), weight);
  for (auto const& sv : svs) {
    H1(h_prefix + "_SV_pt")->Fill(sv.p4.pt(), weight);
    H1(h_prefix + "_SV_eta")->Fill(sv.p4.eta(), weight);
    H1(h_prefix + "_SV_phi")->Fill(sv.p4.phi(), weight);
    H1(h_prefix + "_SV_mass")->Fill(sv.p4.mass(), weight); 
    H1(h_prefix + "_SV_dxy")->Fill(sv.dxy, weight); 
    H1(h_prefix + "_SV_dxySig")->Fill(sv.dxySig, weight);
    H1(h_prefix + "_SV_pAngle")->Fill(sv.pAngle, weight);
    H1(h_prefix + "_SV_ntracks")->Fill(sv.ntracks, weight);
  }   
}

void AnalysisDriverSVTagger::fillHistos_SVs(std::string const& h_prefix,
                                            std::vector<AnalysisDriverSVTagger::SV> const& svs,
                                            std::vector<uint> const& idxs,
                                            float const weight) {
  H1(h_prefix + "_SV_n")->Fill(idxs.size(), weight);
  for (uint idx = 0; idx < idxs.size(); ++idx) {
    assert(idxs.at(idx) < svs.size());
    auto const& sv = svs.at(idxs.at(idx));
    H1(h_prefix + "_SV_pt")->Fill(sv.p4.pt(), weight);
    H1(h_prefix + "_SV_eta")->Fill(sv.p4.eta(), weight);
    H1(h_prefix + "_SV_phi")->Fill(sv.p4.phi(), weight);
    H1(h_prefix + "_SV_mass")->Fill(sv.p4.mass(), weight);
    H1(h_prefix + "_SV_dxy")->Fill(sv.dxy, weight);
    H1(h_prefix + "_SV_dxySig")->Fill(sv.dxySig, weight);
    H1(h_prefix + "_SV_pAngle")->Fill(sv.pAngle, weight);
    H1(h_prefix + "_SV_ntracks")->Fill(sv.ntracks, weight);

    if((sv.dxy<3)&&(sv.p4.pt()<20)&&(sv.dxySig>4)&&(sv.pAngle>0.98)&&(sv.ntracks>=3)){
	H1(h_prefix + "_SV_pt_num")->Fill(sv.p4.pt(), weight);
	H1(h_prefix + "_SV_eta_num")->Fill(sv.p4.eta(), weight);
	H1(h_prefix + "_SV_phi_num")->Fill(sv.p4.phi(), weight);
	H1(h_prefix + "_SV_mass_num")->Fill(sv.p4.mass(), weight);
    }
  }
}

std::vector<AnalysisDriverSVTagger::GenJet> AnalysisDriverSVTagger::getGenJets(float const minPt,
                                                                               float const maxAbsEta,
                                                                               bool const sort) {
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
      genJets.emplace_back();
      genJets.back().p4 = ROOT::Math::PtEtaPhiMVector(
          GenJet_pt->At(genJetIdx), GenJet_eta->At(genJetIdx), GenJet_phi->At(genJetIdx), GenJet_mass->At(genJetIdx));
      genJets.back().hadronFlavour = GenJet_hadronFlavour->At(genJetIdx);
    }
  }

  if (sort)
    std::sort(
        genJets.begin(), genJets.end(), [](GenJet const lhs, GenJet const rhs) { return lhs.p4.pt() > rhs.p4.pt(); });

  return genJets;
}

std::vector<AnalysisDriverSVTagger::RecoJet> AnalysisDriverSVTagger::getRecoJets(float const minPt,
                                                                                 float const maxAbsEta,
                                                                                 bool const sort) {
  auto const nRecoJet = *value_ptr<uint>("nJet", true);
  auto const* RecoJet_pt = array_ptr<float>("Jet_pt", true);
  auto const* RecoJet_eta = array_ptr<float>("Jet_eta", true);
  auto const* RecoJet_phi = array_ptr<float>("Jet_phi", true);
  auto const* RecoJet_mass = array_ptr<float>("Jet_mass", true);
  auto const* RecoJet_hadronFlavour = array_ptr<int>("Jet_hadronFlavour", true);

  std::vector<RecoJet> recoJets;
  recoJets.reserve(nRecoJet);
  for (uint recoJetIdx = 0; recoJetIdx < nRecoJet; ++recoJetIdx) {
    if (RecoJet_pt->At(recoJetIdx) > minPt and std::abs(RecoJet_eta->At(recoJetIdx)) < maxAbsEta) {
      recoJets.emplace_back();
      recoJets.back().p4 = ROOT::Math::PtEtaPhiMVector(RecoJet_pt->At(recoJetIdx),
                                                       RecoJet_eta->At(recoJetIdx),
                                                       RecoJet_phi->At(recoJetIdx),
                                                       RecoJet_mass->At(recoJetIdx));
      recoJets.back().hadronFlavour = RecoJet_hadronFlavour->At(recoJetIdx);
    }
  }

  if (sort)
    std::sort(recoJets.begin(), recoJets.end(), [](RecoJet const lhs, RecoJet const rhs) {
      return lhs.p4.pt() > rhs.p4.pt();
    });

  return recoJets;
}

std::vector<AnalysisDriverSVTagger::SV> AnalysisDriverSVTagger::getSVs(float const minPt,
                                                                       float const maxAbsEta,
                                                                       bool const sort) {
  auto const nSV = *value_ptr<uint>("nSV", true);
  auto const* SV_pt = array_ptr<float>("SV_pt", true);
  auto const* SV_eta = array_ptr<float>("SV_eta", true);
  auto const* SV_phi = array_ptr<float>("SV_phi", true);
  auto const* SV_mass = array_ptr<float>("SV_mass", true);
  auto const* SV_dxy = array_ptr<float>("SV_dxy", true);  
  auto const* SV_dxySig = array_ptr<float>("SV_dxySig", true);
  auto const* SV_pAngle = array_ptr<float>("SV_pAngle", true);
  auto const* SV_ntracks = array_ptr<unsigned char>("SV_ntracks", true);
 

  std::vector<SV> recoSVs;
  recoSVs.reserve(nSV);
  for (uint recoSVIdx = 0; recoSVIdx < nSV; ++recoSVIdx) {
    if (SV_pt->At(recoSVIdx) > minPt and std::abs(SV_eta->At(recoSVIdx)) < maxAbsEta) {
      recoSVs.emplace_back();

      recoSVs.back().p4 = ROOT::Math::PtEtaPhiMVector(
          SV_pt->At(recoSVIdx), SV_eta->At(recoSVIdx), SV_phi->At(recoSVIdx), SV_mass->At(recoSVIdx));
      recoSVs.back().dxy = SV_dxy->At(recoSVIdx);
      recoSVs.back().dxySig = SV_dxySig->At(recoSVIdx);
      recoSVs.back().pAngle = SV_pAngle->At(recoSVIdx);
      recoSVs.back().ntracks = SV_ntracks->At(recoSVIdx);  
    }
  }

  if (sort)
    std::sort(recoSVs.begin(), recoSVs.end(), [](SV const lhs, SV const rhs) { return lhs.p4.pt() > rhs.p4.pt(); });

  return recoSVs;
}
