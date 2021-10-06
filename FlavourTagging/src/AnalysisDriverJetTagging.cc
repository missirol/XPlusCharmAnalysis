#include <XPlusCharmAnalysis/FlavourTagging/interface/AnalysisDriverJetTagger.h>
#include <XPlusCharmAnalysis/Core/interface/Utils.h>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <numeric>
#include <cmath>

#include <Math/GenVector/VectorUtil.h>

AnalysisDriverJetTagger::AnalysisDriverJetTagger(const std::string& tfile, const std::string& ttree, const std::string& outputFilePath, const std::string& outputFileMode) : AnalysisDriverJetTagger(outputFilePath, outputFileMode) {
  setInputTTree(tfile, ttree);
}

AnalysisDriverJetTagger::AnalysisDriverJetTagger(const std::string& outputFilePath, const std::string& outputFileMode)
    : AnalysisDriverBase(outputFilePath, outputFileMode) {}

// pre-event-loop initialization:
// actions prior to event loop, e.g.
//  creation of output histograms/trees,
//  configuration of global parameters
void AnalysisDriverJetTagger::init() {
  // each call to the function addTH1D creates one histogram
  // the 2nd argument of addTH1D corresponds to the list of bin edges:
  // for example, "{0,1}" below means there are two bin edges (0 and 1),
  // so the histo has only one bin between 0 and 1

  // create histograms of the output ROOT file

  // event-counter histograms (unweighted and weighted)
  addTH1D("eventsProcessed", {0, 1});
  addTH1D("eventsProcessedWeighted", {0, 1});

  // histograms for all the reconstructed jets selected for the analysis
  bookHistos_RecoJets("All");

  // histograms filled only for B/C/L reconstructed jets
  bookHistos_RecoJets("B");
  bookHistos_RecoJets("C");
  bookHistos_RecoJets("L");

}

