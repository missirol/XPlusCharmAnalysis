    
#include <XPlusCharmAnalysis/HPlusCharm/interface/AnalysisDriverHggPlusCharmGENLevel.h>
#include <XPlusCharmAnalysis/Core/interface/Utils.h>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <numeric>
#include <cmath>
#include<TApplication.h>
#include<TStyle.h>
#include<TCanvas.h>

#include <Math/GenVector/VectorUtil.h>

AnalysisDriverHggPlusCharmGENLevel::AnalysisDriverHggPlusCharmGENLevel( const std::string& tfile,
                    const std::string& ttree,
                    const std::string& outputFilePath,
                    const std::string& outputFileMode
                  )
    : AnalysisDriverHggPlusCharmGENLevel(outputFilePath, outputFileMode) {
  setInputTTree(tfile, ttree);
}

AnalysisDriverHggPlusCharmGENLevel::AnalysisDriverHggPlusCharmGENLevel( const std::string& outputFilePath,
                    const std::string& outputFileMode
                  )
    : AnalysisDriverBase(outputFilePath, outputFileMode) {}

// pre-event-loop initialization
//   - actions prior to event loop, e.g.
//     creation of output histograms/trees,
//     configuration of global parameters
void AnalysisDriverHggPlusCharmGENLevel::init() {

    // photon pt treshold
    photonPt1_min_ = 25.;
    
     // histogram: events counters
    addTH1D("eventsProcessed", {0, 1});
    addTH1D("hasGoodDiphotonKinOnlyGEN", {0, 1});
    addTH1D("hasCjet", {0, 1});
  
    addTH1D("eventsProcessedWeighted",                 utils::linvec(0, 1, 7));

    // weighted histograms
    int n_titles  = 13;
    int n_var     = 7;
    int n_pdf_var = 100;
    
    std::string titles[n_titles] = {"nGENj", "nCj", "hst_CJ", "shst_CJ", "H_gg", "H_c", "photons", "cut_photons", "cut_4V_photons", "no_cuts_cjet", "no_pt_cuts_cjet", "diphoton_mass", "cjet_pt_vs_eta"};
    std::string var[n_var]       = {"", "_5_5", "_5_1", "_1_5", "_2_1", "_1_2", "_2_2"};

    // scale variations
    for (int i = 0; i < n_titles; i++){
        
        if ( titles[i] == "nGENj" || titles[i] == "nCj" ){
            for (int j = 0; j < n_var; j++){
                addTH1D(titles[i] + var[j],   utils::linvec(0, 1, 20));
            }
        } else if ( titles[i] == "diphoton_mass" ){
           for (int j = 0; j < n_var; j++){
                addTH1D(titles[i] + var[j],   utils::linvec(0, 0.5, 400));
            }  
        } else if ( titles[i] == "cjet_pt_vs_eta" ){
            for (int j = 0; j < n_var; j++){
                addTH2D(titles[i] + var[j],   utils::linvec(0, 0.5, 400), utils::linvec(0, 0.5, 400));
            } 
        } else {
            for (int j = 0; j < n_var; j++){
                addTH1D(titles[i] + "_pt"  + var[j],  utils::linvec( 0, 0.5, 400));
                addTH1D(titles[i] + "_eta" + var[j],  utils::linvec(-7, 0.1, 140));
            } 
        }
    }

    // pdf variations added separately to leave them at the end of the file
    for (int i = 0; i < n_titles; i++){
        
        if ( titles[i] == "nGENj" || titles[i] == "nCj" ){
            for (int j = 0; j < n_pdf_var; j++){
                addTH1D(titles[i] + "_pdf_" + std::to_string(j),   utils::linvec(0, 1, 20));
            }
        } else if ( titles[i] == "diphoton_mass" ){
           for (int j = 0; j < n_pdf_var; j++){
                addTH1D(titles[i] + "_pdf_" + std::to_string(j),   utils::linvec(0, 0.5, 400));
            }  
        } else if ( titles[i] == "cjet_pt_vs_eta" ){
            for (int j = 0; j < n_pdf_var; j++){
                addTH2D(titles[i] + "_pdf_" + std::to_string(j),   utils::linvec(0, 0.5, 400), utils::linvec(0, 0.5, 400));
            } 
        } else {
            for (int j = 0; j < n_pdf_var; j++){
                addTH1D(titles[i] + "_pt"  + "_pdf_" + std::to_string(j),  utils::linvec( 0, 0.5, 400));
                addTH1D(titles[i] + "_eta" + "_pdf_" + std::to_string(j),  utils::linvec(-7, 0.1, 140));
            } 
        }
    }

}

