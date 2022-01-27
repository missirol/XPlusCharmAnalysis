#include <XPlusCharmAnalysis/FlavourTagging/interface/AnalysisDriverPartTagger.h>
#include <XPlusCharmAnalysis/Core/interface/Utils.h>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <numeric>
#include <cmath>

#include <Math/GenVector/VectorUtil.h>

AnalysisDriverPartTagger::AnalysisDriverPartTagger(const std::string& tfile,
                                                   const std::string& ttree,
                                                   const std::string& outputFilePath,
                                                   const std::string& outputFileMode)
  : AnalysisDriverPartTagger(outputFilePath, outputFileMode) {
  setInputTTree(tfile, ttree);
}

AnalysisDriverPartTagger::AnalysisDriverPartTagger(const std::string& outputFilePath, const std::string& outputFileMode)
  : AnalysisDriverBase(outputFilePath, outputFileMode) {}

void AnalysisDriverPartTagger::init() {
   
  addTH1D("eventsProcessed", {0, 1});

  bookHistos_RecoJets("AllGood");
  bookHistos_SVs("AllGood");
  bookHistos_GenParts("AllGood");

  bookHistos_SVs("NotMatchedToGenPart");
  bookHistos_SVs("MatchedToGenPartL");
  bookHistos_SVs("MatchedToGenPartC");
  bookHistos_SVs("MatchedToGenPartB");

  bookHistos_GenParts("MatchedToSVL");
  bookHistos_GenParts("MatchedToSVC");
  bookHistos_GenParts("MatchedToSVB");

}

