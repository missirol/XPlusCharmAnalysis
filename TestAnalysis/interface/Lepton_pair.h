#ifndef XPlusCharmAnalysis_TestAnalysis_Lepton_pair_h
#define XPlusCharmAnalysis_TestAnalysis_Lepton_pair_h

#include <vector>
#define _USE_MATH_DEFINES
#include <cmath>

#include <Math/Vector4Dfwd.h>
#include <Math/GenVector/LorentzVector.h>
#include <Math/GenVector/PtEtaPhiM4D.h>

class Lepton_pair {
 public:
  explicit Lepton_pair(ROOT::Math::PtEtaPhiMVector const& l1_p4, ROOT::Math::PtEtaPhiMVector const& l2_p4, int const l1_q, int const l2_q, float const l1_iso=-1.f, float const l2_iso=-1.f)
    : l1_p4_(l1_p4)
    , l2_p4_(l2_p4)
    , p4_(l1_p4 + l2_p4)
    , l1_q_(l1_q)
    , l2_q_(l2_q)
    , l1_iso_(l1_iso)
    , l2_iso_(l2_iso)
  {}

  inline float lepton1pt() const { return l1_p4_.pt(); }
  inline float lepton2pt() const { return l2_p4_.pt(); }
  inline float lepton1eta() const { return l1_p4_.eta(); }
  inline float lepton2eta() const { return l2_p4_.eta(); }
  inline float lepton1phi() const { return l1_p4_.phi(); }
  inline float lepton2phi() const { return l2_p4_.phi(); }
  inline int lepton1charge() const { return l1_q_; }
  inline int lepton2charge() const { return l2_q_; }
  inline float lepton1iso() const { return l1_iso_; }
  inline float lepton2iso() const { return l2_iso_; }

  inline float pt() const { return p4_.Pt(); }
  inline float eta() const { return p4_.Eta(); }
  inline float phi() const { return p4_.Phi(); }
  inline float mass() const { return p4_.M(); }
  inline int charge() const { return lepton1charge() + lepton2charge(); }

 protected:

  ROOT::Math::PtEtaPhiMVector const l1_p4_;
  ROOT::Math::PtEtaPhiMVector const l2_p4_;
  ROOT::Math::PtEtaPhiMVector const p4_;

  int const l1_q_;
  int const l2_q_;

  float const l1_iso_;
  float const l2_iso_;
};

#endif
