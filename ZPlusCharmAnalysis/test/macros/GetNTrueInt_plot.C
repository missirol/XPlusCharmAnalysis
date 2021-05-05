{

  TH1F *nTrueInt_hist = new TH1F("nTrueInt_hist", "Pileup_nTrueInt", 100, 0, 100); 

  TFile *root_file = TFile::Open("nanoAOD_MC_testFile.root");

  TTreeReader Events_Reader("Events", root_file);


  TTreeReaderValue<Float_t> read_nTrueInt(Events_Reader, "Pileup_nTrueInt");

  while (Events_Reader.Next()){
  	nTrueInt_hist->Fill(*read_nTrueInt);
  }

//  nTrueInt_hist->Draw();
  nTrueInt_hist->SaveAs("nTrueInt.root");


}
