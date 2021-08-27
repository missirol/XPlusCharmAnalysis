#include "FWCore/Framework/interface/Frameworkfwd.h"
#include "FWCore/Framework/interface/one/EDAnalyzer.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/MakerMacros.h"
#include "FWCore/MessageLogger/interface/MessageLogger.h"
#include "FWCore/Utilities/interface/Exception.h"
#include "FWCore/ServiceRegistry/interface/Service.h"
#include "FWCore/Common/interface/TriggerNames.h"
#include "CommonTools/UtilAlgos/interface/TFileService.h"
#include "DataFormats/Common/interface/TriggerResults.h"
#include "SimDataFormats/GeneratorProducts/interface/HepMCProduct.h"
#include "SimDataFormats/GeneratorProducts/interface/GenEventInfoProduct.h"
#include "SimDataFormats/PileupSummaryInfo/interface/PileupSummaryInfo.h"
#include "XPlusCharmAnalysis/FlavourTagging/interface/TriggerResultsContainer.h"
#include "XPlusCharmAnalysis/FlavourTagging/interface/ValueContainer.h"
#include "XPlusCharmAnalysis/FlavourTagging/interface/RecoGenParticleCollectionContainer.h"
#include "XPlusCharmAnalysis/FlavourTagging/interface/RecoGenJetCollectionContainer.h"
#include "XPlusCharmAnalysis/FlavourTagging/interface/RecoGenMETCollectionContainer.h"
#include "XPlusCharmAnalysis/FlavourTagging/interface/RecoTrackCollectionContainer.h"
#include "XPlusCharmAnalysis/FlavourTagging/interface/RecoVertexCollectionContainer.h"

#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <unordered_map>

#include <Compression.h>
#include <TTree.h>

class TrackingNTupleProducer : public edm::one::EDAnalyzer<edm::one::SharedResources> {
public:
  explicit TrackingNTupleProducer(const edm::ParameterSet&);
  static void fillDescriptions(edm::ConfigurationDescriptions&);

protected:
  void analyze(const edm::Event&, const edm::EventSetup&) override;

  template <typename... Args>
  void addBranch(const std::string&, Args...);

  bool passesTriggerResults_OR(const edm::TriggerResults&, const edm::Event&, const std::vector<std::string>&);
  bool passesTriggerResults_AND(const edm::TriggerResults&, const edm::Event&, const std::vector<std::string>&);

  std::string const TTreeName_;

  bool const consumeHepMCProduct_;
  bool const consumeGenEventInfoProduct_;
  bool const consumePileupSummaryInfo_;

  std::vector<std::string> const TriggerResultsFilterOR_;
  std::vector<std::string> const TriggerResultsFilterAND_;

  std::vector<std::string> const outputBranchesToBeDropped_;

  std::unordered_map<std::string, std::string> stringCutObjectSelectors_map_;

  edm::EDGetTokenT<edm::HepMCProduct> hepMCProductToken_;
  edm::EDGetTokenT<GenEventInfoProduct> genEventInfoProductToken_;
  edm::EDGetTokenT<edm::View<PileupSummaryInfo>> pileupInfoToken_;

  std::unique_ptr<TriggerResultsContainer> triggerResultsContainer_ptr_;
  std::vector<ValueContainer<bool>> v_boolContainer_;
  std::vector<ValueContainer<int>> v_intContainer_;
  std::vector<ValueContainer<float>> v_floatContainer_;
  std::vector<ValueContainer<double>> v_doubleContainer_;
  std::vector<ValueContainer<std::vector<bool>>> v_vboolContainer_;
  std::vector<ValueContainer<std::vector<int>>> v_vintContainer_;
  std::vector<ValueContainer<std::vector<float>>> v_vfloatContainer_;
  std::vector<ValueContainer<std::vector<double>>> v_vdoubleContainer_;
  std::vector<RecoGenParticleCollectionContainer> v_recoGenParticleCollectionContainer_;
  std::vector<RecoGenJetCollectionContainer> v_recoGenJetCollectionContainer_;
  std::vector<RecoGenMETCollectionContainer> v_recoGenMETCollectionContainer_;
  std::vector<RecoTrackCollectionContainer> v_recoTrackCollectionContainer_;
  std::vector<RecoVertexCollectionContainer> v_recoVertexCollectionContainer_;

  TTree* ttree_ = nullptr;

  unsigned int run_ = 0;
  unsigned int luminosityBlock_ = 0;
  unsigned long long event_ = 0;

  float hepMCGenEvent_scale_ = -1.f;
  float genEventInfo_qScale_ = -1.f;

  int pileupInfo_BX0_numPUInteractions_ = -1;
  float pileupInfo_BX0_numTrueInteractions_ = -1.f;
  float pileupInfo_BX0_max_pT_hats_ = -1.f;

  class FillCollectionConditionsMap {
  public:
    explicit FillCollectionConditionsMap();

    void clear();
    int init(const edm::ParameterSet&);

    struct condition {
      condition(const std::string& a_path, const bool a_accept = false) : path(a_path), accept(a_accept) {}

      const std::string path;
      bool accept;
    };

    bool has(const std::string&) const;
    const condition& at(const std::string&) const;
    bool accept(const std::string&) const;
    int update(const edm::TriggerResults&, const edm::Event&);