// event analysis: function executed inside the event loop
void AnalysisDriverJetTagger::analyze() {
  H1("eventsProcessed")->Fill(0.5, 1.);

  // GEN weight, use it to fill any histogram for physics, e.g. distributions of jet properties
  auto const weight = *value_ptr<float>("genWeight", true);
  H1("eventsProcessedWeighted")->Fill(0.5, weight);

  // "goodRecoJets": reconstructed jets with pT>20 and |eta|<2.5
  auto const goodRecoJets = getRecoJets(20., 2.5, true);

  // fill histograms for all reconstructed jets
  for (auto const& rjet : goodRecoJets) {

    H1("All_RecoJet_pt")->Fill(rjet.p4.pt(), weight);
    H1("All_RecoJet_eta")->Fill(rjet.p4.eta(), weight);
    H1("All_RecoJet_phi")->Fill(rjet.p4.phi(), weight);
    H1("All_RecoJet_mass")->Fill(rjet.p4.mass(), weight);
    H1("All_RecoJet_hadronFlavour")->Fill(rjet.hadronFlavour, weight);
    H1("All_RecoJet_btagCSVV2")->Fill(rjet.btagCSVV2, weight);
    H1("All_RecoJet_btagDeepB")->Fill(rjet.btagDeepB, weight);
    H1("All_RecoJet_btagDeepFlavB")->Fill(rjet.btagDeepFlavB, weight);

    if(std::abs(rjet.hadronFlavour) == 5){
      
      H1("B_RecoJet_pt")->Fill(rjet.p4.pt(), weight);
      H1("B_RecoJet_eta")->Fill(rjet.p4.eta(), weight);
      H1("B_RecoJet_phi")->Fill(rjet.p4.phi(), weight);
      H1("B_RecoJet_mass")->Fill(rjet.p4.mass(), weight);
      H1("B_RecoJet_hadronFlavour")->Fill(rjet.hadronFlavour, weight);
      H1("B_RecoJet_btagCSVV2")->Fill(rjet.btagCSVV2, weight);
      H1("B_RecoJet_btagDeepB")->Fill(rjet.btagDeepB, weight);
      H1("B_RecoJet_btagDeepFlavB")->Fill(rjet.btagDeepFlavB, weight);
    }

    else if(std::abs(rjet.hadronFlavour) == 4){

      H1("C_RecoJet_pt")->Fill(rjet.p4.pt(), weight);
      H1("C_RecoJet_eta")->Fill(rjet.p4.eta(), weight);
      H1("C_RecoJet_phi")->Fill(rjet.p4.phi(), weight);
      H1("C_RecoJet_mass")->Fill(rjet.p4.mass(), weight);
      H1("C_RecoJet_hadronFlavour")->Fill(rjet.hadronFlavour, weight);
      H1("C_RecoJet_btagCSVV2")->Fill(rjet.btagCSVV2, weight);
      H1("C_RecoJet_btagDeepB")->Fill(rjet.btagDeepB, weight);
      H1("C_RecoJet_btagDeepFlavB")->Fill(rjet.btagDeepFlavB, weight);
    }

    else {

      H1("L_RecoJet_pt")->Fill(rjet.p4.pt(), weight);
      H1("L_RecoJet_eta")->Fill(rjet.p4.eta(), weight);
      H1("L_RecoJet_phi")->Fill(rjet.p4.phi(), weight);
      H1("L_RecoJet_mass")->Fill(rjet.p4.mass(), weight);
      H1("L_RecoJet_hadronFlavour")->Fill(rjet.hadronFlavour, weight);
      H1("L_RecoJet_btagCSVV2")->Fill(rjet.btagCSVV2, weight);
      H1("L_RecoJet_btagDeepB")->Fill(rjet.btagDeepB, weight);
      H1("L_RecoJet_btagDeepFlavB")->Fill(rjet.btagDeepFlavB, weight);
    }
  }

  //Fill histograms with the efficiency for a numerator derived from CSVV2 algorithm

  for (auto const& rjet : goodRecoJets) {
   
    if((std::abs(rjet.hadronFlavour) == 5) && (rjet.btagCSVV2>0.865)){
    
      H1("B_RecoJet_pt_num_CSVV2")->Fill(rjet.p4.pt(), weight);
      H1("B_RecoJet_eta_num_CSVV2")->Fill(rjet.p4.eta(), weight);
      H1("B_RecoJet_phi_num_CSVV2")->Fill(rjet.p4.phi(), weight);
      H1("B_RecoJet_mass_num_CSVV2")->Fill(rjet.p4.mass(), weight);
      H1("B_RecoJet_hadronFlavour_num_CSVV2")->Fill(rjet.hadronFlavour, weight);
    }

    else if((std::abs(rjet.hadronFlavour) == 4) && (rjet.btagCSVV2>0.865)){                                       
      H1("C_RecoJet_pt_num_CSVV2")->Fill(rjet.p4.pt(), weight);                                     
      H1("C_RecoJet_eta_num_CSVV2")->Fill(rjet.p4.eta(), weight);
      H1("C_RecoJet_phi_num_CSVV2")->Fill(rjet.p4.phi(), weight);
      H1("C_RecoJet_mass_num_CSVV2")->Fill(rjet.p4.mass(), weight);
      H1("C_RecoJet_hadronFlavour_num_CSVV2")->Fill(rjet.hadronFlavour, weight);
    }

    else if (rjet.btagCSVV2>0.865){
   
      H1("L_RecoJet_pt_num_CSVV2")->Fill(rjet.p4.pt(), weight);
      H1("L_RecoJet_eta_num_CSVV2")->Fill(rjet.p4.eta(), weight);
      H1("L_RecoJet_phi_num_CSVV2")->Fill(rjet.p4.phi(), weight);
      H1("L_RecoJet_mass_num_CSVV2")->Fill(rjet.p4.mass(), weight);
      H1("L_RecoJet_hadronFlavour_num_CSVV2")->Fill(rjet.hadronFlavour, weight);
    }
  }


  //Fill histograms with the efficiency for a numerator derived from DeepB algorithm                                                                                                                                                        
  for (auto const& rjet : goodRecoJets) {

    if((std::abs(rjet.hadronFlavour) == 5) && (rjet.btagDeepB>0.42)){

      H1("B_RecoJet_pt_num_DeepB")->Fill(rjet.p4.pt(), weight);
      H1("B_RecoJet_eta_num_DeepB")->Fill(rjet.p4.eta(), weight);
      H1("B_RecoJet_phi_num_DeepB")->Fill(rjet.p4.phi(), weight);
      H1("B_RecoJet_mass_num_DeepB")->Fill(rjet.p4.mass(), weight);
      H1("B_RecoJet_hadronFlavour_num_DeepB")->Fill(rjet.hadronFlavour, weight);
    }

    else if((std::abs(rjet.hadronFlavour) == 4) && (rjet.btagDeepB>0.42)){
      H1("C_RecoJet_pt_num_DeepB")->Fill(rjet.p4.pt(), weight);
      H1("C_RecoJet_eta_num_DeepB")->Fill(rjet.p4.eta(), weight);
      H1("C_RecoJet_phi_num_DeepB")->Fill(rjet.p4.phi(), weight);
      H1("C_RecoJet_mass_num_DeepB")->Fill(rjet.p4.mass(), weight);
      H1("C_RecoJet_hadronFlavour_num_DeepB")->Fill(rjet.hadronFlavour, weight);
    }

    else if (rjet.btagDeepB>0.42){

      H1("L_RecoJet_pt_num_DeepB")->Fill(rjet.p4.pt(), weight);
      H1("L_RecoJet_eta_num_DeepB")->Fill(rjet.p4.eta(), weight);
      H1("L_RecoJet_phi_num_DeepB")->Fill(rjet.p4.phi(), weight);
      H1("L_RecoJet_mass_num_DeepB")->Fill(rjet.p4.mass(), weight);
      H1("L_RecoJet_hadronFlavour_num_DeepB")->Fill(rjet.hadronFlavour, weight);
    }
  }
   

  //Fill histograms with the efficiency for a numerator derived from DeepFlavB algorithm                                                                                                                                 
                                                                                    
  for (auto const& rjet : goodRecoJets) {

    if((std::abs(rjet.hadronFlavour) == 5) && (rjet.btagDeepFlavB>0.345)){

      H1("B_RecoJet_pt_num_DeepFlavB")->Fill(rjet.p4.pt(), weight);
      H1("B_RecoJet_eta_num_DeepFlavB")->Fill(rjet.p4.eta(), weight);
      H1("B_RecoJet_phi_num_DeepFlavB")->Fill(rjet.p4.phi(), weight);
      H1("B_RecoJet_mass_num_DeepFlavB")->Fill(rjet.p4.mass(), weight);
      H1("B_RecoJet_hadronFlavour_num_DeepFlavB")->Fill(rjet.hadronFlavour, weight);
    }

    else if((std::abs(rjet.hadronFlavour) == 4) && (rjet.btagDeepFlavB>0.345)){
      H1("C_RecoJet_pt_num_DeepFlavB")->Fill(rjet.p4.pt(), weight);
      H1("C_RecoJet_eta_num_DeepFlavB")->Fill(rjet.p4.eta(), weight);
      H1("C_RecoJet_phi_num_DeepFlavB")->Fill(rjet.p4.phi(), weight);
      H1("C_RecoJet_mass_num_DeepFlavB")->Fill(rjet.p4.mass(), weight);
      H1("C_RecoJet_hadronFlavour_num_DeepFlavB")->Fill(rjet.hadronFlavour, weight);
    }

    else if (rjet.btagDeepFlavB>0.345){

      H1("L_RecoJet_pt_num_DeepFlavB")->Fill(rjet.p4.pt(), weight);
      H1("L_RecoJet_eta_num_DeepFlavB")->Fill(rjet.p4.eta(), weight);
      H1("L_RecoJet_phi_num_DeepFlavB")->Fill(rjet.p4.phi(), weight);
      H1("L_RecoJet_mass_num_DeepFlavB")->Fill(rjet.p4.mass(), weight);
      H1("L_RecoJet_hadronFlavour_num_DeepFlavB")->Fill(rjet.hadronFlavour, weight);
    }
  }
}

