#include "FWCore/Framework/interface/Frameworkfwd.h"
#include "FWCore/Framework/interface/global/EDAnalyzer.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/MakerMacros.h"
#include "FWCore/MessageLogger/interface/MessageLogger.h"
#include "FWCore/Utilities/interface/Exception.h"
#include "FWCore/ServiceRegistry/interface/Service.h"
#include "DataFormats/PatCandidates/interface/IsolatedTrack.h"
#include "DataFormats/PatCandidates/interface/Muon.h"
#include "DataFormats/PatCandidates/interface/PackedCandidate.h"

class PATCandidateDebugger : public edm::global::EDAnalyzer<> {
public:
  explicit PATCandidateDebugger(const edm::ParameterSet&);
  static void fillDescriptions(edm::ConfigurationDescriptions&);

protected:
  void analyze(edm::StreamID, edm::Event const&, edm::EventSetup const&) const override;

  edm::EDGetTokenT<pat::MuonCollection> patMuonsToken_;
  edm::EDGetTokenT<pat::PackedCandidateCollection> patPFCandsToken_;
  edm::EDGetTokenT<pat::PackedCandidateCollection> lostTracksToken_;
  edm::EDGetTokenT<pat::IsolatedTrackCollection> isoTracksToken_;
};

PATCandidateDebugger::PATCandidateDebugger(const edm::ParameterSet& iConfig){

  patMuonsToken_ = consumes<pat::MuonCollection>(iConfig.getParameter<edm::InputTag>("muons"));
  patPFCandsToken_ = consumes<pat::PackedCandidateCollection>(iConfig.getParameter<edm::InputTag>("pfCands"));
  lostTracksToken_ = consumes<pat::PackedCandidateCollection>(iConfig.getParameter<edm::InputTag>("lostTracks"));
  isoTracksToken_ = consumes<pat::IsolatedTrackCollection>(iConfig.getParameter<edm::InputTag>("isolatedTracks"));
}