void AnalysisDriverPartTagger::analyze() {
  H1("eventsProcessed")->Fill(0.5, 1.);

  auto const genWeight = *value_ptr<float>("genWeight", true);

  auto weight = genWeight;
 
  auto const goodGenParts = getGenParts(-1., true);
  fillHistos_GenParts("AllGood", goodGenParts, weight);
  
  auto const goodRecoJets = getRecoJets(20., 2.5, true);
  fillHistos_RecoJets("AllGood", goodRecoJets, weight);
  
  auto const goodSVs = getSVs(-1.,3.0, true);
  fillHistos_SVs("AllGood", goodSVs, weight);
 
  std::vector<uint> goodSVIdxs_NotMatchedToGenPart, goodSVIdxs_MatchedToGenPartL, goodSVIdxs_MatchedToGenPartC,
    goodSVIdxs_MatchedToGenPartB;

  goodSVIdxs_NotMatchedToGenPart.reserve(goodSVs.size());
  goodSVIdxs_MatchedToGenPartL.reserve(goodSVs.size());
  goodSVIdxs_MatchedToGenPartC.reserve(goodSVs.size());
  goodSVIdxs_MatchedToGenPartB.reserve(goodSVs.size());

  std::vector<uint> goodGenPartIdxs_MatchedToSVL,goodGenPartIdxs_MatchedToSVC,goodGenPartIdxs_MatchedToSVB;

  goodGenPartIdxs_MatchedToSVL.reserve(goodGenParts.size());
  goodGenPartIdxs_MatchedToSVC.reserve(goodGenParts.size());
  goodGenPartIdxs_MatchedToSVB.reserve(goodGenParts.size());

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

    int goodGenPart_idx = -1;
    int GenPart_Flav=-9999;
    bool B_meson=false;
    bool D_meson=false;
    bool light=false;

    for (uint gj_i = 0; gj_i < goodGenParts.size(); ++gj_i) {
      auto const& gpart = goodGenParts.at(gj_i);
      auto const dr = ROOT::Math::VectorUtil::DeltaR(sv.p4, gpart.p4);

      if (dr < 0.4){

	if(std::abs(gpart.pdgId) ==511 || std::abs(gpart.pdgId) ==521 ||std::abs(gpart.pdgId) ==513 ||std::abs(gpart.pdgId) ==523 ||std::abs(gpart.pdgId) ==515 ||std::abs(gpart.pdgId) ==525 ||std::abs(gpart.pdgId) ==531 ||std::abs(gpart.pdgId) ==533 ||std::abs(gpart.pdgId) ==535||std::abs(gpart.pdgId) ==541||std::abs(gpart.pdgId) ==543||std::abs(gpart.pdgId) ==545){
	  B_meson=true;
	}
	else if (std::abs(gpart.pdgId) ==411 || std::abs(gpart.pdgId) ==421 ||std::abs(gpart.pdgId) ==413 ||std::abs(gpart.pdgId) ==423 ||std::abs(gpart.pdgId) ==415 ||std::abs(gpart.pdgId) ==425 ||std::abs(gpart.pdgId) ==431 ||std::abs(gpart.pdgId) ==433 ||std::abs(gpart.pdgId) ==435){
	  D_meson=true;
	}
	//	else {
	//	  light=true;
	//	}
	goodGenPart_idx = gj_i;
      }
      if (dr > 0.8){
	if(std::abs(gpart.pdgId) ==511 || std::abs(gpart.pdgId) ==521 ||std::abs(gpart.pdgId) ==513 ||std::abs(gpart.pdgId) ==523 ||std::abs(gpart.pdgId) ==515 ||std::abs(gpart.pdgId) ==525 ||std::abs(gpart.pdgId)==531 ||std::abs(gpart.pdgId) ==533 ||std::abs(gpart.pdgId) ==535||std::abs(gpart.pdgId) ==541||std::abs(gpart.pdgId) ==543||std::abs(gpart.pdgId) ==545||std::abs(gpart.pdgId) ==411 ||std::abs(gpart.pdgId) ==421 ||std::abs(gpart.pdgId) ==413 ||std::abs(gpart.pdgId) ==423 ||std::abs(gpart.pdgId) ==415 ||std::abs(gpart.pdgId) ==425||std::abs(gpart.pdgId) ==431 ||std::abs(gpart.pdgId) ==433 ||std::abs(gpart.pdgId) ==435){
	  light=true;
	  goodGenPart_idx = gj_i;
	}
      }
    }
    if(B_meson==true){
      GenPart_Flav=5;}
    else if(D_meson==true){
      GenPart_Flav=4;}
    else if(light==true){
      GenPart_Flav=0;}
    
    if (GenPart_Flav == 5){
      goodSVIdxs_MatchedToGenPartB.emplace_back(sv_idx);
      goodGenPartIdxs_MatchedToSVB.emplace_back(uint(goodGenPart_idx));
    }
    else if (GenPart_Flav == 4){
      goodSVIdxs_MatchedToGenPartC.emplace_back(sv_idx);
      goodGenPartIdxs_MatchedToSVC.emplace_back(uint(goodGenPart_idx));
    }
    else if (GenPart_Flav == 0){
      goodSVIdxs_MatchedToGenPartL.emplace_back(sv_idx);
      goodGenPartIdxs_MatchedToSVL.emplace_back(uint(goodGenPart_idx));
    }
    else{
      goodSVIdxs_NotMatchedToGenPart.emplace_back(sv_idx);
    }
  }


  fillHistos_SVs("NotMatchedToGenPart", goodSVs, goodSVIdxs_NotMatchedToGenPart, weight);
  fillHistos_SVs("MatchedToGenPartL", goodSVs, goodSVIdxs_MatchedToGenPartL, weight);
  fillHistos_SVs("MatchedToGenPartC", goodSVs, goodSVIdxs_MatchedToGenPartC, weight);
  fillHistos_SVs("MatchedToGenPartB", goodSVs, goodSVIdxs_MatchedToGenPartB, weight);

  fillHistos_GenParts("MatchedToSVL", goodGenParts, goodGenPartIdxs_MatchedToSVL, weight);
  fillHistos_GenParts("MatchedToSVC", goodGenParts, goodGenPartIdxs_MatchedToSVC, weight);
  fillHistos_GenParts("MatchedToSVB", goodGenParts, goodGenPartIdxs_MatchedToSVB, weight);

}

std::vector<float> AnalysisDriverPartTagger::linvec(float const start, float const step, uint const nsteps) const {
   std::vector<float> ret(nsteps + 1);
   for (uint idx = 0; idx <= nsteps; ++idx) {
     ret.at(idx) = start + step * idx;
   }

   return ret; 
}



void AnalysisDriverPartTagger::bookHistos_RecoJets(std::string const& h_prefix) {
  addTH1D(h_prefix + "_RecoJet_pt", linvec(0, 5, 48));
  addTH1D(h_prefix + "_RecoJet_eta", linvec(-3, 0.1, 60));
  addTH1D(h_prefix + "_RecoJet_phi", linvec(-3.15, 0.1, 63));
  addTH1D(h_prefix + "_RecoJet_mass", linvec(0, 5, 30));
  addTH1D(h_prefix + "_RecoJet_hadronFlavour", linvec(0, 1, 7));
}

void AnalysisDriverPartTagger::fillHistos_RecoJets(std::string const& h_prefix,
                                                 std::vector<AnalysisDriverPartTagger::RecoJet> const& recojets,
                                                 float const weight) {
  for (auto const& rjet : recojets) {
    H1(h_prefix + "_RecoJet_pt")->Fill(rjet.p4.pt(), weight);
    H1(h_prefix + "_RecoJet_eta")->Fill(rjet.p4.eta(), weight);
    H1(h_prefix + "_RecoJet_phi")->Fill(rjet.p4.phi(), weight);
    H1(h_prefix + "_RecoJet_mass")->Fill(rjet.p4.mass(), weight);
    H1(h_prefix + "_RecoJet_hadronFlavour")->Fill(rjet.hadronFlavour, weight);
  }
}

