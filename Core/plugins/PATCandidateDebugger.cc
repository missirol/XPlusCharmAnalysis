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

  void printPATMuon(pat::Muon const& muo, uint const idx, std::string const& label) const;
  void printPATPackedCandidate(pat::PackedCandidate const& pc, uint const idx, std::string const& label) const;
  void printPATIsolatedTrack(pat::IsolatedTrack const& itrk, uint const idx, std::string const& label) const;
};

PATCandidateDebugger::PATCandidateDebugger(const edm::ParameterSet& iConfig) {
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

  for (uint idx = 0; idx < patMuons.size(); ++idx) {
    auto const& muo = patMuons.at(idx);
    printPATMuon(muo, idx, "muon");

    for (uint pfIdx = 0; pfIdx < muo.numberOfSourceCandidatePtrs(); ++pfIdx) {
      edm::LogPrint("") << idx << " muon | sourceCandidatePtr(" << pfIdx
                        << ").key: " << muo.sourceCandidatePtr(pfIdx).key();
      edm::LogPrint("") << idx << " muon | sourceCandidatePtr(" << pfIdx
                        << ").id: " << muo.sourceCandidatePtr(pfIdx).id();

      muonKeys.emplace_back(muo.sourceCandidatePtr(pfIdx).key());
    }

    edm::LogPrint("") << "----------";
  }

  edm::LogPrint("") << "===================================";

  for (auto const muoKey : muonKeys) {
    if (muoKey >= patPFCands.size())
      throw cms::Exception("Logic") << "muon ref-key (" << muoKey
                                    << ") inconsistent with collection of PF-Candidates (size=" << patPFCands.size()
                                    << ")";

    auto const& pfc = patPFCands.at(muoKey);
    printPATPackedCandidate(pfc, muoKey, "PF");
    edm::LogPrint("") << "----------";
  }

  edm::LogPrint("") << "===================================";

  for (uint idx = 0; idx < isoTracks.size(); ++idx) {
    auto const& it = isoTracks.at(idx);
    printPATIsolatedTrack(it, idx, "isoTrk");
    edm::LogPrint("") << "----------";
  }

  edm::LogPrint("") << "===================================";

  for (uint idx = 0; idx < lostTracks.size(); ++idx) {
    auto const& ltpc = lostTracks.at(idx);
    printPATPackedCandidate(ltpc, idx, "lostTrk");
    edm::LogPrint("") << "----------";
  }

  edm::LogPrint("") << "===================================";
}

void PATCandidateDebugger::printPATMuon(pat::Muon const& muo, uint const idx, std::string const& label) const {
  edm::LogPrint("") << idx << " " << label << " | pt=" << muo.pt() << ", eta=" << muo.eta() << ", phi=" << muo.phi()
                    << ", mass=" << muo.mass();

  edm::LogPrint("") << idx << " " << label << " | innerTrack: isNonnull=" << muo.innerTrack().isNonnull();
  if (muo.innerTrack().isNonnull()) {
    edm::LogPrint("") << idx << " " << label << " | innerTrack: isAvailable=" << muo.innerTrack().isAvailable()
                      << ", index=" << muo.innerTrack().index() << ", key=" << muo.innerTrack().key()
                      << ", id=" << muo.innerTrack().id() << ", pt=" << muo.innerTrack()->pt()
                      << ", eta=" << muo.innerTrack()->eta() << ", phi=" << muo.innerTrack()->phi();

    if (muo.innerTrack().isAvailable()) {
      edm::LogPrint("") << idx << " " << label << " | innerTrack.hitPattern:"
                        << " numberOfValidHits=" << muo.innerTrack()->hitPattern().numberOfValidHits()
                        << " numberOfValidTrackerHits=" << muo.innerTrack()->hitPattern().numberOfValidTrackerHits()
                        << " numberOfValidPixelHits=" << muo.innerTrack()->hitPattern().numberOfValidPixelHits()
                        << " numberOfValidStripHits=" << muo.innerTrack()->hitPattern().numberOfValidStripHits()
                        << " numberOfMuonHits=" << muo.innerTrack()->hitPattern().numberOfMuonHits()
                        << " numberOfValidMuonHits=" << muo.innerTrack()->hitPattern().numberOfValidMuonHits();
    }

    edm::LogPrint("") << idx << " " << label
                      << " | innerTrack.extra: isNonnull=" << muo.innerTrack()->extra().isNonnull();
    if (muo.innerTrack()->extra().isNonnull()) {
      edm::LogPrint("") << idx << " " << label
                        << " | innerTrack.extra: isAvailable=" << muo.innerTrack()->extra().isAvailable()
                        << ", index=" << muo.innerTrack()->extra().index()
                        << ", key=" << muo.innerTrack()->extra().key() << ", id=" << muo.innerTrack()->extra().id();
    }
  }

  edm::LogPrint("") << idx << " " << label << " | isPFMuon=" << muo.isPFMuon();

  edm::LogPrint("") << idx << " " << label << " | pfCandidateRef: isNonnull=" << muo.pfCandidateRef().isNonnull();
  if (muo.pfCandidateRef().isNonnull())
    edm::LogPrint("") << idx << " " << label << " | pfCandidateRef: isAvailable=" << muo.pfCandidateRef().isAvailable();

  edm::LogPrint("") << idx << " " << label << " | originalObjectRef: isNonnull=" << muo.originalObjectRef().isNonnull();
  if (muo.originalObjectRef().isNonnull())
    edm::LogPrint("") << idx << " " << label
                      << " | originalObjectRef: isAvailable=" << muo.originalObjectRef().isAvailable();

  edm::LogPrint("") << idx << " " << label << " | numberOfSourceCandidatePtrs=" << muo.numberOfSourceCandidatePtrs();

  for (uint pfIdx = 0; pfIdx < muo.numberOfSourceCandidatePtrs(); ++pfIdx) {
    edm::LogPrint("") << idx << " " << label << " | sourceCandidatePtr(" << pfIdx
                      << ").key: " << muo.sourceCandidatePtr(pfIdx).key();
    edm::LogPrint("") << idx << " " << label << " | sourceCandidatePtr(" << pfIdx
                      << ").id: " << muo.sourceCandidatePtr(pfIdx).id();
  }
}