void AnalysisDriverJetTagger::bookHistos_RecoJets(std::string const& h_prefix) {
  addTH1D(h_prefix + "_RecoJet_pt", utils::linvec(0,5,48));
  addTH1D(h_prefix + "_RecoJet_pt_num_CSVV2", utils::linvec(0,5,48));
  addTH1D(h_prefix + "_RecoJet_pt_num_DeepB", utils::linvec(0,5,48));
  addTH1D(h_prefix + "_RecoJet_pt_num_DeepFlavB", utils::linvec(0,5,48));
  addTH1D(h_prefix + "_RecoJet_eta", utils::linvec(-3, 0.1, 60));
  addTH1D(h_prefix + "_RecoJet_eta_num_CSVV2", utils::linvec(-3, 0.1, 60));
  addTH1D(h_prefix + "_RecoJet_eta_num_DeepB", utils::linvec(-3, 0.1, 60));
  addTH1D(h_prefix + "_RecoJet_eta_num_DeepFlavB", utils::linvec(-3, 0.1, 60)); 
  addTH1D(h_prefix + "_RecoJet_phi", utils::linvec(-3.15, 0.1, 63));
  addTH1D(h_prefix + "_RecoJet_phi_num_CSVV2", utils::linvec(-3.15, 0.1, 63));
  addTH1D(h_prefix + "_RecoJet_phi_num_DeepB", utils::linvec(-3.15, 0.1, 63));
  addTH1D(h_prefix + "_RecoJet_phi_num_DeepFlavB", utils::linvec(-3.15, 0.1, 63)); 
  addTH1D(h_prefix + "_RecoJet_mass", utils::linvec(0, 5, 30));
  addTH1D(h_prefix + "_RecoJet_mass_num_CSVV2", utils::linvec(0, 5, 30));
  addTH1D(h_prefix + "_RecoJet_mass_num_DeepB", utils::linvec(0, 5, 30)); 
  addTH1D(h_prefix + "_RecoJet_mass_num_DeepFlavB", utils::linvec(0, 5, 30));
  addTH1D(h_prefix + "_RecoJet_hadronFlavour", utils::linvec(0, 1, 7));
  addTH1D(h_prefix + "_RecoJet_hadronFlavour_num_CSVV2", utils::linvec(0, 1, 7));
  addTH1D(h_prefix + "_RecoJet_hadronFlavour_num_DeepB", utils::linvec(0, 1, 7));
  addTH1D(h_prefix + "_RecoJet_hadronFlavour_num_DeepFlavB", utils::linvec(0, 1, 7)); 
  addTH1D(h_prefix + "_RecoJet_btagCSVV2", utils::linvec(0, 0.01, 100));
  addTH1D(h_prefix + "_RecoJet_btagDeepB", utils::linvec(0, 0.01, 100));
  addTH1D(h_prefix + "_RecoJet_btagDeepFlavB", utils::linvec(0, 0.01, 100));
}

