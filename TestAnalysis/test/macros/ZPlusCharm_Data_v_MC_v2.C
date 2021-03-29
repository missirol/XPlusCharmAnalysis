std::vector<std::vector<std::string>> Get_file_keys(TFile* f) {
  std::vector<vector<std::string>> vec_output;
  for( TObject* keyAsObj : *f->GetListOfKeys()) { 
    std::vector<string> vec_tmp;
    auto key = dynamic_cast<TKey*>(keyAsObj); 
    vec_tmp.push_back(key->GetName());
    vec_tmp.push_back(key->GetClassName());
    vec_output.push_back(vec_tmp);
  }
  return vec_output;
}





void Jet_mass_histo(TH1D* ptr_histo_Data, TH1D* ptr_histo_MC) {
  TCanvas* c = new TCanvas("c1","c1",1600,900);
  //gStyle->SetOptStat(11111111);
  c->cd();
  ptr_histo_Data->Draw();
  ptr_histo_MC->SetLineColor(kRed);
  ptr_histo_MC->Draw("same");
  c->Update();
  c->Draw();
}




void Print_number_of_entries(std::string file_name,
                             const double scale_factor,
                             TH1D* ptr_histo_Data,
                             TH1D* ptr_histo_MC1,
                             TH1D* ptr_histo_MC2,
                             TH1D* ptr_histo_MC3,
                             TH1D* ptr_histo_MC4,
                             TH1D* ptr_histo_MC5) {

  auto nData_entries = ptr_histo_Data->GetEntries();
  auto nMC1_entries  = ptr_histo_MC1->GetEntries();
  auto nMC2_entries  = ptr_histo_MC2->GetEntries();
  auto nMC3_entries  = ptr_histo_MC3->GetEntries();
  auto nMC4_entries  = ptr_histo_MC4->GetEntries();
  auto nMC5_entries  = ptr_histo_MC5->GetEntries();
  auto sumMC1234 = nMC1_entries + nMC2_entries + nMC3_entries + nMC4_entries;

  std::cout << "----- " << file_name << ": number of entries -----" << std::endl;
  std::cout << "Data:           " << nData_entries            << std::endl;
  std::cout << "MC b:           " << nMC1_entries             << std::endl;
  std::cout << "MC cc:          " << nMC2_entries             << std::endl;
  std::cout << "MC c:           " << nMC3_entries             << std::endl;
  std::cout << "MC light:       " << nMC4_entries             << std::endl;
  std::cout << "MC sum:         " << sumMC1234                << std::endl;
  std::cout << "MC sum*scale:   " << sumMC1234 * scale_factor << std::endl;
  std::cout << "MC b/sum:       " << nMC1_entries / sumMC1234 << std::endl;
  std::cout << "MC cc/sum:      " << nMC2_entries / sumMC1234 << std::endl;
  std::cout << "MC c/sum:       " << nMC3_entries / sumMC1234 << std::endl;
  std::cout << "MC light/sum:   " << nMC4_entries / sumMC1234 << std::endl;
  std::cout << "---------------------------"            << std::endl;
  std::cout << "MC none:        " << nMC5_entries             << std::endl;
  std::cout << "MC none/sum:    " << nMC5_entries / sumMC1234 << std::endl;
  std::cout << "----- " << file_name << " ------------------------" << std::endl;

}

