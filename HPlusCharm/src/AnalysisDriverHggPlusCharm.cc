#include <XPlusCharmAnalysis/HPlusCharm/interface/AnalysisDriverHggPlusCharm.h>
#include <XPlusCharmAnalysis/Core/interface/Utils.h>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <numeric>
#include <cmath>

#include <Math/GenVector/VectorUtil.h>

AnalysisDriverHggPlusCharm::AnalysisDriverHggPlusCharm(const std::string& tfile,
                                                       const std::string& ttree,
                                                       const std::string& outputFilePath,
                                                       const std::string& outputFileMode)
    : AnalysisDriverHggPlusCharm(outputFilePath, outputFileMode) {
  setInputTTree(tfile, ttree);
}

AnalysisDriverHggPlusCharm::AnalysisDriverHggPlusCharm(const std::string& outputFilePath,
                                                       const std::string& outputFileMode)
    : AnalysisDriverBase(outputFilePath, outputFileMode) {}

// pre-event-loop initialization
//   - actions prior to event loop, e.g.
//     creation of output histograms/trees,
//     configuration of global parameters
void AnalysisDriverHggPlusCharm::init() {
  photonPt1_min_ = 35.;
  photonPt2_min_ = 25.;

  diphotonMass_min_ = 100.;

  // histogram: events counter
  addTH1D("eventsProcessed", {0, 1});
  addTH1D("hasGoodDiphotonKinOnlyGEN", {0, 1});
  addTH1D("hasGoodDiphotonKinOnly", {0, 1});
  addTH1D("hasGoodDiphoton", {0, 1});
  addTH1D("passesHLT", {0, 1});

  bookHistos_diphoton("passesHLT");

  addTH1D("passesHLT_charmGenPart_pt", linvec(0, 5, 48));
  addTH1D("passesHLT_charmGenPart_eta", linvec(-6, 0.1, 120));

  addTH1D("passesHLT_charmGenJet_pt", linvec(0, 5, 48));
  addTH1D("passesHLT_charmGenJet_eta", linvec(-3, 0.1, 60));

  addTH1D("passesHLT_charmJet_pt", linvec(0, 5, 48));
  addTH1D("passesHLT_charmJet_eta", linvec(-3, 0.1, 60));
  addTH2D("passesHLT_charmJet_deepCSVCvsB_vs_deepCSVCvsL", linvec(0., 0.05, 20), linvec(0., 0.05, 20));
  addTH2D("passesHLT_charmJet_deepJetCvsB_vs_deepJetCvsL", linvec(0., 0.05, 20), linvec(0., 0.05, 20));

  addTH1D("oneCTaggedJet_deepCSVM", {0, 1});
  addTH1D("oneCTaggedJet_deepJetM", {0, 1});
}

