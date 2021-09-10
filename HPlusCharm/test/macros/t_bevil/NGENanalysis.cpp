// c++ -o  NGENanalysis NGENanalysis.cpp `root-config --cflags --glibs`
//
//
#include<iostream>
#include<fstream>
#include<cstring>
#include<math.h>
#include<cmath>
#include <vector>

#include<TMath.h>
#include<TCanvas.h>
#include<TGraph.h>
#include<TH2.h>
#include<TF1.h>
#include<TF2.h>
#include<TApplication.h>
#include<TGraph2D.h>
#include<TGraph2DErrors.h>
#include<TMultiGraph.h>
#include<TLegend.h>
#include<TTree.h>
#include<TFile.h>
#include<TLatex.h>
#include<TMarker.h>
#include<TExec.h>
#include<TSystem.h>
#include<TTimer.h>
#include<TRint.h>
#include<TStyle.h>

#include <Math/Vector4D.h>
#include <Math/GenVector/VectorUtil.h>

using namespace std;

#define ARGS "hi:r:p:"

void Help() {
    cout << endl;
    cout << "Necessary parameters are marked with an *" << endl;
    cout << endl;
    cout << " * -i File   :   Input filename" << endl;
    cout << "   -h        :   This help" << endl;
    cout << "   -p        :   Plot histograms [1 = yes, smt else = no, default 0]" << endl;
    cout << "   -r        :   Read input txt for recursive filling of histograms [1 = yes, smt else = no, default 1]" << endl;
    exit(0);
}

