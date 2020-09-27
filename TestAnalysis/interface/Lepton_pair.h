#ifndef XPlusCharmAnalysis_TestAnalysis_Lepton_pair_h
#define XPlusCharmAnalysis_TestAnalysis_Lepton_pair_h

#include <vector>
#define _USE_MATH_DEFINES
#include <cmath>

#include <Math/Vector4Dfwd.h>
#include <Math/GenVector/LorentzVector.h>
#include <Math/GenVector/PtEtaPhiM4D.h>


#include <XPlusCharmAnalysis/Core/interface/AnalysisDriverBase.h>

class Lepton_pair : public AnalysisDriverBase {
  std::string collectionName;
  size_t lepton1Idx;
  size_t lepton2Idx;
public:
  Lepton_pair (std::string, const size_t, const size_t);
  ~Lepton_pair() override {}
  auto lepton1pt()    { auto const* a(array_ptr<float>(collectionName + "_pt",  true)) ; return (a->At(lepton1Idx)); }
  auto lepton2pt()    { auto const* b(array_ptr<float>(collectionName + "_pt",  true)) ; return (b->At(lepton2Idx)); }
  auto lepton1eta()   { auto const* c(array_ptr<float>(collectionName + "_eta", true)) ; return (c->At(lepton1Idx)); }
  auto lepton2eta()   { auto const* d(array_ptr<float>(collectionName + "_eta", true)) ; return (d->At(lepton2Idx)); }
  auto lepton1phi()   { auto const* e(array_ptr<float>(collectionName + "_phi", true)) ; return (e->At(lepton1Idx)); }
  auto lepton2phi()   { auto const* f(array_ptr<float>(collectionName + "_phi", true)) ; return (f->At(lepton2Idx)); }
  auto lepton1charge(){ auto const* g(array_ptr<int>(collectionName + "_charge", true)); return (g->At(lepton1Idx)); }
  auto lepton2charge(){ auto const* h(array_ptr<int>(collectionName + "_charge", true)); return (h->At(lepton2Idx)); }
  std::string iso_radius() {
    if(collectionName == "Electron") { return "03"; }
    else {return "04"; }
  }
  auto lepton1iso() { auto const* k(array_ptr<float>(collectionName + "_pfRelIso" + iso_radius() + "_all", true)); return (k->At(lepton1Idx)); }
  auto lepton2iso() { auto const* l(array_ptr<float>(collectionName + "_pfRelIso" + iso_radius() + "_all", true)); return (l->At(lepton2Idx)); }
//protected:
  int charge() { return lepton1charge() + lepton2charge(); }



  // ----- kinematic variables the manual way ----- //
  /*
  float invariant_mass() { return (sqrt(2 * lepton1pt() * lepton2pt() * (cosh(lepton1eta() - lepton2eta()) - cos(lepton1phi() - lepton2phi())))); }
  // phi //
  float phi() { 
    float phi_temp(lepton1phi() + lepton2phi()); 
    while( phi_temp > (2*M_PI)) {
      phi_temp -= (2*M_PI);
    }
    return phi_temp;
  }
  // theta = 2*arctan(exp(-eta)
  // eta = -ln(tan(theta/2))
  float theta() { 
    float theta_temp(2 * atan(exp(-1 * lepton1eta())) + 2 * atan(exp(-1 * lepton2eta())));
    while(theta_temp > (2 * M_PI)) {
      theta_temp -= (2 * M_PI);
    }
    return theta_temp;
  }
  float eta() { return (-log(tan(theta()/2))); }
  // pt = sqrt( (pt1*cos(phi1)+pt2*cos(phi2))^2 + (pt1*sin(phi1)+pt2*sin(phi2))^2 )
  float pt() { return sqrt( pow(lepton1pt() * cos(lepton1phi()) + lepton2pt() * cos(lepton2phi()), 2) + pow(lepton1pt() * sin(lepton1phi()) + lepton2pt() * sin(lepton2phi()),2) ); }
  */


  // ----- kinematic variables the root way ----- //
  ROOT::Math::PtEtaPhiMVector lepton1p4(lepton1pt(), lepton1eta(), lepton1phi(), 0.1057);
  ROOT::Math::PtEtaPhiMVector lepton2p4(lepton2pt(), lepton2eta(), lepton2phi(), 0.1057);
  ROOT::Math::PtEtaPhiMVector p4(lepton1p4 + lepton2p4);

  float invariant_mass(){return p4.M();}
  float pt(){return p4.Pt();}
  float eta(){return p4.Eta();}
  float phi(){return p4.Phi();}
  //float theta(){return p4.Theta();}

};

#endif