// event analysis: function executed inside the event loop
void AnalysisDriverHggPlusCharm::analyze() {
  H1("eventsProcessed")->Fill(0.5, 1.);

  auto const genWeight = *value_ptr<float>("genWeight", true);

  float weight(1.);
  if (not hasOption("weight")) {
    weight = genWeight;
  }
  //!! FIXME add cases for weights corresponding to muR/F-scale and PDF variations
  //  else if(getOption("weight") == "syst_muR2p0_muF1p0"){ weight = genWeight * ; }
  else {
    throw std::runtime_error(getOption("weight"));
  }

  auto const nGenPart = *value_ptr<uint>("nGenPart", true);
  auto const* GenPart_pt = array_ptr<float>("GenPart_pt", true);
  auto const* GenPart_eta = array_ptr<float>("GenPart_eta", true);
  auto const* GenPart_phi = array_ptr<float>("GenPart_phi", true);
  auto const* GenPart_mass = array_ptr<float>("GenPart_mass", true);
  auto const* GenPart_pdgId = array_ptr<int>("GenPart_pdgId", true);
  auto const* GenPart_genPartIdxMother = array_ptr<int>("GenPart_genPartIdxMother", true);

  uint numOfGenPhotonsAbovePt1(0), numOfGenPhotonsAbovePt2(0);
  for (uint idx = 0; idx < nGenPart; ++idx) {
    if (not(std::abs(GenPart_pdgId->At(idx)) == 22) and (GenPart_pdgId->At(GenPart_genPartIdxMother->At(idx)) == 25))
      continue;

    auto const isEB = std::abs(GenPart_eta->At(idx)) < 1.4442;
    auto const isEE = std::abs(GenPart_eta->At(idx)) > 1.556 and std::abs(GenPart_eta->At(idx)) < 2.5;
    if (not(isEB or isEE))
      continue;

    if (GenPart_pt->At(idx) > photonPt1_min_)
      ++numOfGenPhotonsAbovePt1;
    if (GenPart_pt->At(idx) > photonPt2_min_)
      ++numOfGenPhotonsAbovePt2;
  }

  if ((numOfGenPhotonsAbovePt2 > 1) and (numOfGenPhotonsAbovePt1 > 0)) {
    H1("hasGoodDiphotonKinOnlyGEN")->Fill(0.5, weight);
  }

  auto const nPhoton = *value_ptr<uint>("nPhoton", true);
  auto const* Photon_pt = array_ptr<float>("Photon_pt", true);
  auto const* Photon_eta = array_ptr<float>("Photon_eta", true);
  auto const* Photon_phi = array_ptr<float>("Photon_phi", true);
  auto const* Photon_mass = array_ptr<float>("Photon_mass", true);

  auto const* Photon_isScEtaEB = array_ptr<bool>("Photon_isScEtaEB", true);
  auto const* Photon_isScEtaEE = array_ptr<bool>("Photon_isScEtaEE", true);
  auto const* Photon_mvaID = array_ptr<bool>("Photon_mvaID_WP90", true);
  auto const* Photon_electronVeto = array_ptr<bool>("Photon_electronVeto", true);
  auto const* Photon_r9 = array_ptr<float>("Photon_r9", true);
  //  auto const* Photon_eCorr = array_ptr<float>("Photon_eCorr", true);

  //  auto const run = *value_ptr<uint>("run", true);
  //  auto const luminosityBlock = *value_ptr<uint>("luminosityBlock", true);
  //  auto const event = *value_ptr<unsigned long long>("event", true);

  // photon indices
  std::vector<uint> goodPhotonIdxs_kinOnly;
  goodPhotonIdxs_kinOnly.reserve(nPhoton);
  for (uint photonIdx = 0; photonIdx < nPhoton; ++photonIdx) {
    if (Photon_pt->At(photonIdx) <= photonPt2_min_)
      continue;
    if (not(Photon_isScEtaEB->At(photonIdx) || Photon_isScEtaEE->At(photonIdx)))
      continue;
    goodPhotonIdxs_kinOnly.emplace_back(photonIdx);
  }

  // pt-sorting of photon indices
  std::sort(
      goodPhotonIdxs_kinOnly.begin(),
      goodPhotonIdxs_kinOnly.end(),
      [Photon_pt](size_t const id1, size_t const id2) -> bool { return Photon_pt->At(id1) > Photon_pt->At(id2); });

  // photon container
  Photons<16> photons;
  photons.size = goodPhotonIdxs_kinOnly.size() < 16 ? goodPhotonIdxs_kinOnly.size() : 16;
  for (uint idx = 0; idx < photons.size; ++idx) {
    auto const photonIdx = goodPhotonIdxs_kinOnly.at(idx);
    photons.p4[idx] = ROOT::Math::PtEtaPhiMVector(
        Photon_pt->At(photonIdx), Photon_eta->At(photonIdx), Photon_phi->At(photonIdx), Photon_mass->At(photonIdx));
    photons.mvaID[idx] = Photon_mvaID->At(photonIdx);
    photons.electronVeto[idx] = Photon_electronVeto->At(photonIdx);
    photons.r9[idx] = Photon_r9->At(photonIdx);
  }

  uint photonIdx1_kinOnly(0), photonIdx2_kinOnly(0);
  auto const hasGoodDiphoton_kinOnly = hasGoodPhotonPair(photons, photonIdx1_kinOnly, photonIdx2_kinOnly);
  if (not hasGoodDiphoton_kinOnly) {
    //    if(getOption("verbose"))
    //      std::cout << "run==" << run << " && luminosityBlock==" << luminosityBlock << " && event==" << event << std::endl;
    return;
  }

  H1("hasGoodDiphotonKinOnly")->Fill(0.5, weight);

  uint photonIdx1(0), photonIdx2(0);
  auto const hasGoodDiphoton = hasGoodPhotonPair(photons, photonIdx1, photonIdx2, true);
  if (not hasGoodDiphoton)
    return;

  H1("hasGoodDiphoton")->Fill(0.5, weight);

  auto const passesHLT = *value_ptr<bool>("HLT_Diphoton30_22_R9Id_OR_IsoCaloId_AND_HE_R9Id_Mass90", true);
  if (not passesHLT)
    return;

  H1("passesHLT")->Fill(0.5, weight);

  fillHistos_diphoton("passesHLT", photons, photonIdx1, photonIdx2, weight);

  int charm_genPartIdx(-1);
  for (uint idx = 0; idx < nGenPart; ++idx) {
    if (GenPart_genPartIdxMother->At(idx) != 0)
      continue;
    if (std::abs(GenPart_pdgId->At(idx)) != 4)
      continue;

    charm_genPartIdx = idx;
    break;
  }

  if (charm_genPartIdx < 0)
    throw std::runtime_error("gen charm not found");

  auto const charm_genPart_p4 = ROOT::Math::PtEtaPhiMVector(GenPart_pt->At(charm_genPartIdx),
                                                            GenPart_eta->At(charm_genPartIdx),
                                                            GenPart_phi->At(charm_genPartIdx),
                                                            GenPart_mass->At(charm_genPartIdx));

  H1("passesHLT_charmGenPart_pt")->Fill(charm_genPart_p4.pt(), weight);
  H1("passesHLT_charmGenPart_eta")->Fill(charm_genPart_p4.eta(), weight);

  auto const nGenJet = *value_ptr<uint>("nGenJet", true);
  auto const* GenJet_pt = array_ptr<float>("GenJet_pt", true);
  auto const* GenJet_eta = array_ptr<float>("GenJet_eta", true);
  auto const* GenJet_phi = array_ptr<float>("GenJet_phi", true);
  auto const* GenJet_mass = array_ptr<float>("GenJet_mass", true);
  auto const* GenJet_hadronFlavour = array_ptr<unsigned char>("GenJet_hadronFlavour", true);

  auto const nJet = *value_ptr<uint>("nJet", true);
  auto const* Jet_pt = array_ptr<float>("Jet_pt", true);
  auto const* Jet_eta = array_ptr<float>("Jet_eta", true);
  auto const* Jet_phi = array_ptr<float>("Jet_phi", true);
  auto const* Jet_mass = array_ptr<float>("Jet_mass", true);
  auto const* Jet_hadronFlavour = array_ptr<int>("Jet_hadronFlavour", true);
  auto const* Jet_btagDeepB = array_ptr<float>("Jet_btagDeepB", true);
  auto const* Jet_btagDeepC = array_ptr<float>("Jet_btagDeepC", true);
  auto const* Jet_btagDeepFlavB = array_ptr<float>("Jet_btagDeepFlavB", true);
  auto const* Jet_btagDeepFlavC = array_ptr<float>("Jet_btagDeepFlavC", true);

  int charm_genJetIdx(-1);
  for (uint idx = 0; idx < nGenJet; ++idx) {
    if (not(GenJet_pt->At(idx) > 20. and std::abs(GenJet_eta->At(idx)) < 2.5 and GenJet_hadronFlavour->At(idx) == 4))
      continue;

    auto const genJet_p4 =
        ROOT::Math::PtEtaPhiMVector(GenJet_pt->At(idx), GenJet_eta->At(idx), GenJet_phi->At(idx), GenJet_mass->At(idx));
    if (ROOT::Math::VectorUtil::DeltaR(genJet_p4, charm_genPart_p4) >= 0.4)
      continue;

    charm_genJetIdx = idx;
    break;
  }

  if (charm_genJetIdx >= 0) {
    auto const charm_genJet_p4 = ROOT::Math::PtEtaPhiMVector(GenJet_pt->At(charm_genJetIdx),
                                                             GenJet_eta->At(charm_genJetIdx),
                                                             GenJet_phi->At(charm_genJetIdx),
                                                             GenJet_mass->At(charm_genJetIdx));

    H1("passesHLT_charmGenJet_pt")->Fill(charm_genJet_p4.pt(), weight);
    H1("passesHLT_charmGenJet_eta")->Fill(charm_genJet_p4.eta(), weight);

    int charm_jetIdx(-1);
    for (uint idx = 0; idx < nJet; ++idx) {
      if (not(Jet_pt->At(idx) > 25. and std::abs(Jet_eta->At(idx)) < 2.5 and Jet_hadronFlavour->At(idx) == 4))
        continue;

      auto const jet_p4 =
          ROOT::Math::PtEtaPhiMVector(Jet_pt->At(idx), Jet_eta->At(idx), Jet_phi->At(idx), Jet_mass->At(idx));
      if (ROOT::Math::VectorUtil::DeltaR(jet_p4, photons.p4[photonIdx1]) < 0.4)
        continue;
      if (ROOT::Math::VectorUtil::DeltaR(jet_p4, photons.p4[photonIdx2]) < 0.4)
        continue;
      if (ROOT::Math::VectorUtil::DeltaR(jet_p4, charm_genJet_p4) >= 0.4)
        continue;

      charm_jetIdx = idx;
      break;
    }

    if (charm_jetIdx >= 0) {
      auto const charm_jet_p4 = ROOT::Math::PtEtaPhiMVector(
          Jet_pt->At(charm_jetIdx), Jet_eta->At(charm_jetIdx), Jet_phi->At(charm_jetIdx), Jet_mass->At(charm_jetIdx));

      H1("passesHLT_charmJet_pt")->Fill(charm_jet_p4.pt(), weight);
      H1("passesHLT_charmJet_eta")->Fill(charm_jet_p4.eta(), weight);

      auto const deepCSV_b = Jet_btagDeepB->At(charm_jetIdx);
      auto const deepCSV_c = Jet_btagDeepC->At(charm_jetIdx);
      auto const deepCSV_l = 1.f - deepCSV_b - deepCSV_c;
      auto const deepCSV_CvsB = deepCSV_c + deepCSV_b > 0. ? deepCSV_c / (deepCSV_c + deepCSV_b) : -1.f;
      auto const deepCSV_CvsL = deepCSV_c + deepCSV_l > 0. ? deepCSV_c / (deepCSV_c + deepCSV_l) : -1.f;
      H2("passesHLT_charmJet_deepCSVCvsB_vs_deepCSVCvsL")->Fill(deepCSV_CvsB, deepCSV_CvsL, weight);

      auto const deepJet_b = Jet_btagDeepFlavB->At(charm_jetIdx);
      auto const deepJet_c = Jet_btagDeepFlavC->At(charm_jetIdx);
      auto const deepJet_l = 1.f - deepJet_b - deepJet_c;
      auto const deepJet_CvsB = deepJet_c + deepJet_b > 0. ? deepJet_c / (deepJet_c + deepJet_b) : -1.f;
      auto const deepJet_CvsL = deepJet_c + deepJet_l > 0. ? deepJet_c / (deepJet_c + deepJet_l) : -1.f;
      H2("passesHLT_charmJet_deepJetCvsB_vs_deepJetCvsL")->Fill(deepJet_CvsB, deepJet_CvsL, weight);
    }
  }

  uint numOfJetsCTagged_deepCSV(0);
  uint numOfJetsCTagged_deepJet(0);
  for (uint idx = 0; idx < nJet; ++idx) {
    auto const jet_p4 =
        ROOT::Math::PtEtaPhiMVector(Jet_pt->At(idx), Jet_eta->At(idx), Jet_phi->At(idx), Jet_mass->At(idx));
    if (not(jet_p4.pt() > 25. and std::abs(jet_p4.eta()) < 2.5))
      continue;
    if (ROOT::Math::VectorUtil::DeltaR(jet_p4, photons.p4[photonIdx1]) < 0.4)
      continue;
    if (ROOT::Math::VectorUtil::DeltaR(jet_p4, photons.p4[photonIdx2]) < 0.4)
      continue;

    auto const deepCSV_b = Jet_btagDeepB->At(idx);
    auto const deepCSV_c = Jet_btagDeepC->At(idx);
    auto const deepCSV_l = 1.f - deepCSV_b - deepCSV_c;
    auto const deepCSV_CvsB = deepCSV_c + deepCSV_b > 0. ? deepCSV_c / (deepCSV_c + deepCSV_b) : -1.f;
    auto const deepCSV_CvsL = deepCSV_c + deepCSV_l > 0. ? deepCSV_c / (deepCSV_c + deepCSV_l) : -1.f;

    if (deepCSV_CvsL > 0.137 and deepCSV_CvsB > 0.29)
      ++numOfJetsCTagged_deepCSV;

    auto const deepJet_b = Jet_btagDeepFlavB->At(idx);
    auto const deepJet_c = Jet_btagDeepFlavC->At(idx);
    auto const deepJet_l = 1.f - deepJet_b - deepJet_c;
    auto const deepJet_CvsB = deepJet_c + deepJet_b > 0. ? deepJet_c / (deepJet_c + deepJet_b) : -1.f;
    auto const deepJet_CvsL = deepJet_c + deepJet_l > 0. ? deepJet_c / (deepJet_c + deepJet_l) : -1.f;

    if (deepJet_CvsL > 0.085 and deepJet_CvsB > 0.29)
      ++numOfJetsCTagged_deepJet;
  }

  if (numOfJetsCTagged_deepCSV == 1)
    H1("oneCTaggedJet_deepCSVM")->Fill(0.5, weight);
  if (numOfJetsCTagged_deepJet == 1)
    H1("oneCTaggedJet_deepJetM")->Fill(0.5, weight);
}