  protected:
    std::map<std::string, condition> condMap_;
  };

  FillCollectionConditionsMap fillCollectionConditionMap_;

  template <typename VAL_TYPE>
  int initValueContainers(std::vector<ValueContainer<VAL_TYPE>>&,
                          const std::string&,
                          const edm::ParameterSet&,
                          const VAL_TYPE);

  template <typename VAL_TYPE>
  void fillValueContainers(std::vector<ValueContainer<VAL_TYPE>>&,
                           const FillCollectionConditionsMap&,
                           const edm::Event&);

  template <typename COLL_CONTAINER_TYPE, typename OBJ_TYPE>
  int initCollectionContainer(const edm::ParameterSet&,
                              std::vector<COLL_CONTAINER_TYPE>&,
                              std::string const&,
                              std::string const&,
                              std::unordered_map<std::string, std::string> const&);

  template <typename COLL_CONTAINER_TYPE, typename OBJ_TYPE>
  void fillCollectionContainer(edm::Event const& iEvent,
                               std::vector<COLL_CONTAINER_TYPE>& v_collectionContainer,
                               FillCollectionConditionsMap const&);
};

TrackingNTupleProducer::TrackingNTupleProducer(const edm::ParameterSet& iConfig)
    : TTreeName_(iConfig.getParameter<std::string>("TTreeName")),
      consumeHepMCProduct_(iConfig.exists("HepMCProduct")),
      consumeGenEventInfoProduct_(iConfig.exists("GenEventInfoProduct")),
      consumePileupSummaryInfo_(iConfig.exists("PileupSummaryInfo")),
      TriggerResultsFilterOR_(iConfig.getParameter<std::vector<std::string>>("TriggerResultsFilterOR")),
      TriggerResultsFilterAND_(iConfig.getParameter<std::vector<std::string>>("TriggerResultsFilterAND")),
      outputBranchesToBeDropped_(iConfig.getParameter<std::vector<std::string>>("outputBranchesToBeDropped")) {
  const auto& TriggerResultsInputTag = iConfig.getParameter<edm::InputTag>("TriggerResults");
  const auto& TriggerResultsCollections = iConfig.getParameter<std::vector<std::string>>("TriggerResultsCollections");

  triggerResultsContainer_ptr_.reset(
      new TriggerResultsContainer(TriggerResultsCollections,
                                  TriggerResultsInputTag.label(),
                                  this->consumes<edm::TriggerResults>(TriggerResultsInputTag)));

  // fillCollectionConditions
  fillCollectionConditionMap_.clear();

  if (iConfig.exists("fillCollectionConditions")) {
    fillCollectionConditionMap_.init(iConfig.getParameter<edm::ParameterSet>("fillCollectionConditions"));
  }

  // stringCutObjectSelectors
  stringCutObjectSelectors_map_.clear();

  if (iConfig.exists("stringCutObjectSelectors")) {
    const edm::ParameterSet& pset_stringCutObjectSelectors =
        iConfig.getParameter<edm::ParameterSet>("stringCutObjectSelectors");

    const auto& stringCutObjectSelectors_labels = pset_stringCutObjectSelectors.getParameterNamesForType<std::string>();

    for (const auto& label : stringCutObjectSelectors_labels) {
      stringCutObjectSelectors_map_[label] = pset_stringCutObjectSelectors.getParameter<std::string>(label);
    }
  }

  if (consumeHepMCProduct_) {
    hepMCProductToken_ = this->consumes<edm::HepMCProduct>(iConfig.getParameter<edm::InputTag>("HepMCProduct"));
  }

  if (consumeGenEventInfoProduct_) {
    genEventInfoProductToken_ =
        this->consumes<GenEventInfoProduct>(iConfig.getParameter<edm::InputTag>("GenEventInfoProduct"));
  }

  if (consumePileupSummaryInfo_) {
    pileupInfoToken_ =
        this->consumes<edm::View<PileupSummaryInfo>>(iConfig.getParameter<edm::InputTag>("PileupSummaryInfo"));
  }

  // bools
  this->initValueContainers(v_boolContainer_, "bools", iConfig, false);

  // ints
  this->initValueContainers(v_intContainer_, "ints", iConfig, -999);

  // floats
  this->initValueContainers(v_floatContainer_, "floats", iConfig, -999.f);

  // doubles
  this->initValueContainers(v_doubleContainer_, "doubles", iConfig, -999.);

  // vbools
  this->initValueContainers(v_vboolContainer_, "vbools", iConfig, std::vector<bool>());

  // vints
  this->initValueContainers(v_vintContainer_, "vints", iConfig, std::vector<int>());

  // vfloats
  this->initValueContainers(v_vfloatContainer_, "vfloats", iConfig, std::vector<float>());

  // vdoubles
  this->initValueContainers(v_vdoubleContainer_, "vdoubles", iConfig, std::vector<double>());

  // reco::GenParticleCollection
  initCollectionContainer<RecoGenParticleCollectionContainer, reco::GenParticle>(iConfig,
                                                                                 v_recoGenParticleCollectionContainer_,
                                                                                 "recoGenParticleCollections",
                                                                                 "reco::GenParticleCollection",
                                                                                 stringCutObjectSelectors_map_);
  for (auto& cc_i : v_recoGenParticleCollectionContainer_) {
    cc_i.orderByHighestPt(false);
  }

  // reco::GenJetCollection
  initCollectionContainer<RecoGenJetCollectionContainer, reco::GenJet>(iConfig,
                                                                       v_recoGenJetCollectionContainer_,
                                                                       "recoGenJetCollections",
                                                                       "reco::GenJetCollection",
                                                                       stringCutObjectSelectors_map_);
  for (auto& cc_i : v_recoGenJetCollectionContainer_) {
    cc_i.orderByHighestPt(true);
  }

  // reco::GenMETCollection
  initCollectionContainer<RecoGenMETCollectionContainer, reco::GenMET>(iConfig,
                                                                       v_recoGenMETCollectionContainer_,
                                                                       "recoGenMETCollections",
                                                                       "reco::GenMETCollection",
                                                                       stringCutObjectSelectors_map_);

  // reco::TrackCollection
  initCollectionContainer<RecoTrackCollectionContainer, reco::Track>(iConfig,
                                                                     v_recoTrackCollectionContainer_,
                                                                     "recoTrackCollections",
                                                                     "reco::TrackCollection",
                                                                     stringCutObjectSelectors_map_);

  // reco::VertexCollection
  initCollectionContainer<RecoVertexCollectionContainer, reco::Vertex>(iConfig,
                                                                       v_recoVertexCollectionContainer_,
                                                                       "recoVertexCollections",
                                                                       "reco::VertexCollection",
                                                                       stringCutObjectSelectors_map_);

  // output TTree
  usesResource(TFileService::kSharedResource);

  edm::Service<TFileService> fs;

  if (not fs) {
    throw edm::Exception(edm::errors::Configuration, "TFileService is not registered in the configuration file");
  }

  ttree_ = fs->make<TTree>(TTreeName_.c_str(), TTreeName_.c_str());

  if (not ttree_) {
    throw edm::Exception(edm::errors::Configuration, "failed to create TTree via TFileService::make<TTree>");
  }

  this->addBranch("run", &run_);
  this->addBranch("luminosityBlock", &luminosityBlock_);
  this->addBranch("event", &event_);

  this->addBranch("HepMCGenEvent_scale", &hepMCGenEvent_scale_);
  this->addBranch("GenEventInfo_qScale", &genEventInfo_qScale_);

  this->addBranch("pileupInfo_BX0_numPUInteractions", &pileupInfo_BX0_numPUInteractions_);
  this->addBranch("pileupInfo_BX0_numTrueInteractions", &pileupInfo_BX0_numTrueInteractions_);
  this->addBranch("pileupInfo_BX0_max_pT_hats", &pileupInfo_BX0_max_pT_hats_);

  for (const auto& triggerEntry_i : triggerResultsContainer_ptr_->entries()) {
    this->addBranch(triggerEntry_i.name, const_cast<bool*>(&triggerEntry_i.accept));
  }

  for (auto& boolContainer_i : v_boolContainer_) {
    this->addBranch(boolContainer_i.name(), &boolContainer_i.value());
  }

  for (auto& intContainer_i : v_intContainer_) {
    this->addBranch(intContainer_i.name(), &intContainer_i.value());
  }

  for (auto& floatContainer_i : v_floatContainer_) {
    this->addBranch(floatContainer_i.name(), &floatContainer_i.value());
  }

  for (auto& doubleContainer_i : v_doubleContainer_) {
    this->addBranch(doubleContainer_i.name(), &doubleContainer_i.value());
  }

  for (auto& vboolContainer_i : v_vboolContainer_) {
    this->addBranch(vboolContainer_i.name(), &vboolContainer_i.value());
  }

  for (auto& vintContainer_i : v_vintContainer_) {
    this->addBranch(vintContainer_i.name(), &vintContainer_i.value());
  }

  for (auto& vfloatContainer_i : v_vfloatContainer_) {
    this->addBranch(vfloatContainer_i.name(), &vfloatContainer_i.value());
  }

  for (auto& vdoubleContainer_i : v_vdoubleContainer_) {
    this->addBranch(vdoubleContainer_i.name(), &vdoubleContainer_i.value());
  }

  for (auto& recoGenParticleCollectionContainer_i : v_recoGenParticleCollectionContainer_) {
    this->addBranch(recoGenParticleCollectionContainer_i.name() + "_pdgId",
                    &recoGenParticleCollectionContainer_i.vec_pdgId());
    this->addBranch(recoGenParticleCollectionContainer_i.name() + "_status",
                    &recoGenParticleCollectionContainer_i.vec_status());
    this->addBranch(recoGenParticleCollectionContainer_i.name() + "_pt",
                    &recoGenParticleCollectionContainer_i.vec_pt());
    this->addBranch(recoGenParticleCollectionContainer_i.name() + "_eta",
                    &recoGenParticleCollectionContainer_i.vec_eta());
    this->addBranch(recoGenParticleCollectionContainer_i.name() + "_phi",
                    &recoGenParticleCollectionContainer_i.vec_phi());
    this->addBranch(recoGenParticleCollectionContainer_i.name() + "_mass",
                    &recoGenParticleCollectionContainer_i.vec_mass());
  }

  for (auto& recoGenJetCollectionContainer_i : v_recoGenJetCollectionContainer_) {
    this->addBranch(recoGenJetCollectionContainer_i.name() + "_pt", &recoGenJetCollectionContainer_i.vec_pt());
    this->addBranch(recoGenJetCollectionContainer_i.name() + "_eta", &recoGenJetCollectionContainer_i.vec_eta());
    this->addBranch(recoGenJetCollectionContainer_i.name() + "_phi", &recoGenJetCollectionContainer_i.vec_phi());
    this->addBranch(recoGenJetCollectionContainer_i.name() + "_mass", &recoGenJetCollectionContainer_i.vec_mass());
    this->addBranch(recoGenJetCollectionContainer_i.name() + "_numberOfDaughters",
                    &recoGenJetCollectionContainer_i.vec_numberOfDaughters());
    this->addBranch(recoGenJetCollectionContainer_i.name() + "_chargedHadronEnergyFraction",
                    &recoGenJetCollectionContainer_i.vec_chargedHadronEnergyFraction());
    this->addBranch(recoGenJetCollectionContainer_i.name() + "_neutralHadronEnergyFraction",
                    &recoGenJetCollectionContainer_i.vec_neutralHadronEnergyFraction());
    this->addBranch(recoGenJetCollectionContainer_i.name() + "_electronEnergyFraction",
                    &recoGenJetCollectionContainer_i.vec_electronEnergyFraction());
    this->addBranch(recoGenJetCollectionContainer_i.name() + "_photonEnergyFraction",
                    &recoGenJetCollectionContainer_i.vec_photonEnergyFraction());
    this->addBranch(recoGenJetCollectionContainer_i.name() + "_muonEnergyFraction",
                    &recoGenJetCollectionContainer_i.vec_muonEnergyFraction());
    this->addBranch(recoGenJetCollectionContainer_i.name() + "_chargedHadronMultiplicity",
                    &recoGenJetCollectionContainer_i.vec_chargedHadronMultiplicity());
    this->addBranch(recoGenJetCollectionContainer_i.name() + "_neutralHadronMultiplicity",
                    &recoGenJetCollectionContainer_i.vec_neutralHadronMultiplicity());
    this->addBranch(recoGenJetCollectionContainer_i.name() + "_electronMultiplicity",
                    &recoGenJetCollectionContainer_i.vec_electronMultiplicity());
    this->addBranch(recoGenJetCollectionContainer_i.name() + "_photonMultiplicity",
                    &recoGenJetCollectionContainer_i.vec_photonMultiplicity());
    this->addBranch(recoGenJetCollectionContainer_i.name() + "_muonMultiplicity",
                    &recoGenJetCollectionContainer_i.vec_muonMultiplicity());
  }

  for (auto& recoGenMETCollectionContainer_i : v_recoGenMETCollectionContainer_) {
    this->addBranch(recoGenMETCollectionContainer_i.name() + "_pt", &recoGenMETCollectionContainer_i.vec_pt());
    this->addBranch(recoGenMETCollectionContainer_i.name() + "_phi", &recoGenMETCollectionContainer_i.vec_phi());
    this->addBranch(recoGenMETCollectionContainer_i.name() + "_sumEt", &recoGenMETCollectionContainer_i.vec_sumEt());
    this->addBranch(recoGenMETCollectionContainer_i.name() + "_NeutralEMEtFraction",
                    &recoGenMETCollectionContainer_i.vec_NeutralEMEtFraction());
    this->addBranch(recoGenMETCollectionContainer_i.name() + "_NeutralHadEtFraction",
                    &recoGenMETCollectionContainer_i.vec_NeutralHadEtFraction());
    this->addBranch(recoGenMETCollectionContainer_i.name() + "_ChargedEMEtFraction",
                    &recoGenMETCollectionContainer_i.vec_ChargedEMEtFraction());
    this->addBranch(recoGenMETCollectionContainer_i.name() + "_ChargedHadEtFraction",
                    &recoGenMETCollectionContainer_i.vec_ChargedHadEtFraction());
    this->addBranch(recoGenMETCollectionContainer_i.name() + "_MuonEtFraction",
                    &recoGenMETCollectionContainer_i.vec_MuonEtFraction());
    this->addBranch(recoGenMETCollectionContainer_i.name() + "_InvisibleEtFraction",
                    &recoGenMETCollectionContainer_i.vec_InvisibleEtFraction());
  }

  for (auto& recoTrackCollectionContainer_i : v_recoTrackCollectionContainer_) {
    this->addBranch(recoTrackCollectionContainer_i.name() + "_chi2", &recoTrackCollectionContainer_i.vec_chi2());
    this->addBranch(recoTrackCollectionContainer_i.name() + "_ndof", &recoTrackCollectionContainer_i.vec_ndof());
    this->addBranch(recoTrackCollectionContainer_i.name() + "_pt", &recoTrackCollectionContainer_i.vec_pt());
    this->addBranch(recoTrackCollectionContainer_i.name() + "_ptError", &recoTrackCollectionContainer_i.vec_ptError());
    this->addBranch(recoTrackCollectionContainer_i.name() + "_eta", &recoTrackCollectionContainer_i.vec_eta());
    this->addBranch(recoTrackCollectionContainer_i.name() + "_phi", &recoTrackCollectionContainer_i.vec_phi());
  }

  for (auto& recoVertexCollectionContainer_i : v_recoVertexCollectionContainer_) {
    this->addBranch(recoVertexCollectionContainer_i.name() + "_tracksSize",
                    &recoVertexCollectionContainer_i.vec_tracksSize());
    this->addBranch(recoVertexCollectionContainer_i.name() + "_isFake", &recoVertexCollectionContainer_i.vec_isFake());
    this->addBranch(recoVertexCollectionContainer_i.name() + "_chi2", &recoVertexCollectionContainer_i.vec_chi2());
    this->addBranch(recoVertexCollectionContainer_i.name() + "_ndof", &recoVertexCollectionContainer_i.vec_ndof());
    this->addBranch(recoVertexCollectionContainer_i.name() + "_x", &recoVertexCollectionContainer_i.vec_x());
    this->addBranch(recoVertexCollectionContainer_i.name() + "_y", &recoVertexCollectionContainer_i.vec_y());
    this->addBranch(recoVertexCollectionContainer_i.name() + "_z", &recoVertexCollectionContainer_i.vec_z());
    this->addBranch(recoVertexCollectionContainer_i.name() + "_xError", &recoVertexCollectionContainer_i.vec_xError());
    this->addBranch(recoVertexCollectionContainer_i.name() + "_yError", &recoVertexCollectionContainer_i.vec_yError());
    this->addBranch(recoVertexCollectionContainer_i.name() + "_zError", &recoVertexCollectionContainer_i.vec_zError());
  }

  // settings for output TFile and TTree
  fs->file().SetCompressionAlgorithm(ROOT::ECompressionAlgorithm::kLZ4);
  fs->file().SetCompressionLevel(4);

  for (int idx = 0; idx < ttree_->GetListOfBranches()->GetEntries(); ++idx) {
    TBranch* br = dynamic_cast<TBranch*>(ttree_->GetListOfBranches()->At(idx));
    if (br) {
      br->SetBasketSize(1024 * 1024);
    }
  }

  if (ttree_->GetListOfBranches()->GetEntries() > 0) {
    ttree_->SetAutoFlush(-1024 * 1024 * ttree_->GetListOfBranches()->GetEntries());
  }
}