void Stack_no_rp(std::string prefix,
                 std::string dimension,
                 std::string counted_objects,
                 std::string option,
                 TH1D* ptr_histo_Data,
                 TH1D* ptr_histo_MC1,
                 TH1D* ptr_histo_MC2,
                 TH1D* ptr_histo_MC3,
                 TH1D* ptr_histo_MC4) {
  THStack *hs = new THStack("hs","Stacked 1D histograms");


  //create three 1-d histograms
  float col_alpha = 0.5;
  size_t col_h1 = 860-5;
  ptr_histo_MC1->SetFillColorAlpha(col_h1, col_alpha);
  ptr_histo_MC1->SetMarkerStyle(1);
  ptr_histo_MC1->SetMarkerColor(col_h1);
  ptr_histo_MC1->SetLineColor(col_h1);
  hs->Add(ptr_histo_MC1);

  size_t col_h2 = 632+1;
  ptr_histo_MC2->SetFillColorAlpha(col_h2, col_alpha);
  ptr_histo_MC2->SetMarkerStyle(1);
  ptr_histo_MC2->SetMarkerColor(col_h2);
  ptr_histo_MC2->SetLineColor(col_h2);
  hs->Add(ptr_histo_MC2);

  size_t col_h3 = 800-3;
  ptr_histo_MC3->SetFillColorAlpha(col_h3, col_alpha);
  ptr_histo_MC3->SetMarkerStyle(1);
  ptr_histo_MC3->SetMarkerColor(col_h3);
  ptr_histo_MC3->SetLineColor(col_h3);
  hs->Add(ptr_histo_MC3);

  size_t col_h4 = 820-6;
  ptr_histo_MC4->SetFillColorAlpha(col_h4, col_alpha);
  ptr_histo_MC4->SetMarkerStyle(1);
  ptr_histo_MC4->SetMarkerColor(col_h4);
  ptr_histo_MC4->SetLineColor(col_h4);
  hs->Add(ptr_histo_MC4);

  TCanvas *cst = new TCanvas("cst","stacked hists",1200,900);
  cst->cd();
  gStyle->SetOptStat(1000000001);
  ptr_histo_Data->SetMarkerStyle(20);
  //ptr_histo_Data->SetLineWidth(1);
  ptr_histo_Data->SetMarkerColor(kBlack);
  ptr_histo_Data->SetLineColor(kBlack);
  ptr_histo_Data->SetFillColorAlpha(kWhite, 0.0);
  ptr_histo_Data->GetXaxis()->SetTicks("+-");
  ptr_histo_Data->Draw();
  hs->Draw("h,same");

  auto data_max = ptr_histo_Data->GetMaximum();
  auto stack_max = hs->GetMaximum();
  float plot_max;
  if(data_max > stack_max) plot_max = 1.1 * data_max;
  else plot_max = 1.1 * stack_max;
  ptr_histo_Data->SetMaximum(plot_max);
  ptr_histo_Data->SetMinimum(0);
  hs->SetMaximum(plot_max);


  ptr_histo_Data->SetYTitle(("amount of " + counted_objects).c_str());
  //rp->GetUpperRefYaxis()->SetTitle(("amount of " + counted_objects).c_str());
  //rp->GetLowerRefYaxis()->SetTitle("MC/Data");
  //rp->GetLowerPad()->SetLogy();
  //rp->GetLowerRefGraph()->SetMaximum(2.);
  //rp->GetLowerRefGraph()->SetMinimum(0.);
  if(option == "UpperLogy") {
    //rp->GetUpperPad()->SetLogy();
    hs->SetMaximum(plot_max);
    hs->SetMinimum(0.1);
  }

  if(dimension == "mass") {
    ptr_histo_Data->SetXTitle("mass /GeV");
    //rp->GetUpperRefXaxis()->SetTitle("mass /GeV");
  }
  else if(dimension == "pt") {
    ptr_histo_Data->SetXTitle("p_{T} /GeV");
    //rp->GetUpperRefXaxis()->SetTitle("p_{T} /GeV");
    //rp->GetLowerRefGraph()->GetXaxis()->SetRangeUser(0., 100.);
  }
  else if(dimension == "eta") {
    ptr_histo_Data->SetXTitle("#eta");
    //rp->GetUpperRefXaxis()->SetTitle("#eta");
  }
  else if(dimension == "phi") {
    ptr_histo_Data->SetXTitle("#phi");
    //rp->GetUpperRefXaxis()->SetTitle("#phi");
  }
  else {
    ptr_histo_Data->SetXTitle(dimension.c_str());
    //rp->GetUpperRefXaxis()->SetTitle(dimension.c_str());
  }


  float legend_x = 0.8;
  float legend_y = 0.4;
  float legend_width = 0.2;
  float legend_height = 0.1;
  TLegend* cstlegend = new TLegend(legend_x, legend_y, legend_x + legend_width, legend_y + legend_height);
  cstlegend->AddEntry(ptr_histo_Data);
  cstlegend->AddEntry(ptr_histo_MC4);
  cstlegend->AddEntry(ptr_histo_MC3);
  cstlegend->AddEntry(ptr_histo_MC2);
  cstlegend->AddEntry(ptr_histo_MC1);
  cstlegend->SetLineWidth(0);
  cstlegend->Draw("same");

  cst->Update();
  cst->SaveAs((prefix + "_" + dimension + ".pdf").c_str());
  //cst->SaveAs((prefix + "_" + dimension + ".png").c_str());
  cst->Draw();
}







