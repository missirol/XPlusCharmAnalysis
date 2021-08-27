#include <XPlusCharmAnalysis/FlavourTagging/interface/RecoTrackCollectionContainer.h>

RecoTrackCollectionContainer::RecoTrackCollectionContainer(const std::string& name,
                                                           const std::string& inputTagLabel,
                                                           const edm::EDGetToken& token,
                                                           const std::string& strCut)
    : VCollectionContainer(name, inputTagLabel, token, strCut) {}

void RecoTrackCollectionContainer::clear() {
  chi2_.clear();
  ndof_.clear();
  pt_.clear();
  ptError_.clear();
  eta_.clear();
  phi_.clear();
}

void RecoTrackCollectionContainer::reserve(const size_t vec_size) {
  chi2_.reserve(vec_size);
  ndof_.reserve(vec_size);
  pt_.reserve(vec_size);
  ptError_.reserve(vec_size);
  eta_.reserve(vec_size);
  phi_.reserve(vec_size);
}

void RecoTrackCollectionContainer::emplace_back(const reco::Track& obj) {
  chi2_.emplace_back(obj.chi2());
  ndof_.emplace_back(obj.ndof());
  pt_.emplace_back(obj.pt());
  ptError_.emplace_back(obj.ptError());
  eta_.emplace_back(obj.eta());
  phi_.emplace_back(obj.phi());
}
