#ifndef XPlusCharmAnalysis_FlavourTagging_RecoTrackCollectionContainer_h
#define XPlusCharmAnalysis_FlavourTagging_RecoTrackCollectionContainer_h

#include <XPlusCharmAnalysis/FlavourTagging/interface/VCollectionContainer.h>
#include <DataFormats/TrackReco/interface/Track.h>

class RecoTrackCollectionContainer : public VCollectionContainer<reco::Track> {
public:
  explicit RecoTrackCollectionContainer(const std::string&,
                                        const std::string&,
                                        const edm::EDGetToken&,
                                        const std::string& strCut = "");
  ~RecoTrackCollectionContainer() override {}

  void clear() override;
  void reserve(const size_t) override;
  void emplace_back(const reco::Track&) override;

  std::vector<float>& vec_chi2() { return chi2_; }
  std::vector<float>& vec_ndof() { return ndof_; }
  std::vector<float>& vec_pt() { return pt_; }
  std::vector<float>& vec_ptError() { return ptError_; }
  std::vector<float>& vec_eta() { return eta_; }
  std::vector<float>& vec_phi() { return phi_; }

protected:
  std::vector<float> chi2_;
  std::vector<float> ndof_;
  std::vector<float> pt_;
  std::vector<float> ptError_;
  std::vector<float> eta_;
  std::vector<float> phi_;
};

#endif