void Stack(std::string prefix,
           std::string dimension,
           std::string counted_objects,
           std::string option,
           TH1D* ptr_histo_Data,
           TH1D* ptr_histo_MC1,
           TH1D* ptr_histo_MC2,
           TH1D* ptr_histo_MC3,
           TH1D* ptr_histo_MC4) {
  THStack *hs = new THStack("hs","Stacked 1D histograms");


  //create three 1-d histograms
  float col_alpha = 0.5;
  size_t col_h1 = 860-5;
  ptr_histo_MC1->SetFillColorAlpha(col_h1, col_alpha);
  ptr_histo_MC1->SetMarkerStyle(1);
  ptr_histo_MC1->SetMarkerColor(col_h1);
  ptr_histo_MC1->SetLineColor(col_h1);
  hs->Add(ptr_histo_MC1);

  size_t col_h2 = 632+1;
  ptr_histo_MC2->SetFillColorAlpha(col_h2, col_alpha);
  ptr_histo_MC2->SetMarkerStyle(1);
  ptr_histo_MC2->SetMarkerColor(col_h2);
  ptr_histo_MC2->SetLineColor(col_h2);
  hs->Add(ptr_histo_MC2);

  size_t col_h3 = 800-3;
  ptr_histo_MC3->SetFillColorAlpha(col_h3, col_alpha);
  ptr_histo_MC3->SetMarkerStyle(1);
  ptr_histo_MC3->SetMarkerColor(col_h3);
  ptr_histo_MC3->SetLineColor(col_h3);
  hs->Add(ptr_histo_MC3);

  size_t col_h4 = 820-6;
  ptr_histo_MC4->SetFillColorAlpha(col_h4, col_alpha);
  ptr_histo_MC4->SetMarkerStyle(1);
  ptr_histo_MC4->SetMarkerColor(col_h4);
  ptr_histo_MC4->SetLineColor(col_h4);
  hs->Add(ptr_histo_MC4);

  TCanvas *cst = new TCanvas("cst","stacked hists",1200,900);
  cst->cd();
  //gStyle->SetOptStat(11111111);
  ptr_histo_Data->SetMarkerStyle(20);
  //ptr_histo_Data->SetLineWidth(1);
  ptr_histo_Data->SetMarkerColor(kBlack);
  ptr_histo_Data->SetLineColor(kBlack);
  ptr_histo_Data->SetFillColorAlpha(kWhite, 0.0);
  //ptr_histo_Data->Draw();
  //hs->Draw("h,same");

  auto data_max = ptr_histo_Data->GetMaximum();
  auto stack_max = hs->GetMaximum();
  float plot_max;
  if(data_max > stack_max) plot_max = 1.1 * data_max;
  else plot_max = 1.1 * stack_max;
  ptr_histo_Data->SetMaximum(plot_max);
  ptr_histo_Data->SetMinimum(0);
  hs->SetMaximum(plot_max);

  auto rp = new TRatioPlot(hs, ptr_histo_Data);
  rp->Draw();

  ptr_histo_Data->SetYTitle(("amount of " + counted_objects).c_str());
  rp->GetUpperRefYaxis()->SetTitle(("amount of " + counted_objects).c_str());
  rp->GetLowerRefYaxis()->SetTitle("MC/Data");
  //rp->GetLowerPad()->SetLogy();
  rp->GetLowerRefGraph()->SetMaximum(1.4);
  rp->GetLowerRefGraph()->SetMinimum(0.6);
  if(option == "UpperLogy") {
    rp->GetUpperPad()->SetLogy();
    hs->SetMaximum(plot_max);
    hs->SetMinimum(0.1);
  }

  if(dimension == "mass") {
    ptr_histo_Data->SetXTitle("mass /GeV");
    rp->GetUpperRefXaxis()->SetTitle("mass /GeV");
  }
  else if(dimension == "pt") {
    ptr_histo_Data->SetXTitle("p_{T} /GeV");
    rp->GetUpperRefXaxis()->SetTitle("p_{T} /GeV");
    rp->GetLowerRefGraph()->GetXaxis()->SetRangeUser(0., 100.);
  }
  else if(dimension == "eta") {
    ptr_histo_Data->SetXTitle("#eta");
    rp->GetUpperRefXaxis()->SetTitle("#eta");
  }
  else if(dimension == "phi") {
    ptr_histo_Data->SetXTitle("#phi");
    rp->GetUpperRefXaxis()->SetTitle("#phi");
  }
  else {
    rp->GetUpperRefXaxis()->SetTitle(dimension.c_str());
  }
  rp->Draw();

  float legend_x = 0.8;
  float legend_y = 0.4;
  float legend_width = 0.2;
  float legend_height = 0.1;
  TLegend* cstlegend = new TLegend(legend_x, legend_y, legend_x + legend_width, legend_y + legend_height);
  cstlegend->AddEntry(ptr_histo_Data);
  cstlegend->AddEntry(ptr_histo_MC4);
  cstlegend->AddEntry(ptr_histo_MC3);
  cstlegend->AddEntry(ptr_histo_MC2);
  cstlegend->AddEntry(ptr_histo_MC1);
  cstlegend->SetLineWidth(0);
  cstlegend->Draw("same");

  cst->Update();
  cst->SaveAs((prefix + "_" + dimension + ".pdf").c_str());
  //cst->SaveAs((prefix + "_" + dimension + ".png").c_str());
  cst->Draw();
}



void Entries(std::string DataNr, std::string MCNr){
  std::string input_path = "ROOT_files/";
  std::string Data_IdNr = DataNr;
  std::string MC_IdNr = MCNr;
  std::string input_MCfile = "tmp_out_MC" + MC_IdNr + ".root";
  std::string input_Datafile = "tmp_out_DATA" + Data_IdNr + ".root";
  std::string fname = "MC" + MC_IdNr + "_DATA" + Data_IdNr;
  TFile* fData = TFile::Open((input_path + input_Datafile).c_str());
  TFile* fMC = TFile::Open((input_path + input_MCfile).c_str());


// ----- Luminosities for scalling ----- //
  double nMCevents = 1206474.;
  double cross_section = 5765.4; // in pb
  double DataLumi = 49936600.918724045; // in 1/ub
  double scale_factor = DataLumi / 1000000 / (nMCevents / cross_section);

// ----- load Data histograms ----- //
  std::vector<std::vector<std::string>> vec_hData_keys = Get_file_keys(fData);
  std::map<std::string, TH1D*> map_hData_TH1D;
  std::map<std::string, TH2D*> map_hData_TH2D;
  for(const auto& data_key: vec_hData_keys) {
    //delete ptr_histo;
    if(data_key[1] == "TH1D") {
      TH1D* ptr_histo;
      fData->GetObject((data_key[0] + ";1").c_str(), ptr_histo);
      map_hData_TH1D.insert(std::make_pair(data_key[0], ptr_histo));
    } else if ( data_key[1] == "TH2D") {
      TH2D* ptr_histo;
      fData->GetObject((data_key[0] + ";1").c_str(), ptr_histo);
      map_hData_TH2D.insert(std::make_pair(data_key[0], ptr_histo));
    }
  }


// ----- load MC histograms ----- //
  std::vector<std::vector<std::string>> vec_hMC_keys = Get_file_keys(fMC);
  std::map<std::string, TH1D*> map_hMC_TH1D;
  std::map<std::string, TH2D*> map_hMC_TH2D;
  for(const auto& MC_key: vec_hMC_keys) {
    //delete ptr_histo;
    if(MC_key[1] == "TH1D") {
      TH1D* ptr_histo;
      fMC->GetObject((MC_key[0] + ";1").c_str(), ptr_histo);
      ptr_histo->Scale(scale_factor);
      map_hMC_TH1D.insert(std::make_pair(MC_key[0], ptr_histo));
    } else if ( MC_key[1] == "TH2D") {
      TH2D* ptr_histo;
      fMC->GetObject((MC_key[0] + ";1").c_str(), ptr_histo);
      ptr_histo->Scale(scale_factor);
      map_hMC_TH2D.insert(std::make_pair(MC_key[0], ptr_histo));
    }
  }


// ----- print entries ----- //
  Print_number_of_entries(fname, scale_factor,
        map_hData_TH1D.at("Data_event_Muon_channel_Z_mass"), 
        map_hMC_TH1D.at("b_event_Muon_channel_Z_mass"), 
        map_hMC_TH1D.at("cc_event_Muon_channel_Z_mass"), 
        map_hMC_TH1D.at("c_event_Muon_channel_Z_mass"), 
        map_hMC_TH1D.at("light_event_Muon_channel_Z_mass"),
        map_hMC_TH1D.at("none_event_Muon_channel_Z_mass"));
}