void TrackingNTupleProducer::analyze(const edm::Event& iEvent, const edm::EventSetup& iSetup) {
  run_ = iEvent.id().run();
  luminosityBlock_ = iEvent.id().luminosityBlock();
  event_ = iEvent.id().event();

  // MC: HepMCProduct
  hepMCGenEvent_scale_ = -1.f;
  if (consumeHepMCProduct_ and (not iEvent.isRealData())) {
    auto const& hepMCProduct = iEvent.get(hepMCProductToken_);
    auto const* hepMCGenEvent = hepMCProduct.GetEvent();

    if (hepMCGenEvent) {
      hepMCGenEvent_scale_ = hepMCGenEvent->event_scale();
    }
  }

  // MC: GenEventInfoProduct
  genEventInfo_qScale_ = -1.f;
  if (consumeGenEventInfoProduct_ and (not iEvent.isRealData())) {
    auto const& genEventInfo = iEvent.get(genEventInfoProductToken_);
    genEventInfo_qScale_ = genEventInfo.qScale();
  }

  // MC: PileupSummaryInfo (BX=0)
  pileupInfo_BX0_max_pT_hats_ = -1.f;

  if (consumePileupSummaryInfo_ and (not iEvent.isRealData())) {
    auto const& pileupInfoView = iEvent.get(pileupInfoToken_);
    for (auto const& pileupInfo_i : pileupInfoView) {
      if (pileupInfo_i.getBunchCrossing() == 0) {
        pileupInfo_BX0_numTrueInteractions_ = pileupInfo_i.getTrueNumInteractions();
        pileupInfo_BX0_numPUInteractions_ = pileupInfo_i.getPU_NumInteractions();

        if (not pileupInfo_i.getPU_pT_hats().empty())
          pileupInfo_BX0_max_pT_hats_ =
              *std::max_element(pileupInfo_i.getPU_pT_hats().begin(), pileupInfo_i.getPU_pT_hats().end());
      }
    }
  }

  // fill TriggerResultsContainer
  edm::Handle<edm::TriggerResults> triggerResults_handle;
  iEvent.getByToken(triggerResultsContainer_ptr_->token(), triggerResults_handle);

  if (not triggerResults_handle.isValid()) {
    edm::LogWarning("TrackingNTupleProducer::analyze")
        << "invalid handle for input collection: \"" << triggerResultsContainer_ptr_->inputTagLabel()
        << "\" (NTuple branches for HLT paths)";

    triggerResultsContainer_ptr_->clear();
  } else {
    // exit method for events that do not pass the logical OR of the specified HLT paths (if any)
    if (!TriggerResultsFilterOR_.empty()) {
      if (not this->passesTriggerResults_OR(*triggerResults_handle, iEvent, TriggerResultsFilterOR_)) {
        return;
      }
    }

    // exit method for events that do not pass the logical AND of the specified HLT paths (if any)
    if (!TriggerResultsFilterAND_.empty()) {
      if (not this->passesTriggerResults_AND(*triggerResults_handle, iEvent, TriggerResultsFilterAND_)) {
        return;
      }
    }

    LogDebug("TrackingNTupleProducer::analyze") << "output collections will be saved to TTree";

    // fill TriggerResultsContainer
    triggerResultsContainer_ptr_->fill(*triggerResults_handle, iEvent);

    // update fill-collection conditions
    fillCollectionConditionMap_.update(*triggerResults_handle, iEvent);
  }

  // fill boolContainers
  this->fillValueContainers(v_boolContainer_, fillCollectionConditionMap_, iEvent);

  // fill intContainers
  this->fillValueContainers(v_intContainer_, fillCollectionConditionMap_, iEvent);

  // fill floatContainers
  this->fillValueContainers(v_floatContainer_, fillCollectionConditionMap_, iEvent);

  // fill doubleContainers
  this->fillValueContainers(v_doubleContainer_, fillCollectionConditionMap_, iEvent);

  // fill vboolContainers
  this->fillValueContainers(v_vboolContainer_, fillCollectionConditionMap_, iEvent);

  // fill vintContainers
  this->fillValueContainers(v_vintContainer_, fillCollectionConditionMap_, iEvent);

  // fill vfloatContainers
  this->fillValueContainers(v_vfloatContainer_, fillCollectionConditionMap_, iEvent);

  // fill vdoubleContainers
  this->fillValueContainers(v_vdoubleContainer_, fillCollectionConditionMap_, iEvent);

  // reco::GenParticleCollection
  if (not iEvent.isRealData()) {
    this->fillCollectionContainer<RecoGenParticleCollectionContainer, reco::GenParticle>(
        iEvent, v_recoGenParticleCollectionContainer_, fillCollectionConditionMap_);
  }

  // reco::GenJetCollection
  if (not iEvent.isRealData()) {
    this->fillCollectionContainer<RecoGenJetCollectionContainer, reco::GenJet>(
        iEvent, v_recoGenJetCollectionContainer_, fillCollectionConditionMap_);
  }

  // reco::GenMETCollection
  if (not iEvent.isRealData()) {
    this->fillCollectionContainer<RecoGenMETCollectionContainer, reco::GenMET>(
        iEvent, v_recoGenMETCollectionContainer_, fillCollectionConditionMap_);
  }

  // reco::Track
  this->fillCollectionContainer<RecoTrackCollectionContainer, reco::Track>(
      iEvent, v_recoTrackCollectionContainer_, fillCollectionConditionMap_);

  // reco::Vertex
  this->fillCollectionContainer<RecoVertexCollectionContainer, reco::Vertex>(
      iEvent, v_recoVertexCollectionContainer_, fillCollectionConditionMap_);

  // fill TTree
  ttree_->Fill();
}