void AnalysisDriverPartTagger::bookHistos_SVs(std::string const& h_prefix) {
  addTH1D(h_prefix + "_SV_n", linvec(0,0.1,50));
  addTH1D(h_prefix + "_SV_pt", linvec(0, 5,5));
  addTH1D(h_prefix + "_SV_pt_num", linvec(0, 5,5));
  addTH1D(h_prefix + "_SV_eta", linvec(-3.0, 0.1, 60));
  addTH1D(h_prefix + "_SV_eta_num", linvec(-3.0, 0.1, 60));
  addTH1D(h_prefix + "_SV_phi", linvec(-3.15, 0.1, 63));
  addTH1D(h_prefix + "_SV_phi_num", linvec(-3.15, 0.1, 63));
  addTH1D(h_prefix + "_SV_mass", linvec(0,0.1,65));
  addTH1D(h_prefix + "_SV_mass_num", linvec(0, 5, 30));
  addTH1D(h_prefix + "_SV_dxy", linvec(0,0.1 ,50));
  addTH1D(h_prefix + "_SV_dxySig", linvec(0,1,100));
  addTH1D(h_prefix + "_SV_pAngle", linvec(-1,0.002,2000));
  //  addTH1D(h_prefix + "_SV_ntracks", linvec(0,1,20));
  addTH1D(h_prefix + "_SV_ndof", linvec(0,1,20));
  addTH1D(h_prefix + "_SV_ndof_num", linvec(0,1,20));
  addTH1D(h_prefix + "_SV_dlenSig", linvec(0,1,100));
  addTH1D(h_prefix + "_SV_dlenSig_num", linvec(0,1,100));

}


void AnalysisDriverPartTagger::fillHistos_SVs(std::string const& h_prefix,
                                            std::vector<AnalysisDriverPartTagger::SV> const& svs,
                                            float const weight) {
  H1(h_prefix + "_SV_n")->Fill(svs.size(), weight);
  for (auto const& sv : svs) {
    H1(h_prefix + "_SV_pt")->Fill(sv.p4.pt(), weight);
    H1(h_prefix + "_SV_eta")->Fill(sv.p4.eta(), weight);
    H1(h_prefix + "_SV_phi")->Fill(sv.p4.phi(), weight);
    H1(h_prefix + "_SV_mass")->Fill(sv.p4.mass(), weight);
    H1(h_prefix + "_SV_dxy")->Fill(sv.dxy, weight);
    H1(h_prefix + "_SV_dxySig")->Fill(sv.dxySig, weight);
    H1(h_prefix + "_SV_pAngle")->Fill(-cos(sv.pAngle), weight);
    // H1(h_prefix + "_SV_ntracks")->Fill(sv.ntracks, weight);
    H1(h_prefix + "_SV_ndof")->Fill(sv.ndof, weight);  
    H1(h_prefix + "_SV_dlenSig")->Fill(sv.dlenSig, weight);
  }
}

void AnalysisDriverPartTagger::fillHistos_SVs(std::string const& h_prefix,
                                            std::vector<AnalysisDriverPartTagger::SV> const& svs,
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
    H1(h_prefix + "_SV_pAngle")->Fill(-cos(sv.pAngle), weight);
    // H1(h_prefix + "_SV_ntracks")->Fill(sv.ntracks, weight);
    H1(h_prefix + "_SV_ndof")->Fill(sv.ndof, weight); 
    H1(h_prefix + "_SV_dlenSig")->Fill(sv.dlenSig, weight);
    if((sv.dxy<3)&&(sv.p4.pt()<20)&&(sv.dlenSig>4)&&(-cos(sv.pAngle)>0.98)&&(sv.ndof>=1)){
      H1(h_prefix + "_SV_pt_num")->Fill(sv.p4.pt(), weight);
      H1(h_prefix + "_SV_eta_num")->Fill(sv.p4.eta(), weight);
      H1(h_prefix + "_SV_phi_num")->Fill(sv.p4.phi(), weight);
      H1(h_prefix + "_SV_mass_num")->Fill(sv.p4.mass(), weight);
      H1(h_prefix + "_SV_ndof_num")->Fill(sv.ndof, weight);   
      H1(h_prefix + "_SV_dlenSig_num")->Fill(sv.dlenSig, weight);
    }
  }
}