// event analysis: function executed inside the event loop
void AnalysisDriverHggPlusCharmGENLevel::analyze() {

    auto const genWeight      = *value_ptr<float>("Generator_weight", true);
    auto const* varWeight     =  array_ptr<float>("LHEScaleWeight",   true);
    auto const nLHEPdfWeight  = *value_ptr<UInt_t>("nLHEPdfWeight",    true);
    auto const* varPdfWeight  =  array_ptr<float>("LHEPdfWeight",     true);

    H1("eventsProcessed")         -> Fill(0.5           );
    H1("eventsProcessedWeighted") -> Fill(0.5, genWeight);

    for (uint i = 0; i < 9; i++){
        if (i == 0) { H1("eventsProcessedWeighted") -> Fill(1.5, varWeight -> At(i) * genWeight); }
        if (i == 1) { H1("eventsProcessedWeighted") -> Fill(2.5, varWeight -> At(i) * genWeight); }
        if (i == 3) { H1("eventsProcessedWeighted") -> Fill(3.5, varWeight -> At(i) * genWeight); }
        if (i == 5) { H1("eventsProcessedWeighted") -> Fill(4.5, varWeight -> At(i) * genWeight); }
        if (i == 7) { H1("eventsProcessedWeighted") -> Fill(5.5, varWeight -> At(i) * genWeight); }
        if (i == 8) { H1("eventsProcessedWeighted") -> Fill(6.5, varWeight -> At(i) * genWeight); } 
    }

    std::vector <UInt_t> phIdx;
    std::vector <UInt_t> cjIdx;

    ROOT::Math::PtEtaPhiMVector photon_4V[3]; //0,1: photons; 2: diphoton

    auto const  nGenPart                 = *value_ptr<uint> ("nGenPart",                 true);
    auto const* GenPart_pt               = array_ptr<float> ("GenPart_pt",               true);
    auto const* GenPart_eta              = array_ptr<float> ("GenPart_eta",              true);
    auto const* GenPart_phi              = array_ptr<float> ("GenPart_phi",              true);
    auto const* GenPart_mass             = array_ptr<float> ("GenPart_mass",             true);
    auto const* GenPart_pdgId            = array_ptr<int>   ("GenPart_pdgId",            true);
    auto const* GenPart_genPartIdxMother = array_ptr<int>   ("GenPart_genPartIdxMother", true);


    // Gen Jets
    auto const  nGenJet              = *value_ptr<uint>         ("nGenJet",              true);
    auto const* GenJet_pt            = array_ptr<float>         ("GenJet_pt",            true);
    auto const* GenJet_eta           = array_ptr<float>         ("GenJet_eta",           true);
    auto const* GenJet_phi           = array_ptr<float>         ("GenJet_phi",           true);
    auto const* GenJet_mass          = array_ptr<float>         ("GenJet_mass",          true);
    auto const* GenJet_hadronFlavour = array_ptr<unsigned char> ("GenJet_hadronFlavour", true);

    
    // Look for Higgs decay photons
    for (uint idx = 0; idx < nGenPart; ++idx) {
        if (std::abs(GenPart_pdgId->At(idx)) == 22 && GenPart_pdgId->At(GenPart_genPartIdxMother->At(idx)) == 25){
            auto const isEB = std::abs(GenPart_eta->At(idx)) < 2.5;//1.4442;
            //auto const isEE = std::abs(GenPart_eta->At(idx)) > 1.556 and std::abs(GenPart_eta->At(idx)) < 2.5;

            H1("photons_pt")        -> Fill( GenPart_pt->At(idx),  genWeight );
            H1("photons_pt_5_5")    -> Fill( GenPart_pt->At(idx),  varWeight -> At(0) * genWeight );
            H1("photons_pt_5_1")    -> Fill( GenPart_pt->At(idx),  varWeight -> At(1) * genWeight );
            H1("photons_pt_1_5")    -> Fill( GenPart_pt->At(idx),  varWeight -> At(3) * genWeight );
            H1("photons_pt_2_1")    -> Fill( GenPart_pt->At(idx),  varWeight -> At(7) * genWeight );
            H1("photons_pt_1_2")    -> Fill( GenPart_pt->At(idx),  varWeight -> At(5) * genWeight );
            H1("photons_pt_2_2")    -> Fill( GenPart_pt->At(idx),  varWeight -> At(8) * genWeight );

            H1("photons_eta")       -> Fill( GenPart_eta->At(idx),  genWeight );
            H1("photons_eta_5_5")   -> Fill( GenPart_eta->At(idx),  varWeight -> At(0) * genWeight );
            H1("photons_eta_5_1")   -> Fill( GenPart_eta->At(idx),  varWeight -> At(1) * genWeight );
            H1("photons_eta_1_5")   -> Fill( GenPart_eta->At(idx),  varWeight -> At(3) * genWeight );
            H1("photons_eta_2_1")   -> Fill( GenPart_eta->At(idx),  varWeight -> At(7) * genWeight );
            H1("photons_eta_1_2")   -> Fill( GenPart_eta->At(idx),  varWeight -> At(5) * genWeight );
            H1("photons_eta_2_2")   -> Fill( GenPart_eta->At(idx),  varWeight -> At(8) * genWeight );
           
            // pdf variations
            if ( nLHEPdfWeight <= 100 ){
                for (UInt_t i = 0; i < nLHEPdfWeight; i++){
                    std::string str = "photons_pt_pdf_";
                    str += std::to_string(i);
                    H1(str) -> Fill( GenPart_pt->At(idx),   varPdfWeight -> At(i) * genWeight );
                    str = "photons_eta_pdf_";
                    str += std::to_string(i);
                    H1(str) -> Fill( GenPart_eta->At(idx),  varPdfWeight -> At(i) * genWeight );
                }
            }

            if (isEB){
                // photon indices
                if (GenPart_pt->At(idx) > photonPt1_min_){
                    H1("cut_photons_pt")        -> Fill( GenPart_pt->At(idx),  genWeight );
                    H1("cut_photons_pt_5_5")    -> Fill( GenPart_pt->At(idx),  varWeight -> At(0) * genWeight );
                    H1("cut_photons_pt_5_1")    -> Fill( GenPart_pt->At(idx),  varWeight -> At(1) * genWeight );
                    H1("cut_photons_pt_1_5")    -> Fill( GenPart_pt->At(idx),  varWeight -> At(3) * genWeight );
                    H1("cut_photons_pt_2_1")    -> Fill( GenPart_pt->At(idx),  varWeight -> At(7) * genWeight );
                    H1("cut_photons_pt_1_2")    -> Fill( GenPart_pt->At(idx),  varWeight -> At(5) * genWeight );
                    H1("cut_photons_pt_2_2")    -> Fill( GenPart_pt->At(idx),  varWeight -> At(8) * genWeight );

                    H1("cut_photons_eta")       -> Fill( GenPart_eta->At(idx),  genWeight );
                    H1("cut_photons_eta_5_5")   -> Fill( GenPart_eta->At(idx),  varWeight -> At(0) * genWeight );
                    H1("cut_photons_eta_5_1")   -> Fill( GenPart_eta->At(idx),  varWeight -> At(1) * genWeight );
                    H1("cut_photons_eta_1_5")   -> Fill( GenPart_eta->At(idx),  varWeight -> At(3) * genWeight );
                    H1("cut_photons_eta_2_1")   -> Fill( GenPart_eta->At(idx),  varWeight -> At(7) * genWeight );
                    H1("cut_photons_eta_1_2")   -> Fill( GenPart_eta->At(idx),  varWeight -> At(5) * genWeight );
                    H1("cut_photons_eta_2_2")   -> Fill( GenPart_eta->At(idx),  varWeight -> At(8) * genWeight );

                    // pdf variations
                    if ( nLHEPdfWeight <= 100 ){
                        for (UInt_t i = 0; i < nLHEPdfWeight; i++){
                            std::string str = "cut_photons_pt_pdf_";
                            str += std::to_string(i);
                            H1(str) -> Fill( GenPart_pt->At(idx),   varPdfWeight -> At(i) * genWeight );
                            str = "cut_photons_eta_pdf_";
                            str += std::to_string(i);
                            H1(str) -> Fill( GenPart_eta->At(idx),  varPdfWeight -> At(i) * genWeight );
                        }
                    }
                    
                    phIdx.push_back(idx);  
                }
            }
        }
    }

    
    // If both H yy are good go on
    if ( (phIdx.size() == 2) ) {
        H1("hasGoodDiphotonKinOnlyGEN")->Fill(0.5, genWeight);

        photon_4V[0].SetPt  ( GenPart_pt   -> At( phIdx.at(0)) );
        photon_4V[0].SetEta ( GenPart_eta  -> At( phIdx.at(0)) );
        photon_4V[0].SetPhi ( GenPart_phi  -> At( phIdx.at(0)) );
        photon_4V[0].SetM   ( GenPart_mass -> At( phIdx.at(0)) );

        photon_4V[1].SetPt  ( GenPart_pt   -> At( phIdx.at(1)) );
        photon_4V[1].SetEta ( GenPart_eta  -> At( phIdx.at(1)) );
        photon_4V[1].SetPhi ( GenPart_phi  -> At( phIdx.at(1)) );
        photon_4V[1].SetM   ( GenPart_mass -> At( phIdx.at(1)) );

        photon_4V[2] = photon_4V[0] + photon_4V[1];

        H1("cut_4V_photons_pt")       -> Fill( photon_4V[0].Pt(),  genWeight   );
        H1("cut_4V_photons_pt")       -> Fill( photon_4V[1].Pt(),  genWeight   );
        H1("cut_4V_photons_pt_5_5")   -> Fill( photon_4V[0].Pt(),  varWeight -> At(0) * genWeight );
        H1("cut_4V_photons_pt_5_5")   -> Fill( photon_4V[1].Pt(),  varWeight -> At(0) * genWeight );
        H1("cut_4V_photons_pt_5_1")   -> Fill( photon_4V[0].Pt(),  varWeight -> At(1) * genWeight );
        H1("cut_4V_photons_pt_5_1")   -> Fill( photon_4V[1].Pt(),  varWeight -> At(1) * genWeight );
        H1("cut_4V_photons_pt_1_5")   -> Fill( photon_4V[0].Pt(),  varWeight -> At(3) * genWeight );
        H1("cut_4V_photons_pt_1_5")   -> Fill( photon_4V[1].Pt(),  varWeight -> At(3) * genWeight );
        H1("cut_4V_photons_pt_2_1")   -> Fill( photon_4V[0].Pt(),  varWeight -> At(7) * genWeight );
        H1("cut_4V_photons_pt_2_1")   -> Fill( photon_4V[1].Pt(),  varWeight -> At(7) * genWeight );
        H1("cut_4V_photons_pt_1_2")   -> Fill( photon_4V[0].Pt(),  varWeight -> At(5) * genWeight );
        H1("cut_4V_photons_pt_1_2")   -> Fill( photon_4V[1].Pt(),  varWeight -> At(5) * genWeight );
        H1("cut_4V_photons_pt_2_2")   -> Fill( photon_4V[0].Pt(),  varWeight -> At(8) * genWeight );
        H1("cut_4V_photons_pt_2_2")   -> Fill( photon_4V[1].Pt(),  varWeight -> At(8) * genWeight );

        // diphoton mass
        H1("diphoton_mass")       -> Fill( photon_4V[2].M(),  genWeight );
        H1("diphoton_mass_5_5")   -> Fill( photon_4V[2].M(),  varWeight -> At(0) * genWeight );
        H1("diphoton_mass_5_1")   -> Fill( photon_4V[2].M(),  varWeight -> At(1) * genWeight );
        H1("diphoton_mass_1_5")   -> Fill( photon_4V[2].M(),  varWeight -> At(3) * genWeight );
        H1("diphoton_mass_2_1")   -> Fill( photon_4V[2].M(),  varWeight -> At(7) * genWeight );
        H1("diphoton_mass_1_2")   -> Fill( photon_4V[2].M(),  varWeight -> At(5) * genWeight );
        H1("diphoton_mass_2_2")   -> Fill( photon_4V[2].M(),  varWeight -> At(8) * genWeight );

        // Fill H distributions
        H1("H_gg_pt")      -> Fill( photon_4V[2].Pt(),  genWeight   );
        H1("H_gg_pt_5_5")  -> Fill( photon_4V[2].Pt(),  varWeight -> At(0) *genWeight );
        H1("H_gg_pt_5_1")  -> Fill( photon_4V[2].Pt(),  varWeight -> At(1) *genWeight );
        H1("H_gg_pt_1_5")  -> Fill( photon_4V[2].Pt(),  varWeight -> At(3) *genWeight );
        H1("H_gg_pt_1_2")  -> Fill( photon_4V[2].Pt(),  varWeight -> At(5) *genWeight );
        H1("H_gg_pt_2_1")  -> Fill( photon_4V[2].Pt(),  varWeight -> At(7) *genWeight );
        H1("H_gg_pt_2_2")  -> Fill( photon_4V[2].Pt(),  varWeight -> At(8) *genWeight );
 
        H1("H_gg_eta")     -> Fill( photon_4V[2].Eta(), genWeight   );
        H1("H_gg_eta_5_5") -> Fill( photon_4V[2].Eta(), varWeight -> At(0) *genWeight );
        H1("H_gg_eta_5_1") -> Fill( photon_4V[2].Eta(), varWeight -> At(1) *genWeight );
        H1("H_gg_eta_1_5") -> Fill( photon_4V[2].Eta(), varWeight -> At(3) *genWeight );
        H1("H_gg_eta_1_2") -> Fill( photon_4V[2].Eta(), varWeight -> At(5) *genWeight );
        H1("H_gg_eta_2_1") -> Fill( photon_4V[2].Eta(), varWeight -> At(7) *genWeight );
        H1("H_gg_eta_2_2") -> Fill( photon_4V[2].Eta(), varWeight -> At(8) *genWeight );

        // pdf variations
        if ( nLHEPdfWeight <= 100 ){
            for (UInt_t i = 0; i < nLHEPdfWeight; i++){
                std::string str = "H_gg_pt_pdf_";
                str += std::to_string(i);
                H1(str) -> Fill( photon_4V[2].Pt(),   varPdfWeight -> At(i) * genWeight );
                str = "H_gg_eta_pdf_";
                str += std::to_string(i);
                H1(str) -> Fill( photon_4V[2].Eta(),  varPdfWeight -> At(i) * genWeight );
            }
        }
        

        // Gen Jets

        // Look for c-jets
        for (uint idx = 0; idx < nGenJet; ++idx) {
            auto const genJet_p4 = ROOT::Math::PtEtaPhiMVector(GenJet_pt->At(idx), GenJet_eta->At(idx), GenJet_phi->At(idx), GenJet_mass->At(idx));

            if (ROOT::Math::VectorUtil::DeltaR(genJet_p4, photon_4V[0]) > 0.4 && ROOT::Math::VectorUtil::DeltaR(genJet_p4, photon_4V[1]) > 0.4){
                //flavor selection
                if ( GenJet_hadronFlavour->At(idx) == 4 ){    
                    H1("no_cuts_cjet_pt")         -> Fill( genJet_p4.Pt(),   genWeight                     );
                    H1("no_cuts_cjet_pt_5_5")     -> Fill( genJet_p4.Pt(),   varWeight -> At(0) *genWeight );
                    H1("no_cuts_cjet_pt_5_1")     -> Fill( genJet_p4.Pt(),   varWeight -> At(1) *genWeight );
                    H1("no_cuts_cjet_pt_1_5")     -> Fill( genJet_p4.Pt(),   varWeight -> At(3) *genWeight );
                    H1("no_cuts_cjet_pt_1_2")     -> Fill( genJet_p4.Pt(),   varWeight -> At(5) *genWeight );
                    H1("no_cuts_cjet_pt_2_1")     -> Fill( genJet_p4.Pt(),   varWeight -> At(7) *genWeight );
                    H1("no_cuts_cjet_pt_2_2")     -> Fill( genJet_p4.Pt(),   varWeight -> At(8) *genWeight );
                    
                    H2("cjet_pt_vs_eta")         -> Fill( genJet_p4.Pt(),    genJet_p4.Eta(),  genWeight                     );
                    H2("cjet_pt_vs_eta_5_5")     -> Fill( genJet_p4.Pt(),    genJet_p4.Eta(),  varWeight -> At(0) *genWeight );
                    H2("cjet_pt_vs_eta_5_1")     -> Fill( genJet_p4.Pt(),    genJet_p4.Eta(),  varWeight -> At(1) *genWeight );
                    H2("cjet_pt_vs_eta_1_5")     -> Fill( genJet_p4.Pt(),    genJet_p4.Eta(),  varWeight -> At(3) *genWeight );
                    H2("cjet_pt_vs_eta_1_2")     -> Fill( genJet_p4.Pt(),    genJet_p4.Eta(),  varWeight -> At(5) *genWeight );
                    H2("cjet_pt_vs_eta_2_1")     -> Fill( genJet_p4.Pt(),    genJet_p4.Eta(),  varWeight -> At(7) *genWeight );
                    H2("cjet_pt_vs_eta_2_2")     -> Fill( genJet_p4.Pt(),    genJet_p4.Eta(),  varWeight -> At(8) *genWeight );

                    // pdf variations
                    if ( nLHEPdfWeight <= 100 ){
                        for (UInt_t i = 0; i < nLHEPdfWeight; i++){
                            std::string str = "no_cuts_cjet_pt_pdf_";
                            str += std::to_string(i);
                            H1(str) -> Fill( genJet_p4.Pt(),   varPdfWeight -> At(i) * genWeight );
                            str = "cjet_pt_vs_eta_pdf_";
                            str += std::to_string(i);
                            H2(str) -> Fill( genJet_p4.Pt(),    genJet_p4.Eta(),  varPdfWeight -> At(i) * genWeight );
                        }
                    }

                    //eta selection
                    if ( std::abs(GenJet_eta->At(idx)) < 2.5 ){
                        H1("no_pt_cuts_cjet_pt")         -> Fill( genJet_p4.Pt(),   genWeight                     );
                        H1("no_pt_cuts_cjet_pt_5_5")     -> Fill( genJet_p4.Pt(),   varWeight -> At(0) *genWeight );
                        H1("no_pt_cuts_cjet_pt_5_1")     -> Fill( genJet_p4.Pt(),   varWeight -> At(1) *genWeight );
                        H1("no_pt_cuts_cjet_pt_1_5")     -> Fill( genJet_p4.Pt(),   varWeight -> At(3) *genWeight );
                        H1("no_pt_cuts_cjet_pt_1_2")     -> Fill( genJet_p4.Pt(),   varWeight -> At(5) *genWeight );
                        H1("no_pt_cuts_cjet_pt_2_1")     -> Fill( genJet_p4.Pt(),   varWeight -> At(7) *genWeight );
                        H1("no_pt_cuts_cjet_pt_2_2")     -> Fill( genJet_p4.Pt(),   varWeight -> At(8) *genWeight );

                        // pdf variations
                        if ( nLHEPdfWeight <= 100 ){
                            for (UInt_t i = 0; i < nLHEPdfWeight; i++){
                                std::string str = "no_pt_cuts_cjet_pt_pdf_";
                                str += std::to_string(i);
                                H1(str) -> Fill( genJet_p4.Pt(),   varPdfWeight -> At(i) * genWeight );
                            }
                        }

                        //pt selection
                        if ( GenJet_pt->At(idx) > 25. ){ 
                            //std::cout << " c-jet pt = " << genJet_p4.Pt() << " eta = " << genJet_p4.Eta() << " had flavor = " << +GenJet_hadronFlavour->At(idx) << std::endl;                       
                            cjIdx.push_back(idx);
                        }
                    }
                }   
            }
        }

        Float_t hst_pt     = 0;
        Float_t shst_pt    = 0;
        Int_t   hst_c_idx  = -1;
        Int_t   shst_c_idx = -1;
        
        if ( cjIdx.size() > 0 ){ 
            H1("hasCjet")->Fill(0.5, genWeight);
            ROOT::Math::PtEtaPhiMVector c_jet_4V[cjIdx.size()]; 

            if         ( cjIdx.size() > 1 ) {
                for (uint idx = 0; idx < cjIdx.size(); ++idx) {
                    c_jet_4V[idx].SetPt  ( GenJet_pt   -> At(cjIdx.at(idx)) );
                    c_jet_4V[idx].SetEta ( GenJet_eta  -> At(cjIdx.at(idx)) );
                    c_jet_4V[idx].SetPhi ( GenJet_phi  -> At(cjIdx.at(idx)) );
                    c_jet_4V[idx].SetM   ( GenJet_mass -> At(cjIdx.at(idx)) );

                    if        ( GenJet_pt -> At(cjIdx.at(idx)) > hst_pt ) { 
                        hst_pt    = GenJet_pt -> At(cjIdx.at(idx)); 
                        hst_c_idx = idx; 
                    } else if ( GenJet_pt -> At(cjIdx.at(idx)) > shst_pt ) {
                        shst_pt    = GenJet_pt -> At(cjIdx.at(idx)); 
                        shst_c_idx = idx; 
                    }
                }
            } else {
                c_jet_4V->SetPt  ( GenJet_pt   -> At(cjIdx.at(0)) );
                c_jet_4V->SetEta ( GenJet_eta  -> At(cjIdx.at(0)) );
                c_jet_4V->SetPhi ( GenJet_phi  -> At(cjIdx.at(0)) );
                c_jet_4V->SetM   ( GenJet_mass -> At(cjIdx.at(0)) );

                hst_pt    = GenJet_pt -> At(cjIdx.at(0)); 
                hst_c_idx = 0; 
            }
        
            if ( cjIdx.size() > 1 ) {
                // Fill leading c pt 
                //std::cout << " c-jet pt = " << c_jet_4V[hst_c_idx].Pt() << " eta = " << c_jet_4V[hst_c_idx].Eta() << std::endl;
                H1("hst_CJ_pt")         -> Fill( c_jet_4V[hst_c_idx].Pt(),   genWeight          );
                H1("hst_CJ_pt_5_5")     -> Fill( c_jet_4V[hst_c_idx].Pt(),   varWeight -> At(0) *genWeight );
                H1("hst_CJ_pt_5_1")     -> Fill( c_jet_4V[hst_c_idx].Pt(),   varWeight -> At(1) *genWeight );
                H1("hst_CJ_pt_1_5")     -> Fill( c_jet_4V[hst_c_idx].Pt(),   varWeight -> At(3) *genWeight );
                H1("hst_CJ_pt_1_2")     -> Fill( c_jet_4V[hst_c_idx].Pt(),   varWeight -> At(5) *genWeight );
                H1("hst_CJ_pt_2_1")     -> Fill( c_jet_4V[hst_c_idx].Pt(),   varWeight -> At(7) *genWeight );
                H1("hst_CJ_pt_2_2")     -> Fill( c_jet_4V[hst_c_idx].Pt(),   varWeight -> At(8) *genWeight );
                // Fill subleading c pt 
                H1("shst_CJ_pt")        -> Fill( c_jet_4V[shst_c_idx].Pt(),  genWeight          );
                H1("shst_CJ_pt_5_5")    -> Fill( c_jet_4V[shst_c_idx].Pt(),  varWeight -> At(0) *genWeight );
                H1("shst_CJ_pt_5_1")    -> Fill( c_jet_4V[shst_c_idx].Pt(),  varWeight -> At(1) *genWeight );
                H1("shst_CJ_pt_1_5")    -> Fill( c_jet_4V[shst_c_idx].Pt(),  varWeight -> At(3) *genWeight );
                H1("shst_CJ_pt_1_2")    -> Fill( c_jet_4V[shst_c_idx].Pt(),  varWeight -> At(5) *genWeight );
                H1("shst_CJ_pt_2_1")    -> Fill( c_jet_4V[shst_c_idx].Pt(),  varWeight -> At(7) *genWeight );
                H1("shst_CJ_pt_2_2")    -> Fill( c_jet_4V[shst_c_idx].Pt(),  varWeight -> At(8) *genWeight );
                // Fill leading c eta
                H1("hst_CJ_eta")        -> Fill( c_jet_4V[hst_c_idx].Eta(),   genWeight          );
                H1("hst_CJ_eta_5_5")    -> Fill( c_jet_4V[hst_c_idx].Eta(),   varWeight -> At(0) *genWeight);
                H1("hst_CJ_eta_5_1")    -> Fill( c_jet_4V[hst_c_idx].Eta(),   varWeight -> At(1) *genWeight);
                H1("hst_CJ_eta_1_5")    -> Fill( c_jet_4V[hst_c_idx].Eta(),   varWeight -> At(3) *genWeight);
                H1("hst_CJ_eta_1_2")    -> Fill( c_jet_4V[hst_c_idx].Eta(),   varWeight -> At(5) *genWeight);
                H1("hst_CJ_eta_2_1")    -> Fill( c_jet_4V[hst_c_idx].Eta(),   varWeight -> At(7) *genWeight);
                H1("hst_CJ_eta_2_2")    -> Fill( c_jet_4V[hst_c_idx].Eta(),   varWeight -> At(8) *genWeight);
                // Fill subleading c eta
                H1("shst_CJ_eta")       -> Fill( c_jet_4V[shst_c_idx].Eta(),  genWeight          );
                H1("shst_CJ_eta_5_5")   -> Fill( c_jet_4V[shst_c_idx].Eta(),  varWeight -> At(0) *genWeight);
                H1("shst_CJ_eta_5_1")   -> Fill( c_jet_4V[shst_c_idx].Eta(),  varWeight -> At(1) *genWeight);
                H1("shst_CJ_eta_1_5")   -> Fill( c_jet_4V[shst_c_idx].Eta(),  varWeight -> At(3) *genWeight);
                H1("shst_CJ_eta_1_2")   -> Fill( c_jet_4V[shst_c_idx].Eta(),  varWeight -> At(5) *genWeight);
                H1("shst_CJ_eta_2_1")   -> Fill( c_jet_4V[shst_c_idx].Eta(),  varWeight -> At(7) *genWeight);
                H1("shst_CJ_eta_2_2")   -> Fill( c_jet_4V[shst_c_idx].Eta(),  varWeight -> At(8) *genWeight);
                // Fill leading H+c pt and eta
                H1("H_c_pt")      -> Fill( photon_4V[2].Pt(),  genWeight          );
                H1("H_c_pt_5_5")  -> Fill( photon_4V[2].Pt(),  varWeight -> At(0) *genWeight);
                H1("H_c_pt_5_1")  -> Fill( photon_4V[2].Pt(),  varWeight -> At(1) *genWeight);
                H1("H_c_pt_1_5")  -> Fill( photon_4V[2].Pt(),  varWeight -> At(3) *genWeight);
                H1("H_c_pt_1_2")  -> Fill( photon_4V[2].Pt(),  varWeight -> At(5) *genWeight);
                H1("H_c_pt_2_1")  -> Fill( photon_4V[2].Pt(),  varWeight -> At(7) *genWeight);
                H1("H_c_pt_2_2")  -> Fill( photon_4V[2].Pt(),  varWeight -> At(8) *genWeight);

                H1("H_c_eta")     -> Fill( photon_4V[2].Eta(), genWeight          );
                H1("H_c_eta_5_5") -> Fill( photon_4V[2].Eta(), varWeight -> At(0) *genWeight);
                H1("H_c_eta_5_1") -> Fill( photon_4V[2].Eta(), varWeight -> At(1) *genWeight);
                H1("H_c_eta_1_5") -> Fill( photon_4V[2].Eta(), varWeight -> At(3) *genWeight);
                H1("H_c_eta_1_2") -> Fill( photon_4V[2].Eta(), varWeight -> At(5) *genWeight);
                H1("H_c_eta_2_1") -> Fill( photon_4V[2].Eta(), varWeight -> At(7) *genWeight);
                H1("H_c_eta_2_2") -> Fill( photon_4V[2].Eta(), varWeight -> At(8) *genWeight);

                // pdf variations
                if ( nLHEPdfWeight <= 100 ){
                    for (UInt_t i = 0; i < nLHEPdfWeight; i++){
                        std::string str = "hst_CJ_pt_pdf_";
                        str += std::to_string(i);
                        H1(str) -> Fill( c_jet_4V[hst_c_idx].Pt(),   varPdfWeight -> At(i) * genWeight );
                        str = "shst_CJ_pt_pdf_";
                        str += std::to_string(i);
                        H1(str) -> Fill( c_jet_4V[shst_c_idx].Pt(),  varPdfWeight -> At(i) * genWeight );
                        str = "hst_CJ_eta_pdf_";
                        str += std::to_string(i);
                        H1(str) -> Fill( c_jet_4V[hst_c_idx].Eta(),  varPdfWeight -> At(i) * genWeight );
                        str = "shst_CJ_eta_pdf_";
                        str += std::to_string(i);
                        H1(str) -> Fill( c_jet_4V[shst_c_idx].Eta(), varPdfWeight -> At(i) * genWeight );
                        str = "H_c_pt_pdf_";
                        str += std::to_string(i);
                        H1(str) -> Fill( photon_4V[2].Pt(),          varPdfWeight -> At(i) * genWeight );
                        str = "H_c_eta_pdf_";
                        str += std::to_string(i);
                        H1(str) -> Fill( photon_4V[2].Eta(),         varPdfWeight -> At(i) * genWeight );
                    }
                }

            } else if ( cjIdx.size() > 0 ) {
                // Fill leading c pt 
                H1("hst_CJ_pt")         -> Fill( c_jet_4V[0].Pt(),   genWeight          );
                H1("hst_CJ_pt_5_5")     -> Fill( c_jet_4V[0].Pt(),   varWeight -> At(0) *genWeight);
                H1("hst_CJ_pt_5_1")     -> Fill( c_jet_4V[0].Pt(),   varWeight -> At(1) *genWeight);
                H1("hst_CJ_pt_1_5")     -> Fill( c_jet_4V[0].Pt(),   varWeight -> At(3) *genWeight);
                H1("hst_CJ_pt_1_2")     -> Fill( c_jet_4V[0].Pt(),   varWeight -> At(5) *genWeight);
                H1("hst_CJ_pt_2_1")     -> Fill( c_jet_4V[0].Pt(),   varWeight -> At(7) *genWeight);
                H1("hst_CJ_pt_2_2")     -> Fill( c_jet_4V[0].Pt(),   varWeight -> At(8) *genWeight);
                // Fill leading c eta
                H1("hst_CJ_eta")        -> Fill( c_jet_4V[0].Eta(),  genWeight          );
                H1("hst_CJ_eta_5_5")    -> Fill( c_jet_4V[0].Eta(),  varWeight -> At(0) *genWeight);
                H1("hst_CJ_eta_5_1")    -> Fill( c_jet_4V[0].Eta(),  varWeight -> At(1) *genWeight);
                H1("hst_CJ_eta_1_5")    -> Fill( c_jet_4V[0].Eta(),  varWeight -> At(3) *genWeight);
                H1("hst_CJ_eta_1_2")    -> Fill( c_jet_4V[0].Eta(),  varWeight -> At(5) *genWeight);
                H1("hst_CJ_eta_2_1")    -> Fill( c_jet_4V[0].Eta(),  varWeight -> At(7) *genWeight);
                H1("hst_CJ_eta_2_2")    -> Fill( c_jet_4V[0].Eta(),  varWeight -> At(8) *genWeight);
                // Fill leading H+c pt and eta
                H1("H_c_pt")      -> Fill( photon_4V[2].Pt(),  genWeight          );
                H1("H_c_pt_5_5")  -> Fill( photon_4V[2].Pt(),  varWeight -> At(0) *genWeight);
                H1("H_c_pt_5_1")  -> Fill( photon_4V[2].Pt(),  varWeight -> At(1) *genWeight);
                H1("H_c_pt_1_5")  -> Fill( photon_4V[2].Pt(),  varWeight -> At(3) *genWeight);
                H1("H_c_pt_1_2")  -> Fill( photon_4V[2].Pt(),  varWeight -> At(5) *genWeight);
                H1("H_c_pt_2_1")  -> Fill( photon_4V[2].Pt(),  varWeight -> At(7) *genWeight);
                H1("H_c_pt_2_2")  -> Fill( photon_4V[2].Pt(),  varWeight -> At(8) *genWeight);

                H1("H_c_eta")     -> Fill( photon_4V[2].Eta(), genWeight          );
                H1("H_c_eta_5_5") -> Fill( photon_4V[2].Eta(), varWeight -> At(0) *genWeight);
                H1("H_c_eta_5_1") -> Fill( photon_4V[2].Eta(), varWeight -> At(1) *genWeight);
                H1("H_c_eta_1_5") -> Fill( photon_4V[2].Eta(), varWeight -> At(3) *genWeight);
                H1("H_c_eta_1_2") -> Fill( photon_4V[2].Eta(), varWeight -> At(5) *genWeight);
                H1("H_c_eta_2_1") -> Fill( photon_4V[2].Eta(), varWeight -> At(7) *genWeight);
                H1("H_c_eta_2_2") -> Fill( photon_4V[2].Eta(), varWeight -> At(8) *genWeight);

                // pdf variations
                if ( nLHEPdfWeight <= 100 ){
                    for (UInt_t i = 0; i < nLHEPdfWeight; i++){
                        std::string str = "hst_CJ_pt_pdf_";
                        str += std::to_string(i);
                        H1(str) -> Fill( c_jet_4V[hst_c_idx].Pt(),   varPdfWeight -> At(i) * genWeight );
                        str = "hst_CJ_eta_pdf_";
                        str += std::to_string(i);
                        H1(str) -> Fill( c_jet_4V[hst_c_idx].Eta(),  varPdfWeight -> At(i) * genWeight );
                        str = "H_c_pt_pdf_";
                        str += std::to_string(i);
                        H1(str) -> Fill( photon_4V[2].Pt(),          varPdfWeight -> At(i) * genWeight );
                        str = "H_c_eta_pdf_";
                        str += std::to_string(i);
                        H1(str) -> Fill( photon_4V[2].Eta(),         varPdfWeight -> At(i) * genWeight );
                    }
                }
            }   
        }

        H1("nCj")        -> Fill( cjIdx.size(),  genWeight          );
        H1("nCj_5_5")    -> Fill( cjIdx.size(),  varWeight -> At(0) *genWeight);
        H1("nCj_5_1")    -> Fill( cjIdx.size(),  varWeight -> At(1) *genWeight);
        H1("nCj_1_5")    -> Fill( cjIdx.size(),  varWeight -> At(3) *genWeight);
        H1("nCj_1_2")    -> Fill( cjIdx.size(),  varWeight -> At(5) *genWeight);
        H1("nCj_2_1")    -> Fill( cjIdx.size(),  varWeight -> At(7) *genWeight);
        H1("nCj_2_2")    -> Fill( cjIdx.size(),  varWeight -> At(8) *genWeight);

        H1("nGENj")      -> Fill( nGenJet,  genWeight          );
        H1("nGENj_5_5")  -> Fill( nGenJet,  varWeight -> At(0) *genWeight);
        H1("nGENj_5_1")  -> Fill( nGenJet,  varWeight -> At(1) *genWeight);
        H1("nGENj_1_5")  -> Fill( nGenJet,  varWeight -> At(3) *genWeight);
        H1("nGENj_1_2")  -> Fill( nGenJet,  varWeight -> At(5) *genWeight);
        H1("nGENj_2_1")  -> Fill( nGenJet,  varWeight -> At(7) *genWeight);
        H1("nGENj_2_2")  -> Fill( nGenJet,  varWeight -> At(8) *genWeight);

        // pdf variations
        if ( nLHEPdfWeight <= 100 ){
            for (UInt_t i = 0; i < nLHEPdfWeight; i++){
                std::string str = "nCj_pdf_";
                str += std::to_string(i);
                H1(str) -> Fill( cjIdx.size(),   varPdfWeight -> At(i) * genWeight );
                str = "nGENj_pdf_";
                str += std::to_string(i);
                H1(str) -> Fill( nGenJet,       varPdfWeight -> At(i) * genWeight );
            }
        }
        
    }  
    phIdx.clear();
    cjIdx.clear();
}