template <typename... Args>
void TrackingNTupleProducer::addBranch(const std::string& branch_name, Args... args) {
  if (ttree_) {
    if (std::find(outputBranchesToBeDropped_.begin(), outputBranchesToBeDropped_.end(), branch_name) ==
        outputBranchesToBeDropped_.end()) {
      if (ttree_->GetBranch(branch_name.c_str())) {
        throw cms::Exception("TrackingNTupleProducer::addBranch")
            << "output branch \"" << branch_name
            << "\" already exists (there was an attempt to create another TBranch with the same name)";
      } else {
        ttree_->Branch(branch_name.c_str(), args...);
      }
    } else {
      edm::LogInfo("TrackingNTupleProducer::addBranch")
          << "output branch \"" << branch_name
          << "\" will not be created (string appears in data member \"outputBranchesToBeDropped\")";
    }
  } else {
    edm::LogWarning("TrackingNTupleProducer::addBranch")
        << "pointer to TTree is null, output branch \"" << branch_name << "\" will not be created";
  }
}

bool TrackingNTupleProducer::passesTriggerResults_OR(const edm::TriggerResults& triggerResults,
                                                     const edm::Event& iEvent,
                                                     const std::vector<std::string>& paths) {
  if (paths.empty()) {
    edm::LogWarning("TrackingNTupleProducer::passesTriggerResults_OR")
        << "input error: empty list of paths for event selection, will return True";
    return true;
  }

  const auto& triggerNames = iEvent.triggerNames(triggerResults).triggerNames();

  if (triggerResults.size() != triggerNames.size()) {
    edm::LogWarning("TrackingNTupleProducer::passesTriggerResults_OR")
        << "input error: size of TriggerResults (" << triggerResults.size() << ") and TriggerNames ("
        << triggerNames.size() << ") differ, exiting function";
    return false;
  }

  for (unsigned int idx = 0; idx < triggerResults.size(); ++idx) {
    if (triggerResults.at(idx).accept() == true) {
      const auto& triggerName = triggerNames.at(idx);

      if (std::find(paths.begin(), paths.end(), triggerName) != paths.end()) {
        LogDebug("TrackingNTupleProducer::passesTriggerResults_OR")
            << "event accepted by path \"" << triggerName << "\"";
        return true;
      } else {
        const auto triggerName_unv = triggerName.substr(0, triggerName.rfind("_v"));

        if (std::find(paths.begin(), paths.end(), triggerName_unv) != paths.end()) {
          LogDebug("TrackingNTupleProducer::passesTriggerResults_OR")
              << "event accepted by path \"" << triggerName_unv << "\"";
          return true;
        }
      }
    }
  }

  return false;
}