// ----- ROC curve ----- //
void ROC_curve(std::string prefix,
               std::string discriminator,
               TH1D* ptr_histo_signal,
               TH1D* ptr_histo_backgr){
  double BinWidth = ptr_histo_signal->GetXaxis()->GetBinWidth(1);
  int Nbins = ptr_histo_signal->GetNbinsX();
  int lower_edge_signal = ptr_histo_signal->FindBin(0);
  int lower_edge_backgr = ptr_histo_backgr->FindBin(0);
//std::cout << "DEBUG DEBUG DEBUG DEBUG DEBUG" << std::endl;
//for(size_t ibin = 0; ibin < Nbins+1; ++ibin) {
//  std::cout << "bin " << ibin << ": "  << ptr_histo_signal->GetBinCenter(ibin) << std::endl;
//}
//std::cout << prefix << std::endl;
//std::cout << "bin width\t" << BinWidth << std::endl;
//std::cout << "n bins\t" << Nbins << std::endl;
//std::cout << "lower edge\t" << lower_edge_signal << std::endl;

  TH1D* ROC = new TH1D("ROC", (discriminator + " ROC plot").c_str(), 101, -0.005, 1.005);

  //std::cout << "signal_integral" << "\t" << "backgr_integral" << "\t" << "signal_ratio" << "\t" << "backgr_ratio" << std::endl;
  for(size_t i=lower_edge_signal; i < Nbins+1; ++i) {
    double tot_signal_integral = ptr_histo_signal->Integral(lower_edge_signal, Nbins);
    double tot_backgr_integral = ptr_histo_backgr->Integral(lower_edge_backgr, Nbins);
    double signal_integral     = ptr_histo_signal->Integral(i, Nbins);
    double backgr_integral     = ptr_histo_backgr->Integral(i, Nbins);
    double signal_ratio = signal_integral / tot_signal_integral;
    double backgr_ratio = backgr_integral / tot_backgr_integral;
    ROC->Fill(backgr_ratio, signal_ratio);
    //std::cout << signal_integral << "\t\t" << backgr_integral << "\t\t" << signal_ratio << "\t" << backgr_ratio << std::endl;
  }
  TF1 *fa1 = new TF1("fa1","x",0,1);
  fa1->SetLineStyle(9);
  TCanvas *cst = new TCanvas("cst",(discriminator + " ROC plot").c_str(),1200,900);
  cst->cd();
//gStyle->SetOptTitle(kFALSE);
  gStyle->SetOptStat(0);
  ROC->SetMarkerStyle(20);
//ROC->SetLineWidth(1);
  ROC->SetMarkerColor(kBlack);
  ROC->SetLineColor(kBlack);
  ROC->SetFillColorAlpha(kWhite, 0.0);
//ROC->GetXaxis()->SetTicks("+-");
//gPad->SetLogy();
  gPad->SetGridx();
  gPad->SetGridy();
  ROC->GetYaxis()->SetRangeUser(0.0001, 1);
//ROC->GetYaxis()->SetMoreLogLabels();
  ROC->SetYTitle("true positive rate");
  ROC->SetXTitle("false positive rate");
  ROC->Draw();
  fa1->Draw("same");
  cst->Update();
  cst->SaveAs((prefix + "_" + discriminator + ".pdf").c_str());
//  std::cout << ROC->GetBinCenter(1) << std::endl;
//  std::cout << "DEBUG DEBUG DEBUG DEBUG DEBUG" << std::endl;
}




