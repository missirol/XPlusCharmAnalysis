#include "FWCore/Framework/interface/Frameworkfwd.h"
#include "FWCore/Framework/interface/global/EDAnalyzer.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/MakerMacros.h"
#include "FWCore/MessageLogger/interface/MessageLogger.h"
#include "FWCore/Utilities/interface/Exception.h"
#include "FWCore/ServiceRegistry/interface/Service.h"
#include "DataFormats/PatCandidates/interface/Muon.h"
#include "DataFormats/PatCandidates/interface/PackedCandidate.h"

class PATCandidateDebugger : public edm::global::EDAnalyzer<> {
public:
  explicit PATCandidateDebugger(const edm::ParameterSet&);
  static void fillDescriptions(edm::ConfigurationDescriptions&);

protected:
  void analyze(edm::StreamID, edm::Event const&, edm::EventSetup const&) const override;

  edm::EDGetTokenT<pat::MuonCollection> patMuonToken_;
  edm::EDGetTokenT<pat::PackedCandidateCollection> patPFCandToken_;
};

PATCandidateDebugger::PATCandidateDebugger(const edm::ParameterSet& iConfig){

  patMuonToken_ = this->consumes<pat::MuonCollection>(iConfig.getParameter<edm::InputTag>("muons"));
  patPFCandToken_ = this->consumes<pat::PackedCandidateCollection>(iConfig.getParameter<edm::InputTag>("pfCands"));
}

void PATCandidateDebugger::analyze(edm::StreamID, edm::Event const& iEvent, edm::EventSetup const& iSetup) const {

  auto const& patMuons = iEvent.get(patMuonToken_);

  std::vector<uint> muonKeys;
  muonKeys.reserve(patMuons.size());

  for(uint idx=0; idx<patMuons.size(); ++idx){
    auto const& muo = patMuons.at(idx);
    edm::LogPrint("") << idx << " muon | pt=" << muo.pt() << ", eta=" << muo.eta() << ", phi=" << muo.phi();
    edm::LogPrint("") << idx << " muon | innerTrack: index=" << muo.innerTrack().index() << ", key=" << muo.innerTrack().key() << ", id=" << muo.innerTrack().id();
    edm::LogPrint("") << idx << " muon | numberOfSourceCandidatePtrs=" << muo.numberOfSourceCandidatePtrs();

    for(uint pfIdx=0; pfIdx<muo.numberOfSourceCandidatePtrs(); ++pfIdx){
      edm::LogPrint("") << idx << " muon | sourceCandidatePtr(" << pfIdx << ").key: " << muo.sourceCandidatePtr(pfIdx).key();
      edm::LogPrint("") << idx << " muon | sourceCandidatePtr(" << pfIdx << ").id: " << muo.sourceCandidatePtr(pfIdx).id();

      muonKeys.emplace_back(muo.sourceCandidatePtr(pfIdx).key());
    }

    edm::LogPrint("") << "----------";
  }

  edm::LogPrint("") << "===================================";

  auto const& patPFCands = iEvent.get(patPFCandToken_);

  for(uint muo_idx=0; muo_idx<muonKeys.size(); ++muo_idx){
    auto const idx = muonKeys.at(muo_idx);

    if(idx >= patPFCands.size())
      throw cms::Exception("Logic") << "muon ref-key (" << idx << ") inconsistent with collection of PF-Candidates (size=" << patPFCands.size() << ")";

    auto const& pfc = patPFCands.at(idx);
    edm::LogPrint("") << idx << " PF | pt=" << pfc.pt() << ", eta=" << pfc.eta() << ", phi=" << pfc.phi();
    edm::LogPrint("") << idx << " PF | hasTrackDetails=" << pfc.hasTrackDetails();
    if(pfc.hasTrackDetails()){
      edm::LogPrint("") << idx << " PF | bestTrack: pt=" << pfc.bestTrack()->pt() << ", eta=" << pfc.bestTrack()->eta() << ", phi=" << pfc.bestTrack()->phi();
      edm::LogPrint("") << idx << " PF | pseudoTrack: pt=" << pfc.pseudoTrack().pt() << ", eta=" << pfc.pseudoTrack().eta() << ", phi=" << pfc.pseudoTrack().phi();
    }
    edm::LogPrint("") << "----------";
  }

  edm::LogPrint("") << "===================================";
}

void PATCandidateDebugger::fillDescriptions(edm::ConfigurationDescriptions& descriptions) {
  edm::ParameterSetDescription desc;
  desc.add<edm::InputTag>("muons", edm::InputTag("slimmedMuons"))->setComment("edm::InputTag for pat::Muon collection");
  desc.add<edm::InputTag>("pfCands", edm::InputTag("packedPFCandidates"))->setComment("edm::InputTag for pat::PackedCandidate collection");
  descriptions.add("patDebugger", desc);
}

DEFINE_FWK_MODULE(PATCandidateDebugger);