bool TrackingNTupleProducer::passesTriggerResults_AND(const edm::TriggerResults& triggerResults,
                                                      const edm::Event& iEvent,
                                                      const std::vector<std::string>& paths) {
  if (paths.empty()) {
    edm::LogWarning("TrackingNTupleProducer::passesTriggerResults_AND")
        << "input error: empty list of paths for event selection, will return True";
    return true;
  }

  const auto& triggerNames = iEvent.triggerNames(triggerResults).triggerNames();

  if (triggerResults.size() != triggerNames.size()) {
    edm::LogWarning("TrackingNTupleProducer::passesTriggerResults_AND")
        << "input error: size of TriggerResults (" << triggerResults.size() << ") and TriggerNames ("
        << triggerNames.size() << ") differ, exiting function";

    return false;
  }

  for (unsigned int idx = 0; idx < triggerResults.size(); ++idx) {
    if (triggerResults.at(idx).accept() == false) {
      const auto& triggerName = triggerNames.at(idx);

      if (std::find(paths.begin(), paths.end(), triggerName) != paths.end()) {
        LogDebug("TrackingNTupleProducer::passesTriggerResults_AND")
            << "event not accepted by path \"" << triggerName << "\"";
        return false;
      } else {
        const auto triggerName_unv = triggerName.substr(0, triggerName.rfind("_v"));

        if (std::find(paths.begin(), paths.end(), triggerName_unv) != paths.end()) {
          LogDebug("TrackingNTupleProducer::passesTriggerResults_AND")
              << "event not accepted by path \"" << triggerName_unv << "\"";
          return false;
        }
      }
    }
  }

  return true;
}

