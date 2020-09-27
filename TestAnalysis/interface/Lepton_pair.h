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
/*
  float lepton1pt()    { auto const* a(array_ptr<float>(collectionName + "_pt",  true)) ; return (a->At(lepton1Idx)); }
  float lepton2pt()    { auto const* b(array_ptr<float>(collectionName + "_pt",  true)) ; return (b->At(lepton2Idx)); }
  float lepton1eta()   { auto const* c(array_ptr<float>(collectionName + "_eta", true)) ; return (c->At(lepton1Idx)); }
  float lepton2eta()   { auto const* d(array_ptr<float>(collectionName + "_eta", true)) ; return (d->At(lepton2Idx)); }
  float lepton1phi()   { auto const* e(array_ptr<float>(collectionName + "_phi", true)) ; return (e->At(lepton1Idx)); }
  float lepton2phi()   { auto const* f(array_ptr<float>(collectionName + "_phi", true)) ; return (f->At(lepton2Idx)); }
  int   lepton1charge(){ auto const* g(array_ptr<int>(collectionName + "_charge", true)); return (g->At(lepton1Idx)); }
  int   lepton2charge(){ auto const* h(array_ptr<int>(collectionName + "_charge", true)); return (h->At(lepton2Idx)); }
  std::string iso_radius() {
    if(collectionName == "Electron") { return "03"; }
    else {return "04"; }
  }
  float lepton1iso() { auto const* k(array_ptr<float>(collectionName + "_pfRelIso" + iso_radius() + "_all", true)); return (k->At(lepton1Idx)); }
  float lepton2iso() { auto const* l(array_ptr<float>(collectionName + "_pfRelIso" + iso_radius() + "_all", true)); return (l->At(lepton2Idx)); }
  int charge() { return lepton1charge() + lepton2charge(); }
*/
  float lepton1pt()    ;
  float lepton2pt()    ;
  float lepton1eta()   ;
  float lepton2eta()   ;
  float lepton1phi()   ;
  float lepton2phi()   ;
  int   lepton1charge();
  int   lepton2charge();
  std::string iso_radius();
  float lepton1iso() ;
  float lepton2iso() ;
  int charge() ; 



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

  double l1pt =  lepton1pt(); 
  double l2pt =  lepton2pt(); 
  double l1eta = lepton1eta();
  double l2eta = lepton2eta();
  double l1phi = lepton1phi();
  double l2phi = lepton2phi();
  ROOT::Math::PtEtaPhiMVector lepton1p4;
  //lepton1p4.SetCoordinates(l1pt, l1eta, l1phi, 0.1057);
  ROOT::Math::PtEtaPhiMVector lepton2p4; 
  //lepton2p4.SetCoordinates(l2pt, l2eta, l2phi, 0.1057);
  ROOT::Math::PtEtaPhiMVector p4 = lepton1p4 + lepton2p4;

  float invariant_mass(){return p4.M();}
  float pt(){return p4.Pt();}
  float eta(){return p4.Eta();}
  float phi(){return p4.Phi();}
  //float theta(){return p4.Theta();}

};

#endif

