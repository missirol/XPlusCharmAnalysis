#include <XPlusCharmAnalysis/FlavourTagging/interface/RecoGenParticleCollectionContainer.h>

RecoGenParticleCollectionContainer::RecoGenParticleCollectionContainer(const std::string& name,
                                                                       const std::string& inputTagLabel,
                                                                       const edm::EDGetToken& token,
                                                                       const std::string& strCut)
    : VRecoCandidateCollectionContainer(name, inputTagLabel, token, strCut) {}

void RecoGenParticleCollectionContainer::clear() {
  pdgId_.clear();
  status_.clear();
  pt_.clear();
  eta_.clear();
  phi_.clear();
  mass_.clear();
}

void RecoGenParticleCollectionContainer::reserve(const size_t vec_size) {
  pdgId_.reserve(vec_size);
  status_.reserve(vec_size);
  pt_.reserve(vec_size);
  eta_.reserve(vec_size);
  phi_.reserve(vec_size);
  mass_.reserve(vec_size);
}

void RecoGenParticleCollectionContainer::emplace_back(const reco::GenParticle& obj) {
  pdgId_.emplace_back(obj.pdgId());
  status_.emplace_back(obj.status());
  pt_.emplace_back(obj.pt());
  eta_.emplace_back(obj.eta());
  phi_.emplace_back(obj.phi());
  mass_.emplace_back(obj.mass());
}