void AnalysisDriverPartTagger::bookHistos_GenParts(std::string const& h_prefix) {
  addTH1D(h_prefix + "_GenPart_n", linvec(0, 1, 10));  
  addTH1D(h_prefix + "_GenPart_pt", linvec(0, 5, 48));
  addTH1D(h_prefix + "_GenPart_eta", linvec(-3, 0.1, 60));
  addTH1D(h_prefix + "_GenPart_phi", linvec(-3.15, 0.1, 63));
  addTH1D(h_prefix + "_GenPart_mass", linvec(0,0.1,65));
}

void AnalysisDriverPartTagger::fillHistos_GenParts(std::string const& h_prefix,
						   std::vector<AnalysisDriverPartTagger::GenPart> const& genparts,
						   float const weight) {
  H1(h_prefix + "_GenPart_n")->Fill(genparts.size(), weight);  
  for (auto const& gpart : genparts) {
    H1(h_prefix + "_GenPart_pt")->Fill(gpart.p4.pt(), weight);
    H1(h_prefix + "_GenPart_eta")->Fill(gpart.p4.eta(), weight);
    H1(h_prefix + "_GenPart_phi")->Fill(gpart.p4.phi(), weight);
    H1(h_prefix + "_GenPart_mass")->Fill(gpart.p4.mass(), weight);
  }
}

void AnalysisDriverPartTagger::fillHistos_GenParts(std::string const& h_prefix,
						   std::vector<AnalysisDriverPartTagger::GenPart> const& genparts,
						   std::vector<uint> const& idxs,
						   float const weight) {
  H1(h_prefix + "_GenPart_n")->Fill(idxs.size(), weight);
  for (uint idx = 0; idx < idxs.size(); ++idx) {
    assert(idxs.at(idx) < genparts.size());
    auto const& gpart = genparts.at(idxs.at(idx));
    H1(h_prefix + "_GenPart_pt")->Fill(gpart.p4.pt(), weight);
    H1(h_prefix + "_GenPart_eta")->Fill(gpart.p4.eta(), weight);
    H1(h_prefix + "_GenPart_phi")->Fill(gpart.p4.phi(), weight);
    H1(h_prefix + "_GenPart_mass")->Fill(gpart.p4.mass(), weight);
  }
}


std::vector<AnalysisDriverPartTagger::GenPart> AnalysisDriverPartTagger::getGenParts(float const minPt,
                                                                               bool const sort) {
  auto const nGenPart = *value_ptr<uint>("nGenPart", true);
  auto const* GenPart_pt = array_ptr<float>("GenPart_pt", true);
  auto const* GenPart_eta = array_ptr<float>("GenPart_eta", true);
  auto const* GenPart_phi = array_ptr<float>("GenPart_phi", true);
  auto const* GenPart_mass = array_ptr<float>("GenPart_mass", true);
  auto const* GenPart_pdgId = array_ptr<int>("GenPart_pdgId", true);

  std::vector<GenPart> genParts;
  genParts.reserve(nGenPart);
  for (uint genPartIdx = 0; genPartIdx < nGenPart; ++genPartIdx) {
    if (GenPart_pt->At(genPartIdx) > minPt) {
      genParts.emplace_back();
      genParts.back().p4 = ROOT::Math::PtEtaPhiMVector(
						       GenPart_pt->At(genPartIdx), GenPart_eta->At(genPartIdx), GenPart_phi->At(genPartIdx), GenPart_mass->At(genPartIdx));
      genParts.back().pdgId = GenPart_pdgId->At(genPartIdx);   

    }
  }

  if (sort)
    std::sort(
	      genParts.begin(), genParts.end(), [](GenPart const lhs, GenPart const rhs) { return lhs.p4.pt() > rhs.p4.pt(); });

  return genParts;
}

std::vector<AnalysisDriverPartTagger::RecoJet> AnalysisDriverPartTagger::getRecoJets(float const minPt,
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
std::vector<AnalysisDriverPartTagger::SV> AnalysisDriverPartTagger::getSVs(float const minPt,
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
  //auto const* SV_ntracks = array_ptr<unsigned char>("SV_ntracks", true);
  auto const* SV_ndof = array_ptr<float>("SV_ndof", true);
  auto const* SV_dlenSig = array_ptr<float>("SV_dlenSig", true);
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
      //recoSVs.back().ntracks = SV_ntracks->At(recoSVIdx);
      recoSVs.back().ndof = SV_ndof->At(recoSVIdx);
      recoSVs.back().dlenSig = SV_dlenSig->At(recoSVIdx);
    }
  }

  if (sort)
    std::sort(recoSVs.begin(), recoSVs.end(), [](SV const lhs, SV const rhs) { return lhs.p4.pt() > rhs.p4.pt(); });

  return recoSVs;
}