// ----- 2D Dicriminator Plots ------ //
void twoD_discriminators(std::string prefix,
                         TH2D* ptr_histo_light_event_true_other,
                         TH2D* ptr_histo_light_event_true_c,
                         TH2D* ptr_histo_light_event_true_b,
                         TH2D* ptr_histo_c_event_true_other,
                         TH2D* ptr_histo_c_event_true_c,
                         TH2D* ptr_histo_c_event_true_b,
                         TH2D* ptr_histo_cc_event_true_other,
                         TH2D* ptr_histo_cc_event_true_c,
                         TH2D* ptr_histo_cc_event_true_b,
                         TH2D* ptr_histo_b_event_true_other,
                         TH2D* ptr_histo_b_event_true_c,
                         TH2D* ptr_histo_b_event_true_b){
  std::string XTitle = "CvsL";
  std::string YTitle = "CvsB";
  double max = ptr_histo_light_event_true_other->GetMaximum();
  std::vector<TH2D*> histos {ptr_histo_light_event_true_other,
                             ptr_histo_light_event_true_c,
                             ptr_histo_light_event_true_b,
                             ptr_histo_c_event_true_other,
                             ptr_histo_c_event_true_c,
                             ptr_histo_c_event_true_b,
                             ptr_histo_cc_event_true_other,
                             ptr_histo_cc_event_true_c,
                             ptr_histo_cc_event_true_b,
                             ptr_histo_b_event_true_other,
                             ptr_histo_b_event_true_c,
                             ptr_histo_b_event_true_b};
  TCanvas *cst = new TCanvas("cst","2D_discriminators",3*1200,4*900);
  gStyle->SetOptStat(1111);
  cst->Divide(3,4);
  for(size_t i=0; i<12; ++i){
  cst->cd(i+1);
  gPad->SetLogz();
  histos[i]->SetXTitle(XTitle.c_str());
  histos[i]->SetYTitle(YTitle.c_str());
  histos[i]->GetZaxis()->SetRangeUser(0, max);
  histos[i]->Draw("colz");
  };
  cst->Update();
  cst->SaveAs((prefix + ".pdf").c_str());
}