TrackingNTupleProducer::FillCollectionConditionsMap::FillCollectionConditionsMap() { this->clear(); }

int TrackingNTupleProducer::FillCollectionConditionsMap::init(const edm::ParameterSet& pset) {
  this->clear();

  const auto& pset_strings = pset.getParameterNamesForType<std::string>();

  for (const auto& name : pset_strings) {
    if (not this->has(name)) {
      condMap_.insert({name, condition(pset.getParameter<std::string>(name))});
    }
  }

  return 0;
}

void TrackingNTupleProducer::FillCollectionConditionsMap::clear() { condMap_.clear(); }

bool TrackingNTupleProducer::FillCollectionConditionsMap::has(const std::string& name) const {
  return (condMap_.find(name) != condMap_.end());
}

const TrackingNTupleProducer::FillCollectionConditionsMap::condition&
TrackingNTupleProducer::FillCollectionConditionsMap::at(const std::string& name) const {
  if (not this->has(name)) {
    throw cms::Exception("LogicError") << "internal map has no entry associated to key \"" << name << "\"";
  }

  return condMap_.at(name);
}

bool TrackingNTupleProducer::FillCollectionConditionsMap::accept(const std::string& name) const {
  if (not this->has(name)) {
    throw cms::Exception("LogicError") << "internal map has no entry associated to key \"" << name << "\"";
  }

  return this->at(name).accept;
}