std::vector<float> AnalysisDriverHggPlusCharm::linvec(float const start, float const step, uint const nsteps) const {
  std::vector<float> ret(nsteps + 1);
  for (uint idx = 0; idx <= nsteps; ++idx) {
    ret.at(idx) = start + step * idx;
  }

  return ret;
}

void AnalysisDriverHggPlusCharm::bookHistos_diphoton(std::string const& h_prefix) {
  addTH1D(h_prefix + "_photon1_pt", linvec(0, 5, 48));
  addTH1D(h_prefix + "_photon1_eta", linvec(-3, 0.1, 60));
  addTH1D(h_prefix + "_photon1_r9", linvec(0, 0.05, 40));

  addTH1D(h_prefix + "_photon2_pt", linvec(0, 5, 48));
  addTH1D(h_prefix + "_photon2_eta", linvec(-3, 0.1, 60));
  addTH1D(h_prefix + "_photon2_r9", linvec(0, 0.05, 40));

  addTH1D(h_prefix + "_diphoton_mass", linvec(100, 0.5, 100));
  addTH1D(h_prefix + "_diphoton_pt", linvec(0, 5, 48));
  addTH1D(h_prefix + "_diphoton_eta", linvec(-6, 0.2, 60));
  addTH1D(h_prefix + "_diphoton_phi", linvec(-3.15, 0.1, 63));
  addTH1D(h_prefix + "_diphoton_deta", linvec(-6, 0.2, 60));
  addTH1D(h_prefix + "_diphoton_dR", linvec(0, 0.1, 60));
}