void Make_the_Plots(std::string rel_dir_path, std::string file_prefix, std::string DataNr, std::string MCNr){
  std::string input_path = rel_dir_path;
  std::string Data_IdNr = DataNr;
  std::string MC_IdNr = MCNr;
  std::string input_MCfile = file_prefix +"MC" + MC_IdNr + ".root";
  std::string input_Datafile = file_prefix + "DATA" + Data_IdNr + ".root";
  std::string fname = "MC" + MC_IdNr + "_DATA" + Data_IdNr;
  TFile* fData = TFile::Open((input_path + input_Datafile).c_str());
  TFile* fMC = TFile::Open((input_path + input_MCfile).c_str());
  std::cout << "Opened: " << fData->IsOpen() << fMC->IsOpen() << std::endl;


// ----- Luminosities for scalling ----- //
  double nMCevents = 1206474.;
  double cross_section = 5765.4; // in pb
  double DataLumi = 49936600.918724045; // in 1/ub
  double scale_factor = DataLumi / 1000000 / (nMCevents / cross_section);

// ----- load Data histograms ----- //
  std::vector<std::vector<std::string>> vec_hData_keys = Get_file_keys(fData);
  std::map<std::string, TH1D*> map_hData_TH1D;
  std::map<std::string, TH2D*> map_hData_TH2D;
  for(const auto& data_key: vec_hData_keys) {
    //delete ptr_histo;
    if(data_key[1] == "TH1D") {
      TH1D* ptr_histo;
      fData->GetObject((data_key[0] + ";1").c_str(), ptr_histo);
      map_hData_TH1D.insert(std::make_pair(data_key[0], ptr_histo));
    } else if ( data_key[1] == "TH2D") {
      TH2D* ptr_histo;
      fData->GetObject((data_key[0] + ";1").c_str(), ptr_histo);
      map_hData_TH2D.insert(std::make_pair(data_key[0], ptr_histo));
    }
  }


// ----- load MC histograms ----- //
  std::vector<std::vector<std::string>> vec_hMC_keys = Get_file_keys(fMC);
  std::map<std::string, TH1D*> map_hMC_TH1D;
  std::map<std::string, TH2D*> map_hMC_TH2D;
  for(const auto& MC_key: vec_hMC_keys) {
    //delete ptr_histo;
    if(MC_key[1] == "TH1D") {
      TH1D* ptr_histo;
      fMC->GetObject((MC_key[0] + ";1").c_str(), ptr_histo);
      ptr_histo->Scale(scale_factor);
      map_hMC_TH1D.insert(std::make_pair(MC_key[0], ptr_histo));
    } else if ( MC_key[1] == "TH2D") {
      TH2D* ptr_histo;
      fMC->GetObject((MC_key[0] + ";1").c_str(), ptr_histo);
      ptr_histo->Scale(scale_factor);
      std::cout << MC_key[0] << std::endl;
      map_hMC_TH2D.insert(std::make_pair(MC_key[0], ptr_histo));
    }
  }


// ----- make plots ----- //
  Stack(fname + "_Z_Jet", 
        "mass", "jets", "",
        map_hData_TH1D.at("Z_Data_event_Jet_mass"), 
        map_hMC_TH1D.at("Z_b_event_Jet_mass"), 
        map_hMC_TH1D.at("Z_cc_event_Jet_mass"), 
        map_hMC_TH1D.at("Z_c_event_Jet_mass"), 
        map_hMC_TH1D.at("Z_light_event_Jet_mass"));
  Stack(fname + "_Z_Jet", 
        "pt", "jets", "",
        map_hData_TH1D.at("Z_Data_event_Jet_pt"), 
        map_hMC_TH1D.at("Z_b_event_Jet_pt"), 
        map_hMC_TH1D.at("Z_cc_event_Jet_pt"), 
        map_hMC_TH1D.at("Z_c_event_Jet_pt"), 
        map_hMC_TH1D.at("Z_light_event_Jet_pt"));
  Stack(fname + "_Z_Jet", 
        "eta", "jets", "",
        map_hData_TH1D.at("Z_Data_event_Jet_eta"), 
        map_hMC_TH1D.at("Z_b_event_Jet_eta"), 
        map_hMC_TH1D.at("Z_cc_event_Jet_eta"), 
        map_hMC_TH1D.at("Z_c_event_Jet_eta"), 
        map_hMC_TH1D.at("Z_light_event_Jet_eta"));
  Stack(fname + "_Z_Jet", 
        "phi", "jets", "",
        map_hData_TH1D.at("Z_Data_event_Jet_phi"), 
        map_hMC_TH1D.at("Z_b_event_Jet_phi"), 
        map_hMC_TH1D.at("Z_cc_event_Jet_phi"), 
        map_hMC_TH1D.at("Z_c_event_Jet_phi"), 
        map_hMC_TH1D.at("Z_light_event_Jet_phi"));
  Stack(fname + "_Muon_channel_Z", 
        "mass", "Z", "",
        map_hData_TH1D.at("Data_event_Muon_channel_Z_mass"), 
        map_hMC_TH1D.at("b_event_Muon_channel_Z_mass"), 
        map_hMC_TH1D.at("cc_event_Muon_channel_Z_mass"), 
        map_hMC_TH1D.at("c_event_Muon_channel_Z_mass"), 
        map_hMC_TH1D.at("light_event_Muon_channel_Z_mass"));
  Stack(fname + "_Muon_channel_Z", 
        "pt", "Z", "",
        map_hData_TH1D.at("Data_event_Muon_channel_Z_pt"), 
        map_hMC_TH1D.at("b_event_Muon_channel_Z_pt"), 
        map_hMC_TH1D.at("cc_event_Muon_channel_Z_pt"), 
        map_hMC_TH1D.at("c_event_Muon_channel_Z_pt"), 
        map_hMC_TH1D.at("light_event_Muon_channel_Z_pt"));
  Stack(fname + "_Muon_channel_Z", 
        "eta", "Z", "",
        map_hData_TH1D.at("Data_event_Muon_channel_Z_eta"), 
        map_hMC_TH1D.at("b_event_Muon_channel_Z_eta"), 
        map_hMC_TH1D.at("cc_event_Muon_channel_Z_eta"), 
        map_hMC_TH1D.at("c_event_Muon_channel_Z_eta"), 
        map_hMC_TH1D.at("light_event_Muon_channel_Z_eta"));
  Stack(fname + "_Muon_channel_Z", 
        "phi", "Z", "",
        map_hData_TH1D.at("Data_event_Muon_channel_Z_phi"), 
        map_hMC_TH1D.at("b_event_Muon_channel_Z_phi"), 
        map_hMC_TH1D.at("cc_event_Muon_channel_Z_phi"), 
        map_hMC_TH1D.at("c_event_Muon_channel_Z_phi"), 
        map_hMC_TH1D.at("light_event_Muon_channel_Z_phi"));

/*
  Stack_no_rp(fname + "_Muon_selection_comparison", 
              " ", "events", "",
              map_hData_TH1D.at("Data_event_Muon_selection_comparison"), 
              map_hMC_TH1D.at("b_event_Muon_selection_comparison"), 
              map_hMC_TH1D.at("cc_event_Muon_selection_comparison"), 
              map_hMC_TH1D.at("c_event_Muon_selection_comparison"), 
              map_hMC_TH1D.at("light_event_Muon_selection_comparison"));
*/


  Stack(fname + "_Marinos_Muon_selection", 
        "muons_per_event", "events", "",
        map_hData_TH1D.at("Data_event_Marinos_Muon_selection"), 
        map_hMC_TH1D.at("b_event_Marinos_Muon_selection"), 
        map_hMC_TH1D.at("cc_event_Marinos_Muon_selection"), 
        map_hMC_TH1D.at("c_event_Marinos_Muon_selection"), 
        map_hMC_TH1D.at("light_event_Marinos_Muon_selection"));

/*
  Stack(fname + "_Jet_hadronFlavour_before_cuts", 
        "Jet_hadronFlavour", "jets", "",
        map_hData_TH1D.at("Z_Data_event_Jet_hadronFlavour_before_cuts"), 
        map_hMC_TH1D.at("Z_b_event_Jet_hadronFlavour_before_cuts"), 
        map_hMC_TH1D.at("Z_cc_event_Jet_hadronFlavour_before_cuts"), 
        map_hMC_TH1D.at("Z_c_event_Jet_hadronFlavour_before_cuts"), 
        map_hMC_TH1D.at("Z_light_event_Jet_hadronFlavour_before_cuts"));
  Stack(fname + "_Jet_hadronFlavour_after_cuts", 
        "Jet_hadronFlavour", "jets", "",
        map_hData_TH1D.at("Z_Data_event_Jet_hadronFlavour_after_cuts"), 
        map_hMC_TH1D.at("Z_b_event_Jet_hadronFlavour_after_cuts"), 
        map_hMC_TH1D.at("Z_cc_event_Jet_hadronFlavour_after_cuts"), 
        map_hMC_TH1D.at("Z_c_event_Jet_hadronFlavour_after_cuts"), 
        map_hMC_TH1D.at("Z_light_event_Jet_hadronFlavour_after_cuts"));
*/

  Stack(fname + "_Jet_distribution_after_cuts", 
        "Jet_per_event", "jets", "",
        map_hData_TH1D.at("Amount_of_Z_Data_event_Jets_after_deltaRmuon_cut"), 
        map_hMC_TH1D.at("Amount_of_Z_b_event_Jets_after_deltaRmuon_cut"), 
        map_hMC_TH1D.at("Amount_of_Z_cc_event_Jets_after_deltaRmuon_cut"), 
        map_hMC_TH1D.at("Amount_of_Z_c_event_Jets_after_deltaRmuon_cut"), 
        map_hMC_TH1D.at("Amount_of_Z_light_event_Jets_after_deltaRmuon_cut"));

  Stack(fname + "_Muon_pair_counter", 
        "Muon_pairs_befor_and_after_the_Z_mass_window", "muon pairs", "",
        map_hData_TH1D.at("Data_event_Muon_pair_counter"), 
        map_hMC_TH1D.at("b_event_Muon_pair_counter"), 
        map_hMC_TH1D.at("cc_event_Muon_pair_counter"), 
        map_hMC_TH1D.at("c_event_Muon_pair_counter"), 
        map_hMC_TH1D.at("light_event_Muon_pair_counter"));

  Stack(fname + "_Primary_Vertices", 
        "primary_vertices_per_event", "primary vertices", "",
        map_hData_TH1D.at("Z_Data_event_PV_per_event"), 
        map_hMC_TH1D.at("Z_b_event_PV_per_event"), 
        map_hMC_TH1D.at("Z_cc_event_PV_per_event"), 
        map_hMC_TH1D.at("Z_c_event_PV_per_event"), 
        map_hMC_TH1D.at("Z_light_event_PV_per_event"));

  Stack(fname + "_Good_Primary_Vertices", 
        "good_primary_vertices_per_event", "good primary vertices", "",
        map_hData_TH1D.at("Z_Data_event_good_PV_per_event"), 
        map_hMC_TH1D.at("Z_b_event_good_PV_per_event"), 
        map_hMC_TH1D.at("Z_cc_event_good_PV_per_event"), 
        map_hMC_TH1D.at("Z_c_event_good_PV_per_event"), 
        map_hMC_TH1D.at("Z_light_event_good_PV_per_event"));



  std::vector<std::string> true_flavours {"true_c", "true_b", "true_otherFlav"};
  std::vector<std::string> discriminators {"CvsB", "CvsL"};
  for(const auto& true_flavour : true_flavours) {
    for(const auto& discriminator : discriminators) {
      Stack_no_rp(fname + "_" + true_flavour + "_DeepCSV", 
            discriminator, "jets", "",
            map_hData_TH1D.at("Z_Data_event_Jet_" + true_flavour + "_DeepCSV_" + discriminator), 
            map_hMC_TH1D.at("Z_b_event_Jet_" + true_flavour + "_DeepCSV_" + discriminator), 
            map_hMC_TH1D.at("Z_cc_event_Jet_" + true_flavour + "_DeepCSV_" + discriminator), 
            map_hMC_TH1D.at("Z_c_event_Jet_" + true_flavour + "_DeepCSV_" + discriminator), 
            map_hMC_TH1D.at("Z_light_event_Jet_" + true_flavour + "_DeepCSV_" + discriminator));
      Stack_no_rp(fname + "_" + true_flavour + "_DeepFlav", 
            discriminator, "jets", "",
            map_hData_TH1D.at("Z_Data_event_Jet_" + true_flavour + "_DeepFlav_" + discriminator), 
            map_hMC_TH1D.at("Z_b_event_Jet_" + true_flavour + "_DeepFlav_" + discriminator), 
            map_hMC_TH1D.at("Z_cc_event_Jet_" + true_flavour + "_DeepFlav_" + discriminator), 
            map_hMC_TH1D.at("Z_c_event_Jet_" + true_flavour + "_DeepFlav_" + discriminator), 
            map_hMC_TH1D.at("Z_light_event_Jet_" + true_flavour + "_DeepFlav_" + discriminator));
    }
  }

  std::vector<std::string> event_flavours {"Data", "b", "cc", "c", "light"};
  for(const auto& event_flavour : event_flavours) {
    for(const auto& discriminator : discriminators) {
      ROC_curve(fname + "_" + event_flavour + "_event_c_other_ROC_DeepCSV",
                discriminator,
                map_hMC_TH1D.at("Z_" + event_flavour + "_event_Jet_true_c_DeepCSV_" + discriminator),
                map_hMC_TH1D.at("Z_" + event_flavour + "_event_Jet_true_otherFlav_DeepCSV_" + discriminator));
      ROC_curve(fname + "_" + event_flavour + "_event_c_b_ROC_DeepCSV",
                discriminator,
                map_hMC_TH1D.at("Z_" + event_flavour + "_event_Jet_true_c_DeepCSV_" + discriminator),
                map_hMC_TH1D.at("Z_" + event_flavour + "_event_Jet_true_b_DeepCSV_" + discriminator));
      ROC_curve(fname + "_" + event_flavour + "_event_c_other_ROC_DeepFlav",
                discriminator,
                map_hMC_TH1D.at("Z_" + event_flavour + "_event_Jet_true_c_DeepFlav_" + discriminator),
                map_hMC_TH1D.at("Z_" + event_flavour + "_event_Jet_true_otherFlav_DeepFlav_" + discriminator));
      ROC_curve(fname + "_" + event_flavour + "_event_c_b_ROC_DeepFlav",
                discriminator,
                map_hMC_TH1D.at("Z_" + event_flavour + "_event_Jet_true_c_DeepFlav_" + discriminator),
                map_hMC_TH1D.at("Z_" + event_flavour + "_event_Jet_true_b_DeepFlav_" + discriminator));
    }
  }
  twoD_discriminators(fname + "_" + "DeepCSV",
                      map_hMC_TH2D.at("Z_light_event_Jet_true_otherFlav_DeepCSV_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_light_event_Jet_true_c_DeepCSV_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_light_event_Jet_true_b_DeepCSV_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_c_event_Jet_true_otherFlav_DeepCSV_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_c_event_Jet_true_c_DeepCSV_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_c_event_Jet_true_b_DeepCSV_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_cc_event_Jet_true_otherFlav_DeepCSV_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_cc_event_Jet_true_c_DeepCSV_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_cc_event_Jet_true_b_DeepCSV_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_b_event_Jet_true_otherFlav_DeepCSV_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_b_event_Jet_true_c_DeepCSV_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_b_event_Jet_true_b_DeepCSV_CvsL_CvsB"));
  twoD_discriminators(fname + "_" + "DeepFlav",
                      map_hMC_TH2D.at("Z_light_event_Jet_true_otherFlav_DeepFlav_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_light_event_Jet_true_c_DeepFlav_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_light_event_Jet_true_b_DeepFlav_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_c_event_Jet_true_otherFlav_DeepFlav_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_c_event_Jet_true_c_DeepFlav_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_c_event_Jet_true_b_DeepFlav_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_cc_event_Jet_true_otherFlav_DeepFlav_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_cc_event_Jet_true_c_DeepFlav_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_cc_event_Jet_true_b_DeepFlav_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_b_event_Jet_true_otherFlav_DeepFlav_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_b_event_Jet_true_c_DeepFlav_CvsL_CvsB"),
                      map_hMC_TH2D.at("Z_b_event_Jet_true_b_DeepFlav_CvsL_CvsB"));
}