int TrackingNTupleProducer::FillCollectionConditionsMap::update(const edm::TriggerResults& triggerResults,
                                                                const edm::Event& iEvent) {
  for (auto& map_entry : condMap_) {
    map_entry.second.accept = false;
  }

  const auto& triggerNames = iEvent.triggerNames(triggerResults).triggerNames();

  if (triggerResults.size() != triggerNames.size()) {
    edm::LogWarning("InputError") << "size of TriggerResults (" << triggerResults.size() << ") and TriggerNames ("
                                  << triggerNames.size() << ") differ, exiting function";

    return 1;
  }

  for (unsigned int idx = 0; idx < triggerResults.size(); ++idx) {
    LogDebug("FillCollectionConditionsMap::update")
        << "path = " << triggerNames.at(idx) << ", accept = " << triggerResults.at(idx).accept();

    // since default value of condition::accept is false,
    // the value needs to be changed only for accepted paths
    if (triggerResults.at(idx).accept()) {
      const auto& triggerName = triggerNames.at(idx);
      const auto triggerName_unv = triggerName.substr(0, triggerName.rfind("_v"));

      for (auto& map_entry : condMap_) {
        // require match either full name or name without version
        if ((map_entry.second.path == triggerName_unv) || (map_entry.second.path == triggerName)) {
          map_entry.second.accept = triggerResults.at(idx).accept();

          LogDebug("FillCollectionConditionsMap::update")
              << "triggerResults entry \"" << triggerNames.at(idx) << "\" matches condition \"" << map_entry.second.path
              << "\" for collection \"" << map_entry.first << "\" (accept=" << map_entry.second.accept << ")";
        }
      }
    }
  }

  return 0;
}

template <typename VAL_TYPE>
int TrackingNTupleProducer::initValueContainers(std::vector<ValueContainer<VAL_TYPE>>& v_valContainers,
                                                const std::string& psetName,
                                                const edm::ParameterSet& iConfig,
                                                const VAL_TYPE defaultValue) {
  v_valContainers.clear();

  if (iConfig.exists(psetName)) {
    auto const& pset(iConfig.getParameter<edm::ParameterSet>(psetName));
    auto const& inputTagLabels(pset.getParameterNamesForType<edm::InputTag>());

    v_valContainers.reserve(inputTagLabels.size());

    for (auto const& label : inputTagLabels) {
      auto const& inputTag(pset.getParameter<edm::InputTag>(label));
      ValueContainer<VAL_TYPE> tmp(label, inputTag.label(), this->consumes<VAL_TYPE>(inputTag), defaultValue);
      v_valContainers.emplace_back(tmp);
    }

    return 0;
  }

  return 1;
}