int main(int argc, char ** argv){

    TApplication * App = new TApplication ("grafica", 0, NULL);
    //      TTimer  * timer = new TTimer("gSystem->ProcessEvents();", 50, kFALSE);
    gStyle->SetOptStat(0);

    int i;
    int r    = 1;
    int plot = 0;
    string filename   = "";
    string f_h_eta    = "txt/h_eta.txt";
    string f_h_pt     = "txt/h_pt.txt";
    string f_h_eta_gg = "txt/h_eta_gg.txt";
    string f_h_pt_gg  = "txt/h_pt_gg.txt";
    string f_h_eta_c  = "txt/h_eta_c.txt";
    string f_h_pt_c   = "txt/h_pt_c.txt";
    string f_hcj_eta  = "txt/hcj_eta.txt";
    string f_shcj_eta = "txt/shcj_eta.txt";
    string f_hcj_pt   = "txt/hcj_pt.txt";
    string f_shcj_pt  = "txt/shcj_pt.txt";
    string f_nGenJets = "txt/nGenJets.txt";
    string f_nCJets   = "txt/nCJets.txt";
 
	// Read command line options
	short int c;
	while( (c = getopt(argc, argv, ARGS) ) != -1 ) {
		switch(c) {
			case 'i' : filename     = optarg            ; break; // Input file
			case 'h' : Help();
            case 'p' : plot         = atoi(optarg)      ; break; // plot option
            case 'r' : r            = atoi(optarg)      ; break; // read option
			default  : Help();
	                }
	}	

    TFile * tree_file = new TFile (filename.c_str());               //Apro il TTree 

    TTree * tree                = 0;

    tree             = (TTree*)tree_file->Get("Events");

    // tree linking variables (not elegant maybe to change)
    UInt_t  nLHEPart;
    UInt_t  nGenIsolatedPhoton;
    UInt_t  nGenJet;
    UInt_t  nGenPart;
    

    UChar_t charm = 4;
    UChar_t GenJet_hadronFlavour[20];

    Int_t nCJets;
    Int_t GenPart_pdgId[200000];
    Int_t GenPart_status[200000];
    Int_t GenPart_statusFlags[200000];
    Int_t GenJet_partonFlavour[200000];
    Int_t GenPart_genPartIdxMother[200000];

    Float_t wgts[8];
    Float_t pdf[100];
    Float_t Part_pt[20];
    Float_t Part_status[20];
    Float_t Part_pdgId[20];
    Float_t Part_incomingpz[20];
    Float_t Part_mass[20];
    Float_t Part_eta[20];
    Float_t Part_phi[20];
    Float_t GenIsolatedPhoton_pt[20];
    Float_t GenJet_pt[20];
    Float_t GenJet_eta[20];
    Float_t GenJet_phi[20];
    Float_t GenJet_mass[20];
    Float_t GenPart_pt[200000];
    Float_t GenPart_phi[200000];
    Float_t GenPart_eta[200000];
    Float_t GenPart_mass[200000];
    Float_t GenIsolatedPhoton_mass[20];
    Float_t GenIsolatedPhoton_phi[20];
    Float_t GenIsolatedPhoton_eta[20];
    
    // Utility variables to read and find hardest values for c-jets
    Float_t Generator_weight;
    Float_t bincont  = 0;
    Float_t hst_c_pt   = 0;
    Float_t shst_c_pt  = 0;
    Float_t hst_c_eta  = 0;
    Float_t shst_c_eta = 0;

    bool is_hard     = false;
    bool is_shard    = false;

    Int_t hcj_idx  = 0;
    Int_t shcj_idx = 0;

    // weights vectors (may use only float)
    vector <Float_t> wgts1;
    vector <Float_t> wgts0p5;
    vector <Float_t> wgts2p0;
    vector <Float_t> wgtsf0p5;
    vector <Float_t> wgtsf2p0;
    
    vector <int> sym;

    // 4-vectors for the photon rejection
    ROOT::Math::PtEtaPhiMVector photon_4V[3]; //0,1: photons; 2: diphoton
    ROOT::Math::PtEtaPhiMVector C_Jet_4V; 
    

    //*********************** tree linking ***********************+//

    tree->SetBranchAddress("LHEScaleWeight",           &wgts);
    tree->SetBranchAddress("LHEPdfWeight",             &pdf);
    tree->SetBranchAddress("LHEPart_pt",               &Part_pt);
    tree->SetBranchAddress("nLHEPart",                 &nLHEPart);
    tree->SetBranchAddress("nGenPart",                 &nGenPart);
    tree->SetBranchAddress("LHEPart_eta",              &Part_eta);
    tree->SetBranchAddress("LHEPart_phi",              &Part_phi);
    tree->SetBranchAddress("LHEPart_mass",             &Part_mass);
    tree->SetBranchAddress("LHEPart_incomingpz",       &Part_incomingpz);
    tree->SetBranchAddress("LHEPart_pdgId",            &Part_pdgId);
    tree->SetBranchAddress("LHEPart_status",           &Part_status);
    tree->SetBranchAddress("nGenIsolatedPhoton",       &nGenIsolatedPhoton);
    tree->SetBranchAddress("GenIsolatedPhoton_pt",     &GenIsolatedPhoton_pt);
    tree->SetBranchAddress("GenIsolatedPhoton_eta",    &GenIsolatedPhoton_eta);
    tree->SetBranchAddress("GenIsolatedPhoton_phi",    &GenIsolatedPhoton_phi);
    tree->SetBranchAddress("GenIsolatedPhoton_mass",   &GenIsolatedPhoton_mass);
    tree->SetBranchAddress("nGenJet",                  &nGenJet);
    tree->SetBranchAddress("GenJet_pt",                &GenJet_pt);
    tree->SetBranchAddress("GenJet_eta",               &GenJet_eta);
    tree->SetBranchAddress("GenJet_phi",               &GenJet_phi);
    tree->SetBranchAddress("GenJet_mass",              &GenJet_mass);
    tree->SetBranchAddress("GenJet_partonFlavour",     &GenJet_partonFlavour);
    tree->SetBranchAddress("GenPart_pt",               &GenPart_pt);
    tree->SetBranchAddress("GenPart_phi",              &GenPart_phi);
    tree->SetBranchAddress("GenPart_eta",              &GenPart_eta);
    tree->SetBranchAddress("GenPart_pdgId",            &GenPart_pdgId);
    tree->SetBranchAddress("GenPart_status",           &GenPart_status);
    tree->SetBranchAddress("GenPart_statusFlags",      &GenPart_statusFlags);
    tree->SetBranchAddress("GenPart_genPartIdxMother", &GenPart_genPartIdxMother);
    tree->SetBranchAddress("GenPart_mass",             &GenPart_mass);
    tree->SetBranchAddress("Generator_weight",         &Generator_weight);
    tree->SetBranchAddress("GenJet_hadronFlavour",     &GenJet_hadronFlavour);

    //********************** Histograms **********************+//

    TH1F * h_0p5 = new TH1F ("nAOD0p5", "nAOD0p5", 250, 0.55, 2);
    TH1F * h_2p0 = new TH1F ("nAOD2p0", "nAOD2p0", 250, 0.55, 2);

    //Scale muR variations

    h_0p5 -> SetTitle("weight ratio for nGEN muR");
    h_0p5 -> GetXaxis() -> SetTitle("ratio");
    h_0p5 -> GetYaxis() -> SetTitle("counts");

    h_2p0 -> SetTitle("weight ratio for nGEN muR");
    h_2p0 -> GetXaxis() -> SetTitle("ratio");
    h_2p0 -> GetYaxis() -> SetTitle("counts");

    h_0p5->SetLineColor(kRed);
    h_0p5->SetFillColorAlpha(kRed, 0.3);
    h_2p0->SetLineColor(kBlue);
    h_2p0->SetFillColorAlpha(kBlue, 0.3);

    //Scale muF variations

    TH1F * f_0p5 = new TH1F ("nAOD0p5muF", "nAOD0p5muF", 200, -1, 3);
    TH1F * f_2p0 = new TH1F ("nAOD2p0muF", "nAOD2p0muF", 200, -1, 3);


    f_0p5 -> SetTitle("weight ratio for nGEN muF");
    f_0p5 -> GetXaxis() -> SetTitle("ratio");
    f_0p5 -> GetYaxis() -> SetTitle("counts");

    f_2p0 -> SetTitle("weight ratio for nGEN muF");
    f_2p0 -> GetXaxis() -> SetTitle("ratio");
    f_2p0 -> GetYaxis() -> SetTitle("counts");

    f_0p5->SetLineColor(kGreen);
    f_0p5->SetFillColorAlpha(kGreen, 0.3);
    f_2p0->SetLineColor(kViolet);
    f_2p0->SetFillColorAlpha(kViolet, 0.3);

    //PDF variations
    //

    TH1F * h_pdf = new TH1F ("nAODpdf", "nAODpdf", 100, 0.5, 1.5);
    h_pdf -> SetTitle("weight ratio for nGEN pdf");
    h_pdf -> GetXaxis() -> SetTitle("ratio");
    h_pdf -> GetYaxis() -> SetTitle("counts");

    h_pdf->SetLineColor(kBlack);
    h_pdf->SetFillColorAlpha(kBlack, 0.3);

    //GEN jets
    //
    TH1F * h_GENjets = new TH1F ("nGENj", "nGENj", 20, 0., 20);
    h_GENjets -> SetTitle("number of GEN jets");
    h_GENjets -> GetXaxis() -> SetTitle("n jets");
    h_GENjets -> GetYaxis() -> SetTitle("counts");

    h_GENjets->SetLineColor(kPink);
    h_GENjets->SetFillColorAlpha(kPink, 0.3);

    TH1F * h_Cjets = new TH1F ("nCj", "nCj", 20, 0., 20);
    h_Cjets -> SetTitle("number of charmed jets");
    h_Cjets -> GetXaxis() -> SetTitle("n jets");
    h_Cjets -> GetYaxis() -> SetTitle("counts");

    h_Cjets->SetLineColor(kPink);
    h_Cjets->SetFillColorAlpha(kPink, 0.3);
    //
    // hardest cjet
    TH1F * h_hst_PtCJ = new TH1F ("hstPtCJ", "hstPtCJ", 400, -0., 200);
    h_hst_PtCJ -> SetTitle("P_t of hardestcharmed GEN jets");
    h_hst_PtCJ -> GetXaxis() -> SetTitle("P_t [GeV]");
    h_hst_PtCJ -> GetYaxis() -> SetTitle("counts");

    h_hst_PtCJ->SetLineColor(kPink);
    h_hst_PtCJ->SetFillColorAlpha(kPink, 0.3);

    TH1F * h_hst_CJ_eta = new TH1F ("hstetaCJ", "hstetaCJ", 140, -7, 7);
    h_hst_CJ_eta -> SetTitle("eta of hardest charmed GEN jets");
    h_hst_CJ_eta -> GetXaxis() -> SetTitle("eta");
    h_hst_CJ_eta -> GetYaxis() -> SetTitle("counts");

    h_hst_CJ_eta->SetLineColor(kPink);
    h_hst_CJ_eta->SetFillColorAlpha(kPink, 0.3);
    //
    // second hardest cjet
    TH1F * h_shst_PtCJ = new TH1F ("shstPtCJ", "shstPtCJ", 400, 0., 200);
    h_shst_PtCJ -> SetTitle("P_t of second hardest charmed GEN jets");
    h_shst_PtCJ -> GetXaxis() -> SetTitle("P_t [GeV]");
    h_shst_PtCJ -> GetYaxis() -> SetTitle("counts");

    h_shst_PtCJ->SetFillColorAlpha(kPink, 0.3);
    h_shst_PtCJ->SetLineColor(kPink);

    TH1F * h_shst_CJ_eta = new TH1F ("shstetaCJ", "shetaCJ", 140, -7, 7);
    h_shst_CJ_eta -> SetTitle("eta of second hardest charmed GEN jets");
    h_shst_CJ_eta -> GetXaxis() -> SetTitle("eta");
    h_shst_CJ_eta -> GetYaxis() -> SetTitle("counts");

    h_shst_CJ_eta->SetLineColor(kPink);
    h_shst_CJ_eta->SetFillColorAlpha(kPink, 0.3);
    // higgs
    //
    TH1F * h_H_pt = new TH1F ("PtH", "PtH", 400, 0., 200);
    h_H_pt -> SetTitle("Higgs P_t");
    h_H_pt -> GetXaxis() -> SetTitle("P_t [GeV]");
    h_H_pt -> GetYaxis() -> SetTitle("counts");

    h_H_pt->SetLineColor(kPink);
    h_H_pt->SetFillColorAlpha(kPink, 0.3);

    TH1F * h_H_eta = new TH1F ("etaH", "etaH", 140, -7, 7);
    h_H_eta -> SetTitle("Higgs eta");
    h_H_eta -> GetXaxis() -> SetTitle("eta");
    h_H_eta -> GetYaxis() -> SetTitle("counts");

    h_H_eta->SetLineColor(kPink);
    h_H_eta->SetFillColorAlpha(kPink, 0.3);

    // higgs as diphoton

    TH1F * h_H_gg_pt = new TH1F ("PtHgg", "PtHgg", 400, 0., 200);
    h_H_gg_pt -> SetTitle("Higgs P_t_gg");
    h_H_gg_pt -> GetXaxis() -> SetTitle("P_t [GeV]");
    h_H_gg_pt -> GetYaxis() -> SetTitle("counts");

    h_H_gg_pt -> SetLineColor(kBlue);
    

    TH1F * h_H_gg_eta = new TH1F ("etaHgg", "etaHgg", 140, -7, 7);
    h_H_gg_eta -> SetTitle("Higgs eta gg");
    h_H_gg_eta -> GetXaxis() -> SetTitle("eta");
    h_H_gg_eta -> GetYaxis() -> SetTitle("counts");

    h_H_gg_eta -> SetLineColor(kBlue);

    // higgs with at least 1 c-jet
    TH1F * h_H_c_pt = new TH1F ("PtHc", "PtHc", 400, 0., 200);
    h_H_c_pt -> SetTitle("Higgs P_t with at least 1 c-jet");
    h_H_c_pt -> GetXaxis() -> SetTitle("P_t [GeV]");
    h_H_c_pt -> GetYaxis() -> SetTitle("counts");

    h_H_c_pt -> SetLineColor(kBlue);
    

    TH1F * h_H_c_eta = new TH1F ("etaHc", "etaHc", 140, -7, 7);
    h_H_c_eta -> SetTitle("Higgs eta with at least 1 c-jet");
    h_H_c_eta -> GetXaxis() -> SetTitle("eta");
    h_H_c_eta -> GetYaxis() -> SetTitle("counts");

    h_H_c_eta -> SetLineColor(kBlue);



    //**************** read histgrams txt ***************+//
    if (r == 1){
        cout << "reading" << endl;
        //   higgs
        ifstream ifile_h_pt (f_h_pt);
        if (ifile_h_pt.is_open())
        {
            while (1){
                ifile_h_pt >> i;
                ifile_h_pt >> bincont;
                if (ifile_h_pt.eof()) break;
                h_H_pt -> SetBinContent(i, bincont);
                //cout << i << " " << bincont << " " << h_H_pt->GetBinContent(i) << endl;
            }
            ifile_h_pt.close();
        }
        else cout << "Unable to read " << f_h_pt << " file";

        ifstream ifile_h_eta (f_h_eta);
        if (ifile_h_eta.is_open())
        {
            while (1){
                ifile_h_eta >> i;
                ifile_h_eta >> bincont;
                if (ifile_h_eta.eof()) break;
                h_H_eta -> SetBinContent(i, bincont);
            }
            ifile_h_eta.close();
        }
        else cout << "Unable to read " << f_h_eta << " file";

        //   higg as gg
        ifstream ifile_h_pt_gg (f_h_pt_gg);
        if (ifile_h_pt_gg.is_open())
        {
            while (1){
                ifile_h_pt_gg >> i;
                ifile_h_pt_gg >> bincont;
                if (ifile_h_pt_gg.eof()) break;
                h_H_gg_pt -> SetBinContent(i, bincont);
            }
            ifile_h_pt_gg.close();
        }
        else cout << "Unable to read " << f_h_pt_gg << " file";

        ifstream ifile_h_eta_gg (f_h_eta_gg);
        if (ifile_h_eta_gg.is_open())
        {
            while (1){
                ifile_h_eta_gg >> i;
                ifile_h_eta_gg >> bincont;
                if (ifile_h_eta_gg.eof()) break;
                h_H_gg_eta -> SetBinContent(i, bincont);
            }
            ifile_h_eta_gg.close();
        }
        else cout << "Unable to read " << f_h_eta_gg << " file";

        //   higg with at least 1 c-jet
        ifstream ifile_h_pt_c (f_h_pt_c);
        if (ifile_h_pt_c.is_open())
        {
            while (1){
                ifile_h_pt_c >> i;
                ifile_h_pt_c >> bincont;
                if (ifile_h_pt_c.eof()) break;
                h_H_c_pt -> SetBinContent(i, bincont);
            }
            ifile_h_pt_c.close();
        }
        else cout << "Unable to read " << f_h_pt_c << " file";

        ifstream ifile_h_eta_c (f_h_eta_c);
        if (ifile_h_eta_c.is_open())
        {
            while (1){
                ifile_h_eta_c >> i;
                ifile_h_eta_c >> bincont;
                if (ifile_h_eta_c.eof()) break;
                h_H_c_eta -> SetBinContent(i, bincont);
            }
            ifile_h_eta_c.close();
        }
        else cout << "Unable to read " << f_h_eta_c << " file";

        //   hardest c jet
        ifstream ifile_hcj_pt (f_hcj_pt, ios::in);
        if(!ifile_hcj_pt){cout << "Cannot open file." << endl;}
        if (ifile_hcj_pt.is_open())
        {
            while (1){
                ifile_hcj_pt >> i >> bincont;
                if (ifile_hcj_pt.eof()) break;
                h_hst_PtCJ -> SetBinContent(i, bincont);
            }
            ifile_hcj_pt.close();
        }
        else cout << "Unable to read " << f_hcj_pt << " file";

        ifstream ifile_hcj_eta (f_hcj_eta);
        if (ifile_hcj_eta.is_open())
        {
            while (1){
                ifile_hcj_eta >> i;
                ifile_hcj_eta >> bincont;
                if (ifile_hcj_eta.eof()) break;
                h_hst_CJ_eta -> SetBinContent(i, bincont);
            }
            ifile_hcj_eta.close();
        }
        else cout << "Unable to read " << f_hcj_eta << " file";

        //   second hardest c jet
        ifstream ifile_shcj_pt (f_shcj_pt);
        if (ifile_shcj_pt.is_open())
        {
            while (1){
                ifile_shcj_pt >> i;
                ifile_shcj_pt >> bincont;
                if (ifile_shcj_pt.eof()) break;
                h_shst_PtCJ -> SetBinContent(i, bincont);
            }
            ifile_shcj_pt.close();
        }
        else cout << "Unable to read " << f_shcj_pt << " file";

        ifstream ifile_shcj_eta (f_shcj_eta);
        if (ifile_shcj_eta.is_open())
        {
            while (1){
                ifile_shcj_eta >> i;
                ifile_shcj_eta >> bincont;
                if (ifile_shcj_eta.eof()) break;
                h_shst_CJ_eta -> SetBinContent(i, bincont);
            }
            ifile_shcj_eta.close();
        }
        else cout << "Unable to read " << f_shcj_eta << " file";

        //    n gen jets
        ifstream ifile_nGenJets (f_nGenJets);
        if (ifile_nGenJets.is_open())
        {
            while(1){
                ifile_nGenJets >> i;
                ifile_nGenJets >> bincont;
                if (ifile_nGenJets.eof()) break;
                h_GENjets -> SetBinContent(i, bincont);
            }
            ifile_nGenJets.close();
        }
        else cout << "Unable to read " << f_nGenJets << " file";

        //    n c jets
        ifstream ifile_nCJets (f_nCJets);
        if (ifile_nCJets.is_open())
        {
            while(1){
                ifile_nCJets >> i;
                ifile_nCJets >> bincont;
                if (ifile_nCJets.eof()) break;
                h_Cjets -> SetBinContent(i, bincont);
            }
            ifile_nCJets.close();
        }
        else cout << "Unable to read " << f_nCJets << " file";
    } 
    else { cout << "not reading histo txt" << endl; }
    //****************************************************//


    //***************** event analysis *******************//

    int n               = 0;
    int nEv             = tree->GetEntries();
    cout << "analyzing" << endl;
    while ( n < nEv ) {
        tree->GetEntry(n);
        n++;
        nCJets = 0;
        
        //cout << "ev n = " << n << endl;

        //************ Weights check **************+//
        //
        wgts1.push_back(wgts[4]);
        wgts0p5.push_back(wgts[1]);
        wgts2p0.push_back(wgts[7]);
        wgtsf0p5.push_back(wgts[3]);
        wgtsf2p0.push_back(wgts[5]);

        if (wgts0p5[n-1]/wgts1[n-1] < 1){
                if (wgts2p0[n-1]/wgts1[n-1] < 1){ sym.push_back(n); }
        }
        else {
                if (wgts2p0[n-1]/wgts1[n-1] > 1){ sym.push_back(n); }
        }

        if (wgtsf0p5[n-1]/wgts1[n-1] < 1){
                if (wgtsf2p0[n-1]/wgts1[n-1] < 1){ sym.push_back(n); }
        }
        else {
                if (wgts2p0[n-1]/wgts1[n-1] > 1){ sym.push_back(n); }
        }

        //+************** weights *****************+//
        //cout << "weights" << endl;
        h_0p5->Fill((float)wgts0p5[n-1]/wgts1[n-1]);
        h_2p0->Fill((float)wgts2p0[n-1]/wgts1[n-1]);
        f_0p5->Fill((float)wgtsf0p5[n-1]/wgts1[n-1]);
        f_2p0->Fill((float)wgtsf2p0[n-1]/wgts1[n-1]);

        //cout << "pdf" << endl;
        for (int j = 0; j < 100; j++){
                h_pdf->Fill(pdf[j]/wgts1[n-1]);
        }
        

        
        //***************** jets *****************+//
        h_GENjets->Fill(nGenJet, Generator_weight);

        // find higgs photons and check overlap
        vector <UInt_t> phIdx;
        for (auto i = 0; i < nGenPart; i++){
            if (GenPart_pdgId[i] == 25 && GenPart_status[i] > 20 && GenPart_status[i] < 30){

                    //***************** higgs as gen part ***************++//
                    h_H_pt  -> Fill(GenPart_pt[i], Generator_weight);
                    h_H_eta -> Fill(GenPart_eta[i], Generator_weight);
                }
            //***************** higgs as doble gamma ***************++//
            if (GenPart_pdgId[i] == 22 && GenPart_pdgId[GenPart_genPartIdxMother[i]] == 25){
                phIdx.push_back(i);   
            }
        }

        if (phIdx.size() == 2){

            photon_4V[0].SetPt  ( GenPart_pt[phIdx.at(0)]   );
            photon_4V[0].SetEta ( GenPart_eta[phIdx.at(0)]  );
            photon_4V[0].SetPhi ( GenPart_phi[phIdx.at(0)]  );
            photon_4V[0].SetM   ( GenPart_mass[phIdx.at(0)] );

            photon_4V[1].SetPt  ( GenPart_pt[phIdx.at(1)]   );
            photon_4V[1].SetEta ( GenPart_eta[phIdx.at(1)]  );
            photon_4V[1].SetPhi ( GenPart_phi[phIdx.at(1)]  );
            photon_4V[1].SetM   ( GenPart_mass[phIdx.at(1)] );

            photon_4V[2] = photon_4V[0] + photon_4V[1];

            //***************** higgs as gg ***************++//
            h_H_gg_pt  -> Fill(photon_4V[2].Pt(),  Generator_weight);
            h_H_gg_eta -> Fill(photon_4V[2].Eta(), Generator_weight);

            for (int i = 0; i < nGenJet; i++){
                if ( GenJet_hadronFlavour[i] == charm && GenJet_eta[i] < 2.5 && GenJet_eta[i] > -2.5 ){ 
                    nCJets++;

                    C_Jet_4V.SetPt  ( GenJet_pt[i]   );
                    C_Jet_4V.SetEta ( GenJet_eta[i]  );
                    C_Jet_4V.SetPhi ( GenJet_phi[i]  );
                    C_Jet_4V.SetM   ( GenJet_mass[i] );

                    if ( ROOT::Math::VectorUtil::DeltaR(C_Jet_4V, photon_4V[0]) >= 0.4 && ROOT::Math::VectorUtil::DeltaR(C_Jet_4V, photon_4V[1]) >= 0.4 ){
                        if      ( GenJet_pt[i] >= hst_c_pt ){ 
                            hst_c_pt  = GenJet_pt[i]; 
                            hst_c_eta  = GenJet_eta[i];  
                            is_hard  = true; 
                            hcj_idx  = i; 
                        }
                        else if ( GenJet_pt[i] >= shst_c_pt ){ 
                            shst_c_pt = GenJet_pt[i]; 
                            shst_c_eta = GenJet_eta[i];  
                            is_shard = true; 
                            shcj_idx = i; 
                        }
                    }
                }

            }

            h_Cjets -> Fill(nCJets, Generator_weight);

            if (is_hard == true){
                h_hst_PtCJ   -> Fill(hst_c_pt, Generator_weight);
                h_hst_CJ_eta -> Fill(hst_c_eta, Generator_weight);

                h_H_c_pt  -> Fill(photon_4V[2].Pt(),  Generator_weight);
                h_H_c_eta -> Fill(photon_4V[2].Eta(), Generator_weight);

                is_hard   = false;
                hst_c_eta = 0;
                hst_c_pt  = 0;
                hcj_idx   = 0;
            } 

            if (is_shard == true){
                h_shst_PtCJ   -> Fill(shst_c_pt, Generator_weight);
                h_shst_CJ_eta -> Fill(shst_c_eta, Generator_weight);
                is_shard   = false;
                shst_c_pt  = 0;
                shst_c_eta = 0;
                shcj_idx   = 0;
            } 

        }

    }

    cout << "n of non sym ev = " << sym.size() << endl;


    //************** out histos ***************+//

    //   higgs
    ofstream file_h_pt (f_h_pt);
    if (file_h_pt.is_open())
    {
        for (int i = 0; i < h_H_pt -> GetNbinsX(); i++){
            file_h_pt << i << "  " << h_H_pt -> GetBinContent(i) << "\n";
        }
        file_h_pt.close();
    }
    else cout << "Unable to open " << f_h_pt << " file" << endl;

    ofstream file_h_eta (f_h_eta);
    if (file_h_eta.is_open())
    {
        for (int i = 0; i < h_H_eta -> GetNbinsX(); i++){
            file_h_eta << i << "  " << h_H_eta -> GetBinContent(i) << "\n";
        }
        file_h_eta.close();
    }
    else cout << "Unable to open " << f_h_eta << " file" << endl;

    //   higgs as gg
    ofstream file_h_pt_gg (f_h_pt_gg);
    if (file_h_pt_gg.is_open())
    {
        for (int i = 0; i < h_H_gg_pt -> GetNbinsX(); i++){
            file_h_pt_gg << i << "  " << h_H_gg_pt -> GetBinContent(i) << "\n";
        }
        file_h_pt_gg.close();
    }
    else cout << "Unable to open " << f_h_pt_gg << " file" << endl;

    ofstream file_h_eta_gg (f_h_eta_gg);
    if (file_h_eta_gg.is_open())
    {
        for (int i = 0; i < h_H_gg_eta -> GetNbinsX(); i++){
            file_h_eta_gg << i << "  " << h_H_gg_eta -> GetBinContent(i) << "\n";
        }
        file_h_eta_gg.close();
    }
    else cout << "Unable to open " << f_h_eta_gg << " file" << endl;

    //   higgs with al 1 c
    ofstream file_h_pt_c (f_h_pt_c);
    if (file_h_pt_c.is_open())
    {
        for (int i = 0; i < h_H_c_pt -> GetNbinsX(); i++){
            file_h_pt_c << i << "  " << h_H_c_pt -> GetBinContent(i) << "\n";
        }
        file_h_pt_c.close();
    }
    else cout << "Unable to open " << f_h_pt_c << " file" << endl;

    ofstream file_h_eta_c (f_h_eta_c);
    if (file_h_eta_c.is_open())
    {
        for (int i = 0; i < h_H_c_eta -> GetNbinsX(); i++){
            file_h_eta_c << i << "  " << h_H_c_eta -> GetBinContent(i) << "\n";
        }
        file_h_eta_c.close();
    }
    else cout << "Unable to open " << f_h_eta_c << " file" << endl;

    //   hardest c jet
    ofstream file_hcj_pt (f_hcj_pt);
    if (file_hcj_pt.is_open())
    {
        for (int i = 0; i < h_hst_PtCJ -> GetNbinsX(); i++){
            file_hcj_pt << i << "  " << h_hst_PtCJ -> GetBinContent(i) << "\n";
        }
        file_hcj_pt.close();
    }
    else cout << "Unable to open " << f_hcj_pt << " file" << endl;

    ofstream file_hcj_eta (f_hcj_eta);
    if (file_hcj_eta.is_open())
    {
        for (int i = 0; i < h_hst_CJ_eta -> GetNbinsX(); i++){
            file_hcj_eta << i << "  " << h_hst_CJ_eta -> GetBinContent(i) << "\n";
        }
        file_hcj_eta.close();
    }
    else cout << "Unable to open " << f_hcj_eta << " file" << endl;

    //   second hardest c jet
    ofstream file_shcj_pt (f_shcj_pt);
    if (file_shcj_pt.is_open())
    {
        for (int i = 0; i < h_shst_PtCJ -> GetNbinsX(); i++){
            file_shcj_pt << i << "  " << h_shst_PtCJ -> GetBinContent(i) << "\n";
        }
        file_shcj_pt.close();
    }
    else cout << "Unable to open " << f_shcj_pt << " file" << endl;

    ofstream file_shcj_eta (f_shcj_eta);
    if (file_shcj_eta.is_open())
    {
        for (int i = 0; i < h_shst_CJ_eta -> GetNbinsX(); i++){
            file_shcj_eta << i << "  " << h_shst_CJ_eta -> GetBinContent(i) << "\n";
        }
        file_shcj_eta.close();
    }
    else cout << "Unable to open " << f_shcj_eta << " file" << endl;

    ofstream file_nGenJets (f_nGenJets);
    if (file_nGenJets.is_open())
    {
        for (int i = 0; i < h_GENjets -> GetNbinsX(); i++){
            file_nGenJets << i << "  " << h_GENjets -> GetBinContent(i) << "\n";
        }
        file_nGenJets.close();
    }
    else cout << "Unable to open " << f_nGenJets << " file" << endl;

    ofstream file_nCJets (f_nCJets);
    if (file_nCJets.is_open())
    {
        for (int i = 0; i < h_Cjets -> GetNbinsX(); i++){
            file_nCJets << i << "  " << h_Cjets -> GetBinContent(i) << "\n";
        }
        file_nCJets.close();
    }
    else cout << "Unable to open " << f_nCJets << " file" << endl;


    if (plot == 1){
        TCanvas * c1 = new TCanvas();
        c1->Divide(3);
        c1->cd(1);
        h_0p5->Draw("");
        h_0p5->GetYaxis()->SetRangeUser(0, 45);
        h_0p5->GetXaxis()->SetRangeUser(0.55, 2);
        //TCanvas * c2 = new TCanvas();
        h_2p0->Draw("same");
        c1->cd(2);
        f_0p5->Draw("same");
        f_2p0->Draw("same");

        c1->cd(3);
        h_pdf->Draw("same");
        h_pdf->GetXaxis()->SetRangeUser(0.7, 1.3);

        TCanvas * c2 = new TCanvas();
        c2->Divide(2, 2);
        c2->cd(1);
        h_hst_PtCJ->Draw();
        c2->cd(2);
        h_hst_CJ_eta->Draw();
        c2->cd(3);
        h_H_pt->Draw();
        c2->cd(4);
        h_H_eta->Draw();

        TCanvas * c3 = new TCanvas();
        h_GENjets->Draw();

        App->Run();
    }
    
    return 0;
}