// ----- Main ----- //

void ZPlusCharm_Data_v_MC_v2(){

  Make_the_Plots("ROOT_files/Pileup_reweighting/", "", "_PU_Reweighting", "_PU_Reweighting");
  Make_the_Plots("ROOT_files/Pileup_reweighting/", "", "_no_PU_Reweighting", "_no_PU_Reweighting");

  Make_the_Plots("ROOT_files/Pileup_reweighting/pt15/", "",    "_PU_Reweighting_pt15",    "_PU_Reweighting_pt15");
  Make_the_Plots("ROOT_files/Pileup_reweighting/pt15/", "", "_no_PU_Reweighting_pt15", "_no_PU_Reweighting_pt15");
  Make_the_Plots("ROOT_files/Pileup_reweighting/pt20/", "",    "_PU_Reweighting_pt20",    "_PU_Reweighting_pt20");
  Make_the_Plots("ROOT_files/Pileup_reweighting/pt20/", "", "_no_PU_Reweighting_pt20", "_no_PU_Reweighting_pt20");
  Make_the_Plots("ROOT_files/Pileup_reweighting/pt25/", "",    "_PU_Reweighting_pt25",    "_PU_Reweighting_pt25");
  Make_the_Plots("ROOT_files/Pileup_reweighting/pt25/", "", "_no_PU_Reweighting_pt25", "_no_PU_Reweighting_pt25");
  Make_the_Plots("ROOT_files/Pileup_reweighting/pt30/", "",    "_PU_Reweighting_pt30",    "_PU_Reweighting_pt30");
  Make_the_Plots("ROOT_files/Pileup_reweighting/pt30/", "", "_no_PU_Reweighting_pt30", "_no_PU_Reweighting_pt30");
  Make_the_Plots("ROOT_files/Pileup_reweighting/pt35/", "",    "_PU_Reweighting_pt35",    "_PU_Reweighting_pt35");
  Make_the_Plots("ROOT_files/Pileup_reweighting/pt35/", "", "_no_PU_Reweighting_pt35", "_no_PU_Reweighting_pt35");
  Make_the_Plots("ROOT_files/Pileup_reweighting/pt40/", "",    "_PU_Reweighting_pt40",    "_PU_Reweighting_pt40");
  Make_the_Plots("ROOT_files/Pileup_reweighting/pt40/", "", "_no_PU_Reweighting_pt40", "_no_PU_Reweighting_pt40");
  std::vector<std::vector<std::string>> file_number_list { /*
                                                           {"75", "45"},
                                                           {"76", "46"},
                                                           {"77", "47"},
                                                           {"78", "48"},
                                                           {"80", "50"},
                                                           {"80", "51"},
                                                           {"80", "52"},
                                                           {"80", "53"},
                                                           {"80", "54"},
                                                           {"80", "55"},
                                                           {"88", "58"},
                                                           {"88", "59"},
                                                           {"88", "60"},
                                                           {"88", "61"},
                                                           {"88", "62"},
                                                           {"88", "63"},*/
                                                           {"89", "64"} 
                                                         };
  for(const auto& number : file_number_list){
    //Make_the_Plots("ROOT_files/", "tmp_out_", number[0], number[1]);
    //Entries(number[0], number[1]);
  }
}