template <typename VAL_TYPE>
void TrackingNTupleProducer::fillValueContainers(
    std::vector<ValueContainer<VAL_TYPE>>& v_valContainers,
    const TrackingNTupleProducer::FillCollectionConditionsMap& fillCollectionConditionMap,
    const edm::Event& iEvent) {
  for (auto& valueContainer_i : v_valContainers) {
    valueContainer_i.setValue(valueContainer_i.defaultValue());

    if (fillCollectionConditionMap_.has(valueContainer_i.name()) and
        (not fillCollectionConditionMap_.accept(valueContainer_i.name()))) {
      continue;
    }

    auto const& i_handle(iEvent.getHandle(valueContainer_i.token()));

    if (not i_handle.isValid()) {
      edm::LogWarning("TrackingNTupleProducer::fillValueContainers")
          << "invalid handle for input collection: \"" << valueContainer_i.inputTagLabel() << "\" (NTuple branch: \""
          << valueContainer_i.name() << "\")";
    } else {
      valueContainer_i.setValue(*i_handle);
    }
  }
}

template <typename COLL_CONTAINER_TYPE, typename OBJ_TYPE>
int TrackingNTupleProducer::initCollectionContainer(
    const edm::ParameterSet& iConfig,
    std::vector<COLL_CONTAINER_TYPE>& v_collContainer,
    std::string const& collPSetName,
    std::string const& collTypeName,
    std::unordered_map<std::string, std::string> const& stringCutObjectSelectorsMap) {
  v_collContainer.clear();

  if (iConfig.exists(collPSetName)) {
    auto const& pset_collections(iConfig.getParameter<edm::ParameterSet>(collPSetName));

    auto const& inputTagLabels_collections(pset_collections.getParameterNamesForType<edm::InputTag>());
    v_collContainer.reserve(inputTagLabels_collections.size());

    for (auto const& label : inputTagLabels_collections) {
      auto const& inputTag(pset_collections.getParameter<edm::InputTag>(label));

      LogDebug("TrackingNTupleProducer::initCollectionContainer")
          << "adding " << collTypeName << " \"" << inputTag.label() << "\" (NTuple branches: \"" << label << "_*\")";

      v_collContainer.emplace_back(
          COLL_CONTAINER_TYPE(label, inputTag.label(), this->consumes<std::vector<OBJ_TYPE>>(inputTag)));

      if (stringCutObjectSelectorsMap.find(label) != stringCutObjectSelectorsMap.end()) {
        v_collContainer.back().setStringCutObjectSelector(stringCutObjectSelectorsMap.at(label));
      }
    }

    return 0;
  }

  return 1;
}

template <typename COLL_CONTAINER_TYPE, typename OBJ_TYPE>
void TrackingNTupleProducer::fillCollectionContainer(
    edm::Event const& iEvent,
    std::vector<COLL_CONTAINER_TYPE>& v_collectionContainer,
    TrackingNTupleProducer::FillCollectionConditionsMap const& fillConditionMap) {
  for (auto& collContainer_i : v_collectionContainer) {
    collContainer_i.clear();

    if (fillConditionMap.has(collContainer_i.name()) and (not fillConditionMap.accept(collContainer_i.name()))) {
      continue;
    }

    edm::Handle<std::vector<OBJ_TYPE>> i_handle;
    iEvent.getByToken(collContainer_i.token(), i_handle);

    if (i_handle.isValid()) {
      collContainer_i.fill(*i_handle);
    } else {
      edm::LogWarning("TrackingNTupleProducer::fillCollectionContainer")
          << "invalid handle for input collection: \"" << collContainer_i.inputTagLabel() << "\" (NTuple branches: \""
          << collContainer_i.name() << "_*\")";
    }
  }
}

void TrackingNTupleProducer::fillDescriptions(edm::ConfigurationDescriptions& descriptions) {
  edm::ParameterSetDescription desc;
  desc.setUnknown();
  //  desc.add<std::string>("TTreeName", "TTreeName")->setComment("Name of TTree");
  //  desc.add<std::vector<std::string> >("TriggerResultsFilterOR")->setComment("List of HLT paths (without version) used in OR to select events in the output TTree");
  //  desc.add<std::vector<std::string> >("TriggerResultsFilterAND")->setComment("List of HLT paths (without version) used in AND to select events in the output TTree");
  //  desc.add<std::vector<std::string> >("outputBranchesToBeDropped")->setComment("Names of branches not to be included in the output TTree");
  //  desc.add<edm::InputTag>("TriggerResults", edm::InputTag("TriggerResults"))->setComment("edm::InputTag for edm::TriggerResults");
  //  desc.add<std::vector<std::string> >("TriggerResultsCollections")->setComment("List of HLT paths (without version) to be saved in the output TTree");

  //  edm::ParameterSetDescription recoVertexCollections;
  //  desc.add<edm::ParameterSetDescription>("recoVertexCollections", recoVertexCollections);
  descriptions.add("TrackingNTupleProducer", desc);
}

DEFINE_FWK_MODULE(TrackingNTupleProducer);
