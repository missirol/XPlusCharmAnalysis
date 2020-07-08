#include <XPlusCharmAnalysis/TestAnalysis/interface/AnalysisDriverTest01.h>
#include <XPlusCharmAnalysis/Core/interface/Utils.h>
#include <cmath>

AnalysisDriverTest01::AnalysisDriverTest01(const std::string& tfile, const std::string& ttree, const std::string& outputFilePath, const std::string& outputFileMode)
  : AnalysisDriverTest01(outputFilePath, outputFileMode) {

  setInputTTree(tfile, ttree);
}

AnalysisDriverTest01::AnalysisDriverTest01(const std::string& outputFilePath, const std::string& outputFileMode)
  : AnalysisDriverBase(outputFilePath, outputFileMode) {}

// pre-event-loop initialization
//   - actions prior to event loop, e.g.
//     creation of output histograms/trees,
//     configuration of global parameters
void AnalysisDriverTest01::init(){

  muonPt_min_ = 20.;

  // histogram: events counter
  addTH1D("eventsProcessed", {0, 1});
}

// event analysis: function executed inside the event loop
void AnalysisDriverTest01::analyze(){

  H1("eventsProcessed")->Fill(0.5, 1.);

  printMuons("Muon", muonPt_min_);
}

void AnalysisDriverTest01::printMuons(const std::string& collectionName, const float minPt){

  auto const nMuons(this->value<uint>("n"+collectionName));

  auto const* v_pt(this->value_ptr<float>(collectionName+"_pt"));
  auto const* v_eta(this->value_ptr<float>(collectionName+"_eta"));
  auto const* v_phi(this->value_ptr<float>(collectionName+"_phi"));
  auto const* v_mass(this->value_ptr<float>(collectionName+"_mass"));

  if(not (v_pt and v_eta and v_phi and v_mass)){
    if(verbosity_ >= 0){
      std::cout << "AnalysisDriverTest01::printMuons(\"" << collectionName << "\", " << minPt << ") -- "
                << "branches not available, at least one address is null (pt=" << v_pt << ", eta=" << v_eta
                << ", phi=" << v_phi << ", mass=" << v_mass << ") -> histograms will not be filled" << std::endl;
    }
    return;
  }

  std::ostringstream oss;
  oss << "----- Run:LuminosityBlock:Event = " << this->value<uint>("run") << ":"
      << this->value<uint>("luminosityBlock") << ":" << this->value<unsigned long long>("event")
      << std::endl;
  for(size_t muonIdx=0; muonIdx<nMuons; ++muonIdx){
    if(v_pt[muonIdx] > muonPt_min_){
      oss << "Muon #" << muonIdx << ": pt=" << v_pt[muonIdx]
        << ", eta=" << v_eta[muonIdx]
        << ", phi=" << v_phi[muonIdx]
        << ", mass=" << v_mass[muonIdx]
        << std::endl;
    }
  }
  oss << "------------------------------------------------" << std::endl;
  std::cout << oss.str();
}