void PATCandidateDebugger::printPATPackedCandidate(pat::PackedCandidate const& pc,
                                                   uint const idx,
                                                   std::string const& label) const {
  edm::LogPrint("") << idx << " " << label << " | pt=" << pc.pt() << ", eta=" << pc.eta() << ", phi=" << pc.phi()
                    << ", mass=" << pc.mass();
  edm::LogPrint("") << idx << " " << label << " | hasTrackDetails=" << pc.hasTrackDetails();
  if (pc.hasTrackDetails()) {
    edm::LogPrint("") << idx << " " << label << " | bestTrack: pt=" << pc.bestTrack()->pt()
                      << ", eta=" << pc.bestTrack()->eta() << ", phi=" << pc.bestTrack()->phi();

    edm::LogPrint("") << idx << " " << label << " | pseudoTrack: pt=" << pc.pseudoTrack().pt()
                      << ", eta=" << pc.pseudoTrack().eta() << ", phi=" << pc.pseudoTrack().phi();

    edm::LogPrint("") << idx << " " << label << " | pseudoTrack.hitPattern:"
                      << " numberOfValidHits=" << pc.pseudoTrack().hitPattern().numberOfValidHits()
                      << " numberOfValidTrackerHits=" << pc.pseudoTrack().hitPattern().numberOfValidTrackerHits()
                      << " numberOfValidPixelHits=" << pc.pseudoTrack().hitPattern().numberOfValidPixelHits()
                      << " numberOfValidStripHits=" << pc.pseudoTrack().hitPattern().numberOfValidStripHits()
                      << " numberOfMuonHits=" << pc.pseudoTrack().hitPattern().numberOfMuonHits()
                      << " numberOfValidMuonHits=" << pc.pseudoTrack().hitPattern().numberOfValidMuonHits();

    edm::LogPrint("") << idx << " " << label
                      << " | pseudoTrack.extra: isNonnull=" << pc.pseudoTrack().extra().isNonnull();
    if (pc.pseudoTrack().extra().isNonnull()) {
      edm::LogPrint("") << idx << " " << label
                        << " | pseudoTrack.extra: isAvailable=" << pc.pseudoTrack().extra().isAvailable()
                        << ", index=" << pc.pseudoTrack().extra().index() << ", key=" << pc.pseudoTrack().extra().key()
                        << ", id=" << pc.pseudoTrack().extra().id();
    }
  }
}

void PATCandidateDebugger::printPATIsolatedTrack(pat::IsolatedTrack const& itrk,
                                                 uint const idx,
                                                 std::string const& label) const {
  edm::LogPrint("") << idx << " " << label << " | pt=" << itrk.pt() << ", eta=" << itrk.eta() << ", phi=" << itrk.phi()
                    << ", mass=" << itrk.mass();

  edm::LogPrint("") << idx << " " << label << " | innerTrack.hitPattern:"
                    << " numberOfValidHits=" << itrk.hitPattern().numberOfValidHits()
                    << " numberOfValidTrackerHits=" << itrk.hitPattern().numberOfValidTrackerHits()
                    << " numberOfValidPixelHits=" << itrk.hitPattern().numberOfValidPixelHits()
                    << " numberOfValidStripHits=" << itrk.hitPattern().numberOfValidStripHits()
                    << " numberOfMuonHits=" << itrk.hitPattern().numberOfMuonHits()
                    << " numberOfValidMuonHits=" << itrk.hitPattern().numberOfValidMuonHits();
}

void PATCandidateDebugger::fillDescriptions(edm::ConfigurationDescriptions& descriptions) {
  edm::ParameterSetDescription desc;
  desc.add<edm::InputTag>("muons", edm::InputTag("slimmedMuons"))->setComment("edm::InputTag for pat::Muon collection");
  desc.add<edm::InputTag>("pfCands", edm::InputTag("packedPFCandidates"))
      ->setComment("edm::InputTag for pat::PackedCandidate collection (PF candidates)");
  desc.add<edm::InputTag>("lostTracks", edm::InputTag("lostTracks"))
      ->setComment("edm::InputTag for pat::PackedCandidate collection (lost tracks)");
  desc.add<edm::InputTag>("isolatedTracks", edm::InputTag("isolatedTracks"))
      ->setComment("edm::InputTag for pat::IsolatedTrack collection");
  descriptions.addWithDefaultLabel(desc);
}

DEFINE_FWK_MODULE(PATCandidateDebugger);
