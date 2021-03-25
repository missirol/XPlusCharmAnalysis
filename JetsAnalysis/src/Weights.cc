#include "../interface/Weights.h"

#include <iostream>
#include <string>
#include <fstream>
#include <stdexcept>
#include <limits>
#include <algorithm>

#include <TFile.h>

// --- PileupWeightCalculator ---------------------------
PileupWeightCalculator::PileupWeightCalculator(
  const std::string& fpath_DATA, const std::string& hkey_DATA,
  const std::string& fpath_MC  , const std::string& hkey_MC  ,
  const bool require_same_bins,
  const std::string& name, const bool verbose
)
 : name_(name), verbose_(verbose)
{
  //std::cout<< __LINE__<< std::endl;
  h_DATA_ = this->get_template(fpath_DATA, hkey_DATA);
  h_MC_   = this->get_template(fpath_MC  , hkey_MC  );
  //std::cout<< __LINE__<< std::endl;

  if(require_same_bins)
  {
    // Minimum of x-axis range
    if(h_DATA_->GetXaxis()->GetXmin() != h_MC_->GetXaxis()->GetXmin())
    {
      throw std::runtime_error(name_+"::validate_templates -- DATA and MC pileup histograms have different minimum value on the x-axis");
    }
    // ---

    // Maximum of x-axis range
    if(h_DATA_->GetXaxis()->GetXmax() != h_MC_->GetXaxis()->GetXmax())
    {
      throw std::runtime_error(name_+"::validate_templates -- DATA and MC pileup histograms have different maximum value on the x-axis");
    }
    // ---

    // Number of bins
    if(h_DATA_->GetNbinsX() != h_MC_->GetNbinsX())
    {
      throw std::runtime_error(name_+"::validate_templates -- DATA and MC pileup histograms have different numbers of bins");
    }
    // ---
  }
}


PileupWeightCalculator::~PileupWeightCalculator()
{
  if(h_DATA_ != nullptr){ delete h_DATA_; h_DATA_ = nullptr; }
  if(h_MC_   != nullptr){ delete h_MC_  ; h_MC_   = nullptr; }
}

TH1* PileupWeightCalculator::get_template(const std::string& fpath, const std::string& hkey) const
{
   TFile* tfile = TFile::Open(fpath.c_str());
   if(tfile == nullptr)
   {
     throw std::runtime_error(name_+"::get_template -- failed to open TFile with path "+fpath);
   }
   else if(verbose_)
   {
     std::cout << name_ << "::get_template -- opened input TFile, path = " << fpath << std::endl;
   }
      
   TH1* th1 = dynamic_cast<TH1*>(tfile->Get(hkey.c_str()));
   if(th1 == nullptr)
   {
     throw std::runtime_error(name_+"::get_template -- target TH1 object (key="+hkey+") not found in input file "+fpath);
   }
   else if(verbose_)
   {
     std::cout << name_ << "::get_template -- accessed TH1* object, key = " << hkey << std::endl;
   }
      
   th1->SetDirectory(0);
            
   tfile->Close();
              
   const auto th1_integ = th1->Integral(0, -1);
                
   if(th1_integ == 0.)
   {
     throw std::runtime_error(name_+"::get_template -- pileup histogram with null integral (file="+fpath+", histogram="+hkey+")");
   }
      
  th1->Scale(1.0 / th1_integ);
  
    return th1;
}

float PileupWeightCalculator::weight(const int mc_pileup) const
{
  //std::cout<< __LINE__<< std::endl;
  const int bin_DATA = h_DATA_->GetXaxis()->FindBin(mc_pileup);
  const int bin_MC   = h_MC_  ->GetXaxis()->FindBin(mc_pileup);
            
  //std::cout<< __LINE__<< std::endl;
  const float val_DATA = h_DATA_->GetBinContent(bin_DATA);
  const float val_MC   = h_MC_  ->GetBinContent(bin_MC  );
  //std::cout<< __LINE__<< std::endl;
                
  const float wgt = (val_DATA == 0.) ? 0.0 : ((val_MC != 0.) ? (val_DATA / val_MC) : 1.0);
                  
  if(verbose_)
  {
    std::cout << std::endl;
    std::cout << name_ << "::weight(" << mc_pileup << ") -- DATA bin number  = " << bin_DATA << std::endl;
    std::cout << name_ << "::weight(" << mc_pileup << ") -- MC   bin number  = " << bin_MC   << std::endl;
    std::cout << name_ << "::weight(" << mc_pileup << ") -- DATA bin content = " << val_DATA << std::endl;
    std::cout << name_ << "::weight(" << mc_pileup << ") -- MC   bin content = " << val_MC   << std::endl;
    std::cout << name_ << "::weight(" << mc_pileup << ") -- pileup weight    = " << wgt      << std::endl;
    std::cout << std::endl;
  }
  
  return wgt;
}

