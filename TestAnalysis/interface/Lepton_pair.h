#ifndef XPlusCharmAnalysis_TestAnalysis_AnalysisDriverTest01_h
#define XPlusCharmAnalysis_TestAnalysis_AnalysisDriverTest01_h

#include <vector>
#define _USE_MATH_DEFINES
#include <cmath>

#include <XPlusCharmAnalysis/Core/interface/AnalysisDriverBase.h>

class Lepton_pair : public AnalysisDriverBase {
  std::string collectionName;
  int lepton1Idx;
  int lepton2Idx;
public:
  auto const* lepton1pt( array_ptr<float>(collectionName + "_pt",  true)->At(lepton1Idx));
  auto const* lepton2pt( array_ptr<float>(collectionName + "_pt",  true)->At(lepton2Idx));
  auto const* lepton1eta(array_ptr<float>(collectionName + "_eta", true)->At(lepton1Idx));
  auto const* lepton2eta(array_ptr<float>(collectionName + "_eta", true)->At(lepton2Idx));
  auto const* lepton1phi(array_ptr<float>(collectionName + "_phi", true)->At(lepton1Idx));
  auto const* lepton2phi(array_ptr<float>(collectionName + "_phi", true)->At(lepton2Idx));
  auto const* lepton1charge(array_ptr<int>(collectionName + "_charge", true)->At(lepton1Idx));
  auto const* lepton2charge(array_ptr<int>(collectionName + "_charge", true)->At(lepton2Idx));
  std::string iso_radius;
  if(collectionName == "Muon") {
    iso_radius = "04";
  }else if (collectionName == "Electron") {
    iso_radius = "03";
  }
  auto const* lepton1iso(array_ptr<float>(collectionName + "_pfRelIso" + iso_radius + "_all", true)->At(lepton1Idx));
  auto const* lepton2iso(array_ptr<float>(collectionName + "_pfRelIso" + iso_radius + "_all", true)->At(lepton2Idx));
//protected:
  int charge() {return lepton1charge + lepton2charge}
  float invariant_mass() {return (sqrt(2 * lepton1pt * lepton2pt * (cosh(lepton1eta - lepton2eta) - cos(lepton1phi - lepton2phi))))}
  float phi() {return (lepton1phi + lepton2phi)%(2*M_PI)}
  // theta = 2*arctan(exp(-eta)
  // eta = -ln(tan(theta/2))
  float theta() {return (2 * arctan(exp(-1 * lepton1eta)) + 2 * arctan(exp(-1 * lepton2eta)))%(2 * M_PI)}
  float eta() {return (-ln(tan(theta()/2)))}
  // pt = sqrt( (pt1*cos(phi1)+pt2*cos(phi2))^2 + (pt1*sin(phi1)+pt2*sin(phi2))^2 )
  float pt() {return sqrt( pow(lepton1pt * cos(lepton1phi) + lepton2pt * cos(lepton2phi), 2) + pow(lepton1pt * sin(lepton1phi) + lepton2pt * sin(lepton2phi),2) )}
};

#endif

