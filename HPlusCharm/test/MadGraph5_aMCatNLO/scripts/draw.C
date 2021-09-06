{
  gROOT->SetBatch(); 

  double const lumi(3000000.);

  TPaveText lumiLabel(0.5, 0.91, 0.75, 0.99, "NDC");
  lumiLabel.SetTextSize(0.045);
  lumiLabel.SetTextFont(42);
  lumiLabel.SetFillColor(0);
  lumiLabel.AddText("137 fb^{-1} (13 TeV)");

  gStyle->SetPadTopMargin(0.10);
  gStyle->SetPadBottomMargin(0.12);
  gStyle->SetPadLeftMargin(0.12);
  gStyle->SetPadRightMargin(0.05);

//  gStyle->SetTitleXOffset(1.8);
//  gStyle->SetTitleYOffset(1.3);
//  gStyle->SetTitleXSize(0.5);
//  gStyle->SetTitleYSize(0.5);

  TFile* fileT = TFile::Open("histos_HPlusCharm-GEN.root");
  TH1D* hT_wgt_weight = (TH1D*) fileT->Get("wgt_weight");
  TH1D* hT_wgt_originalXWGTUP = (TH1D*) fileT->Get("wgt_originalXWGTUP");
  double const hT_norm(hT_wgt_originalXWGTUP->GetMean() * hT_wgt_originalXWGTUP->GetEntries() / hT_wgt_weight->Integral(0, -1) * lumi);

  TFile* file0 = TFile::Open("histos_HPlusCharm-GEN_YC0.root");
  TH1D* h0_wgt_weight = (TH1D*) file0->Get("wgt_weight");
  TH1D* h0_wgt_originalXWGTUP = (TH1D*) file0->Get("wgt_originalXWGTUP");
  double const h0_norm(h0_wgt_originalXWGTUP->GetMean() * h0_wgt_originalXWGTUP->GetEntries() / h0_wgt_weight->Integral(0, -1) * lumi);

  TFile* file1 = TFile::Open("histos_HPlusCharm-GEN_YC1.root");
  TH1D* h1_wgt_weight = (TH1D*) file1->Get("wgt_weight");
  TH1D* h1_wgt_originalXWGTUP = (TH1D*) file1->Get("wgt_originalXWGTUP");
  double const h1_norm(h1_wgt_originalXWGTUP->GetMean() * h1_wgt_originalXWGTUP->GetEntries() / h1_wgt_weight->Integral(0, -1) * lumi);

  TFile* file2 = TFile::Open("histos_HPlusCharm-GEN_YC2.root");
  TH1D* h2_wgt_weight = (TH1D*) file2->Get("wgt_weight");
  TH1D* h2_wgt_originalXWGTUP = (TH1D*) file2->Get("wgt_originalXWGTUP");
  double const h2_norm(h2_wgt_originalXWGTUP->GetMean() * h2_wgt_originalXWGTUP->GetEntries() / h2_wgt_weight->Integral(0, -1) * lumi);

  for(std::string const& var : {
    "h125_isHardProcess_pt",
    "h125_isLastCopy_pt",
    "charm_isHardProcess_pt",
    "charm_isLastCopy_pt",
  }){
    {
      TCanvas c1("c1", "c1", 1400, 1000);
      c1.cd();

      TH1D* hT_YC0 = (TH1D*) fileT->Get(("YC0/"+var).c_str());
      hT_YC0->Scale(std::abs(hT_norm));
      hT_YC0->SetLineColor(1);
      hT_YC0->SetLineWidth(2);
      hT_YC0->Draw("hist,e0");
  
      TH1D* h0_Nom = (TH1D*) file0->Get(("Nom/"+var).c_str());
      h0_Nom->Scale(std::abs(h0_norm));
      h0_Nom->SetLineColor(921);
      h0_Nom->SetLineWidth(2);
      h0_Nom->Draw("hist,e0,same");
  
      hT_YC0->GetXaxis()->SetTitle(hT_YC0->GetTitle());
      hT_YC0->GetYaxis()->SetTitle("Events");
      hT_YC0->SetTitle("");
      hT_YC0->GetXaxis()->SetTitleSize(0.05);
      hT_YC0->GetYaxis()->SetTitleSize(0.05);
      hT_YC0->GetXaxis()->SetTitleOffset(1.);
      hT_YC0->GetYaxis()->SetTitleOffset(1.2);

      lumiLabel.Draw("same");
      c1.SaveAs(("YC0_"+var+".png").c_str());
    }
  
    {
      TCanvas c1("c1", "c1", 1400, 1000);
      c1.cd();
  
      TH1D* hT_YC1 = (TH1D*) fileT->Get(("YC1/"+var).c_str());
      hT_YC1->Scale(std::abs(hT_norm));
      hT_YC1->SetLineColor(1);
      hT_YC1->SetLineWidth(2);
      hT_YC1->Draw("hist,e0");
  
      TH1D* h1_Nom = (TH1D*) file1->Get(("Nom/"+var).c_str());
      h1_Nom->Scale(std::abs(h1_norm));
      h1_Nom->SetLineColor(4);
      h1_Nom->SetLineWidth(2);
      h1_Nom->Draw("hist,e0,same");
  
      hT_YC1->GetXaxis()->SetTitle(hT_YC1->GetTitle());
      hT_YC1->GetYaxis()->SetTitle("Events");
      hT_YC1->SetTitle("");

      lumiLabel.Draw("same");
      c1.SaveAs(("YC1_"+var+".png").c_str());
    }
  
    {
      TCanvas c1("c1", "c1", 1400, 1000);
      c1.cd();
  
      TH1D* hT_YC2 = (TH1D*) fileT->Get(("YC2/"+var).c_str());
      hT_YC2->Scale(std::abs(hT_norm));
      hT_YC2->SetLineColor(1);
      hT_YC2->SetLineWidth(2);
      hT_YC2->Draw("hist,e0");
  
      TH1D* h2_Nom = (TH1D*) file2->Get(("Nom/"+var).c_str());
      h2_Nom->Scale(std::abs(h2_norm));
      h2_Nom->SetLineColor(2);
      h2_Nom->SetLineWidth(2);
      h2_Nom->Draw("hist,e0,same");
  
      hT_YC2->GetXaxis()->SetTitle(hT_YC2->GetTitle());
      hT_YC2->GetYaxis()->SetTitle("Events");
      hT_YC2->SetTitle("");

      lumiLabel.Draw("same");
      c1.SaveAs(("YC2_"+var+".png").c_str());
    }
  }
}