void AnalysisDriverHggPlusCharm::fillHistos_diphoton(std::string const& h_prefix,
                                                     Photons<16> const& photons,
                                                     uint const photonIdx1,
                                                     uint const photonIdx2,
                                                     float const weight) {
  H1(h_prefix + "_photon1_pt")->Fill(photons.p4[photonIdx1].pt(), weight);
  H1(h_prefix + "_photon1_eta")->Fill(photons.p4[photonIdx1].eta(), weight);
  H1(h_prefix + "_photon1_r9")->Fill(photons.r9[photonIdx1], weight);

  H1(h_prefix + "_photon2_pt")->Fill(photons.p4[photonIdx2].pt(), weight);
  H1(h_prefix + "_photon2_eta")->Fill(photons.p4[photonIdx2].eta(), weight);
  H1(h_prefix + "_photon2_r9")->Fill(photons.r9[photonIdx2], weight);

  auto const diphoton_p4 = photons.p4[photonIdx1] + photons.p4[photonIdx2];

  H1(h_prefix + "_diphoton_mass")->Fill(diphoton_p4.mass(), weight);
  H1(h_prefix + "_diphoton_pt")->Fill(diphoton_p4.pt(), weight);
  H1(h_prefix + "_diphoton_eta")->Fill(diphoton_p4.eta(), weight);
  H1(h_prefix + "_diphoton_phi")->Fill(diphoton_p4.phi(), weight);
  H1(h_prefix + "_diphoton_deta")->Fill(photons.p4[photonIdx1].eta() - photons.p4[photonIdx2].eta(), weight);
  H1(h_prefix + "_diphoton_dR")
      ->Fill(ROOT::Math::VectorUtil::DeltaR(photons.p4[photonIdx1], photons.p4[photonIdx2]), weight);
}

bool AnalysisDriverHggPlusCharm::hasGoodPhotonPair(Photons<16> const& photons,
                                                   uint& index1,
                                                   uint& index2,
                                                   bool const requireID) const {
  for (uint i1 = 0; i1 < photons.size; ++i1) {
    if (photons.p4[i1].pt() <= photonPt1_min_)
      continue;

    if (requireID and (not(photons.mvaID[i1] and photons.electronVeto[i1])))
      continue;

    for (uint i2 = i1 + 1; i2 < photons.size; ++i2) {
      if (requireID and (not(photons.mvaID[i2] and photons.electronVeto[i2])))
        continue;

      if ((photons.p4[i1] + photons.p4[i2]).mass() > diphotonMass_min_) {
        index1 = i1;
        index2 = i2;
        return true;
      }
    }
  }

  return false;
}
