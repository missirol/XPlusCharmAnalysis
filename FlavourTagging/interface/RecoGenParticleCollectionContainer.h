#ifndef XPlusCharmAnalysis_FlavourTagging_RecoGenParticleCollectionContainer_h
#define XPlusCharmAnalysis_FlavourTagging_RecoGenParticleCollectionContainer_h

#include <XPlusCharmAnalysis/FlavourTagging/interface/VRecoCandidateCollectionContainer.h>
#include <DataFormats/HepMCCandidate/interface/GenParticle.h>

class RecoGenParticleCollectionContainer : public VRecoCandidateCollectionContainer<reco::GenParticle> {
public:
  explicit RecoGenParticleCollectionContainer(const std::string&,
                                              const std::string&,
                                              const edm::EDGetToken&,
                                              const std::string& strCut = "");
  ~RecoGenParticleCollectionContainer() override {}

  void clear() override;
  void reserve(const size_t) override;
  void emplace_back(const reco::GenParticle&) override;

  std::vector<int>& vec_pdgId() { return pdgId_; }
  std::vector<int>& vec_status() { return status_; }
  std::vector<float>& vec_pt() { return pt_; }
  std::vector<float>& vec_eta() { return eta_; }
  std::vector<float>& vec_phi() { return phi_; }
  std::vector<float>& vec_mass() { return mass_; }

protected:
  std::vector<int> pdgId_;
  std::vector<int> status_;
  std::vector<float> pt_;
  std::vector<float> eta_;
  std::vector<float> phi_;
  std::vector<float> mass_;
};

#endif
