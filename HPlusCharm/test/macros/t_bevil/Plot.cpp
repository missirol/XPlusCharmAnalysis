// c++ -o  Plot Plot.cpp `root-config --cflags --glibs`
//
//
#include<iostream>
#include<fstream>
#include<cstring>
#include<math.h>
#include<cmath>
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

using namespace std;

int main(int argc, char ** argv){

    TApplication * App = new TApplication ("grafica", 0, NULL);
    gStyle->SetOptStat(0);

    int i; 
    int r    = 1;
    int plot = 1;
    Float_t bincont = 0;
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


    //Scale muR variations

    TH1F * h_0p5 = new TH1F ("nAOD0p5", "nAOD0p5", 250, 0.55, 2);
    TH1F * h_2p0 = new TH1F ("nAOD2p0", "nAOD2p0", 250, 0.55, 2);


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

    h_GENjets->SetLineColor(kRed);
    h_GENjets->SetFillColorAlpha(kRed, 0.3);

    TH1F * h_Cjets = new TH1F ("nCj", "nCj", 20, 0., 20);
    h_Cjets -> SetTitle("number of charmed jets");
    h_Cjets -> GetXaxis() -> SetTitle("n jets");
    h_Cjets -> GetYaxis() -> SetTitle("counts");

    h_Cjets->SetLineColor(kPink);
    h_Cjets->SetFillColorAlpha(kPink, 0.3);
    //
    // hardest cjet
    TH1F * h_hst_PtCJ = new TH1F ("hstPtCJ", "hstPtCJ", 400, 0., 200);
    h_hst_PtCJ -> SetTitle("P_t of hardes tcharmed GEN jet");
    h_hst_PtCJ -> GetXaxis() -> SetTitle("P_t [GeV]");
    h_hst_PtCJ -> GetYaxis() -> SetTitle("counts");

    h_hst_PtCJ->SetLineColor(kRed);
    h_hst_PtCJ->SetFillColorAlpha(kRed, 0.3);

    TH1F * h_hst_CJ_eta = new TH1F ("hstetaCJ", "hstetaCJ", 140, -7, 7);
    h_hst_CJ_eta -> SetTitle("eta of hardest charmed GEN jet");
    h_hst_CJ_eta -> GetXaxis() -> SetTitle("eta");
    h_hst_CJ_eta -> GetYaxis() -> SetTitle("counts");

    h_hst_CJ_eta->SetLineColor(kRed);
    h_hst_CJ_eta->SetFillColorAlpha(kRed, 0.3);
    //
    // second hardest cjet
    TH1F * h_shst_PtCJ = new TH1F ("shstPtCJ", "shstPtCJ", 400, 0., 200);
    h_shst_PtCJ -> SetTitle("P_t of second hardest charmed GEN jet");
    h_shst_PtCJ -> GetXaxis() -> SetTitle("P_t [GeV]");
    h_shst_PtCJ -> GetYaxis() -> SetTitle("counts");

    h_shst_PtCJ->SetFillColorAlpha(kRed, 0.3);
    h_shst_PtCJ->SetLineColor(kRed);

    TH1F * h_shst_CJ_eta = new TH1F ("shstetaCJ", "shetaCJ", 140, -7, 7);
    h_shst_CJ_eta -> SetTitle("eta of second hardest charmed GEN jet");
    h_shst_CJ_eta -> GetXaxis() -> SetTitle("eta");
    h_shst_CJ_eta -> GetYaxis() -> SetTitle("counts");

    h_shst_CJ_eta->SetLineColor(kRed);
    h_shst_CJ_eta->SetFillColorAlpha(kRed, 0.3);
    // higgs
    //
    TH1F * h_H_pt = new TH1F ("PtH", "PtH", 400, 0., 200);
    h_H_pt -> SetTitle("Higgs P_t");
    h_H_pt -> GetXaxis() -> SetTitle("P_t [GeV]");
    h_H_pt -> GetYaxis() -> SetTitle("counts");

    h_H_pt->SetLineColor(kRed);
    h_H_pt->SetFillColorAlpha(kRed, 0.3);

    TH1F * h_H_eta = new TH1F ("etaH", "etaH", 140, -7, 7);
    h_H_eta -> SetTitle("Higgs eta");
    h_H_eta -> GetXaxis() -> SetTitle("eta");
    h_H_eta -> GetYaxis() -> SetTitle("counts");

    h_H_eta->SetLineColor(kRed);
    h_H_eta->SetFillColorAlpha(kRed, 0.3);

    // higgs as diphoton

    TH1F * h_H_gg_pt = new TH1F ("PtHgg", "PtHgg", 400, 0., 200);
    h_H_gg_pt -> SetTitle("Higgs P_t_gg");
    h_H_gg_pt -> GetXaxis() -> SetTitle("P_t []");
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

    h_H_c_pt -> SetLineColor(kRed);
    

    TH1F * h_H_c_eta = new TH1F ("etaHc", "etaHc", 140, -7, 7);
    h_H_c_eta -> SetTitle("Higgs eta with at least 1 c-jet");
    h_H_c_eta -> GetXaxis() -> SetTitle("eta");
    h_H_c_eta -> GetYaxis() -> SetTitle("counts");

    h_H_c_eta -> SetLineColor(kRed);





    //***************************************************+//
    //**************** read histgrams txt ***************+//
    //***************************************************+//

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
            for (int i = 0; ifile_nGenJets.eof() != 1; i = i){
                ifile_nGenJets >> i;
                ifile_nGenJets >> bincont;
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

    h_H_eta->Rebin(2);
    h_H_pt->Rebin(2);
    h_shst_CJ_eta->Rebin(2);
    h_shst_PtCJ->Rebin(2);
    h_hst_CJ_eta->Rebin(2);
    h_hst_PtCJ->Rebin(2);


    if (plot == 1){
        TCanvas * c0 = new TCanvas();
        c0->Divide(2);
        c0->cd(1);
        gPad->SetLogy();
        h_H_eta->Draw("h");
        c0->cd(2);
        gPad->SetLogy();
        h_H_pt->Draw();

        TCanvas * c1 = new TCanvas();
        c1->Divide(2,2);
        c1->cd(1);
        gPad->SetLogy();
        h_H_c_eta->Draw("h");
        c1->cd(2);
        gPad->SetLogy();
        h_H_c_pt->Draw();
        c1->cd(3);
        gPad->SetLogy();
        h_H_gg_eta->Draw("h");
        c1->cd(4);
        gPad->SetLogy();
        h_H_gg_pt->Draw();

        TCanvas * c2 = new TCanvas();
        c2->Divide(2, 2);
        c2->cd(1);
        gPad->SetLogy();
        h_hst_PtCJ->Draw();
        c2->cd(3);
        gPad->SetLogy();
        h_hst_CJ_eta->Draw();
        c2->cd(2);
        gPad->SetLogy();
        h_shst_PtCJ->Draw();
        c2->cd(4);
        gPad->SetLogy();
        h_shst_CJ_eta->Draw();

        TCanvas * c3 = new TCanvas();
        c3->Divide(2);
        c3->cd(1);
        h_GENjets->Draw();
        c3->cd(2);
        h_Cjets->Draw();
        

        App->Run();
    }
    return 0;
}