std::vector<AnalysisDriverJetTagger::RecoJet> AnalysisDriverJetTagger::getRecoJets(float const minPt, float const maxAbsEta, bool const sortByPt) {
  auto const nRecoJet = *value_ptr<uint>("nJet", true);
  auto const* RecoJet_pt = array_ptr<float>("Jet_pt", true);
  auto const* RecoJet_eta = array_ptr<float>("Jet_eta", true);
  auto const* RecoJet_phi = array_ptr<float>("Jet_phi", true);
  auto const* RecoJet_mass = array_ptr<float>("Jet_mass", true);
  auto const* RecoJet_hadronFlavour = array_ptr<int>("Jet_hadronFlavour", true);
  auto const* RecoJet_btagCSVV2 = array_ptr<float>("Jet_btagCSVV2", true);
  auto const* RecoJet_btagDeepB = array_ptr<float>("Jet_btagDeepB", true);
  auto const* RecoJet_btagDeepFlavB = array_ptr<float>("Jet_btagDeepFlavB", true);

  std::vector<RecoJet> recoJets;
  recoJets.reserve(nRecoJet);
  for (uint recoJetIdx = 0; recoJetIdx < nRecoJet; ++recoJetIdx) {
    if (RecoJet_pt->At(recoJetIdx) > minPt and std::abs(RecoJet_eta->At(recoJetIdx)) < maxAbsEta) {
      recoJets.emplace_back();
      recoJets.back().p4 = ROOT::Math::PtEtaPhiMVector(RecoJet_pt->At(recoJetIdx), RecoJet_eta->At(recoJetIdx), RecoJet_phi->At(recoJetIdx), RecoJet_mass->At(recoJetIdx));

      recoJets.back().hadronFlavour = RecoJet_hadronFlavour->At(recoJetIdx);
      recoJets.back().btagCSVV2 = RecoJet_btagCSVV2->At(recoJetIdx);
      recoJets.back().btagDeepB = RecoJet_btagDeepB->At(recoJetIdx);
      recoJets.back().btagDeepFlavB = RecoJet_btagDeepFlavB->At(recoJetIdx);
    }
  }

  if (sortByPt) {
    std::sort(recoJets.begin(), recoJets.end(), [](RecoJet const lhs, RecoJet const rhs) {
      return lhs.p4.pt() > rhs.p4.pt();
          });
  }

  return recoJets;
}