void PATCandidateDebugger::analyze(edm::StreamID, edm::Event const& iEvent, edm::EventSetup const& iSetup) const {

  auto const& patMuons = iEvent.get(patMuonsToken_);
  auto const& patPFCands = iEvent.get(patPFCandsToken_);
  auto const& lostTracks = iEvent.get(lostTracksToken_);
  auto const& isoTracks = iEvent.get(isoTracksToken_);

  std::vector<uint> muonKeys;
  muonKeys.reserve(patMuons.size());

  for(uint idx=0; idx<patMuons.size(); ++idx){
    auto const& muo = patMuons.at(idx);
    edm::LogPrint("") << idx << " muon | pt=" << muo.pt() << ", eta=" << muo.eta() << ", phi=" << muo.phi();

    edm::LogPrint("") << idx << " muon | innerTrack: isNonnull=" << muo.innerTrack().isNonnull();
    if(muo.innerTrack().isNonnull()){
      edm::LogPrint("") << idx << " muon | innerTrack: isAvailable=" << muo.innerTrack().isAvailable() << ", index=" << muo.innerTrack().index() << ", key=" << muo.innerTrack().key() << ", id=" << muo.innerTrack().id() << ", pt=" << muo.innerTrack()->pt() << ", eta=" << muo.innerTrack()->eta() << ", phi=" << muo.innerTrack()->phi();

      edm::LogPrint("") << idx << " muon | innerTrack.extra: isNonnull=" << muo.innerTrack()->extra().isNonnull();
      if(muo.innerTrack()->extra().isNonnull()){
        edm::LogPrint("") << idx << " muon | innerTrack.extra: isAvailable=" << muo.innerTrack()->extra().isAvailable() << ", index=" << muo.innerTrack()->extra().index() << ", key=" << muo.innerTrack()->extra().key() << ", id=" << muo.innerTrack()->extra().id();
      }
    }

    edm::LogPrint("") << idx << " muon | isPFMuon=" << muo.isPFMuon();

    edm::LogPrint("") << idx << " muon | pfCandidateRef: isNonnull=" << muo.pfCandidateRef().isNonnull();
    if(muo.pfCandidateRef().isNonnull())
      edm::LogPrint("") << idx << " muon | pfCandidateRef: isAvailable=" << muo.pfCandidateRef().isAvailable();

    edm::LogPrint("") << idx << " muon | originalObjectRef: isNonnull=" << muo.originalObjectRef().isNonnull();
    if(muo.originalObjectRef().isNonnull())
      edm::LogPrint("") << idx << " muon | originalObjectRef: isAvailable=" << muo.originalObjectRef().isAvailable();

    edm::LogPrint("") << idx << " muon | numberOfSourceCandidatePtrs=" << muo.numberOfSourceCandidatePtrs();

    for(uint pfIdx=0; pfIdx<muo.numberOfSourceCandidatePtrs(); ++pfIdx){
      edm::LogPrint("") << idx << " muon | sourceCandidatePtr(" << pfIdx << ").key: " << muo.sourceCandidatePtr(pfIdx).key();
      edm::LogPrint("") << idx << " muon | sourceCandidatePtr(" << pfIdx << ").id: " << muo.sourceCandidatePtr(pfIdx).id();

      muonKeys.emplace_back(muo.sourceCandidatePtr(pfIdx).key());
    }

    edm::LogPrint("") << "----------";
  }

  edm::LogPrint("") << "===================================";

  for(auto const muoKey : muonKeys){
    if(muoKey >= patPFCands.size())
      throw cms::Exception("Logic") << "muon ref-key (" << muoKey << ") inconsistent with collection of PF-Candidates (size=" << patPFCands.size() << ")";

    auto const& pfc = patPFCands.at(muoKey);
    edm::LogPrint("") << muoKey << " PF | pt=" << pfc.pt() << ", eta=" << pfc.eta() << ", phi=" << pfc.phi();
    edm::LogPrint("") << muoKey << " PF | hasTrackDetails=" << pfc.hasTrackDetails();
    if(pfc.hasTrackDetails()){
      edm::LogPrint("") << muoKey << " PF | bestTrack: pt=" << pfc.bestTrack()->pt() << ", eta=" << pfc.bestTrack()->eta() << ", phi=" << pfc.bestTrack()->phi();
      edm::LogPrint("") << muoKey << " PF | pseudoTrack: pt=" << pfc.pseudoTrack().pt() << ", eta=" << pfc.pseudoTrack().eta() << ", phi=" << pfc.pseudoTrack().phi();
      edm::LogPrint("") << muoKey << " PF | pseudoTrack.extra: isNonnull=" << pfc.pseudoTrack().extra().isNonnull();
      if(pfc.pseudoTrack().extra().isNonnull()){
        edm::LogPrint("") << muoKey << " PF | pseudoTrack.extra: isAvailable=" << pfc.pseudoTrack().extra().isAvailable() << ", index=" << pfc.pseudoTrack().extra().index() << ", key=" << pfc.pseudoTrack().extra().key() << ", id=" << pfc.pseudoTrack().extra().id();
      }
    }
    edm::LogPrint("") << "----------";
  }

  edm::LogPrint("") << "===================================";

  for(uint idx=0; idx<isoTracks.size(); ++idx){
    auto const& ltpc = isoTracks.at(idx);
    edm::LogPrint("") << idx << " isoTrk | pt=" << ltpc.pt() << ", eta=" << ltpc.eta() << ", phi=" << ltpc.phi();
    edm::LogPrint("") << "----------";
  }

  edm::LogPrint("") << "===================================";

  for(uint idx=0; idx<lostTracks.size(); ++idx){
    auto const& ltpc = lostTracks.at(idx);
    edm::LogPrint("") << idx << " lostTrk | pt=" << ltpc.pt() << ", eta=" << ltpc.eta() << ", phi=" << ltpc.phi();
    edm::LogPrint("") << idx << " lostTrk | hasTrackDetails=" << ltpc.hasTrackDetails();
    if(ltpc.hasTrackDetails()){
      edm::LogPrint("") << idx << " lostTrk | bestTrack: pt=" << ltpc.bestTrack()->pt() << ", eta=" << ltpc.bestTrack()->eta() << ", phi=" << ltpc.bestTrack()->phi();
      edm::LogPrint("") << idx << " lostTrk | pseudoTrack: pt=" << ltpc.pseudoTrack().pt() << ", eta=" << ltpc.pseudoTrack().eta() << ", phi=" << ltpc.pseudoTrack().phi();
      edm::LogPrint("") << idx << " lostTrk | pseudoTrack.extra: isNonnull=" << ltpc.pseudoTrack().extra().isNonnull();
      if(ltpc.pseudoTrack().extra().isNonnull()){
        edm::LogPrint("") << idx << " lostTrk | pseudoTrack.extra: isAvailable=" << ltpc.pseudoTrack().extra().isAvailable() << ", index=" << ltpc.pseudoTrack().extra().index() << ", key=" << ltpc.pseudoTrack().extra().key() << ", id=" << ltpc.pseudoTrack().extra().id();
      }
    }
    edm::LogPrint("") << "----------";
  }

  edm::LogPrint("") << "===================================";
}

void PATCandidateDebugger::fillDescriptions(edm::ConfigurationDescriptions& descriptions) {
  edm::ParameterSetDescription desc;
  desc.add<edm::InputTag>("muons", edm::InputTag("slimmedMuons"))->setComment("edm::InputTag for pat::Muon collection");
  desc.add<edm::InputTag>("pfCands", edm::InputTag("packedPFCandidates"))->setComment("edm::InputTag for pat::PackedCandidate collection (PF candidates)");
  desc.add<edm::InputTag>("isolatedTracks", edm::InputTag("isolatedTracks"))->setComment("edm::InputTag for pat::IsolatedTrack collection");
  desc.add<edm::InputTag>("lostTracks", edm::InputTag("lostTracks"))->setComment("edm::InputTag for pat::PackedCandidate collection (lost tracks)");
  descriptions.addWithDefaultLabel(desc);
}

DEFINE_FWK_MODULE(PATCandidateDebugger);
