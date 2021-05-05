#ifndef XPlusCharmAnalysis_TestAnalysis_Weights_h
#define XPlusCharmAnalysis_TestAnalysis_Weights_h

#include <string>
#include <vector>
#include <sstream>
#include <cstdlib>
#include <unordered_map>

#include <TGraphAsymmErrors.h>
#include <TH1.h>
#include <TH2.h>

#include <XPlusCharmAnalysis/Core/interface/AnalysisDriverBase.h>


// #include "BTagCalibrationStandalone.h"
// #include "../../common/include/classes.h"
// #include "../../common/include/classesFwd.h"

// Pileup Data/MC Reweighting -------

/* --- PileupWeightCalculator -------
 *
 *  Description:
 *
 *   - this class serves as interface to the ROOT file(s)
 *     created by the CMSSW tool "pileupCalc.py" for the pileup profiles in DATA
 *
 *   - the class loads one pileup profile for DATA and one for MC (both via TFile)
 *     and returns the MC weight
 *     based on the provided input (true number of interactions in MC)
 *
 *  Note:
 *
 *   - this reader handles only one DATA pileup profile
 *
 *   - this means different instances of these class should be created
 *     if more than one DATA pileup profile needs to be considered
 *     (example: pileup systematic uncertainty in a physics analysis)
 *
 */
class PileupWeightCalculator
{
  public:
    explicit PileupWeightCalculator(
      const std::string&, const std::string&, const std::string&, const std::string&, const bool require_same_bins=false,
      const std::string& name="PileupWeightCalculator", const bool verbose=false
    );
    
    virtual ~PileupWeightCalculator();
   
    void set_name(const std::string& name){ name_ = name; }
    void set_verbose(const bool v){ verbose_ = v; }
  
    float weight(const int) const;
 
    protected:
      TH1* get_template(const std::string&, const std::string&) const;
    
      TH1* h_DATA_;
      TH1* h_MC_;
    
      std::string name_;
      bool verbose_;
};

#endif
