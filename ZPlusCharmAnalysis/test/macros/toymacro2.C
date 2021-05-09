{

	TH1F *hist_Jet_mass = new TH1F("hist_Jet_mass", "Jet_mass", 1000, 0, 100); 

	TH1F *hist_Jet_mass_muons = new TH1F("hist_Jet_mass_muons", "Jet_mass_with_muons", 1000, 0, 100); 


	TFile *root_file = TFile::Open("nanoAOD_testFile.root");

	TTreeReader Events_Reader("Events", root_file);


	TTreeReaderValue<Float_t> read_Jet_mass(Events_Reader, "Jet_mass");

	TTreeReaderValue<Int_t> read_Jet_nMuons(Events_Reader, "Jet_nMuons");

	while (Events_Reader.Next()){
		hist_Jet_mass->Fill(*read_Jet_mass);
		if(*read_Jet_nMuons>0){
			hist_Jet_mass_muons->Fill(*read_Jet_mass);
		}
	}

	hist_Jet_mass->Draw();
	hist_Jet_mass_muons->Draw("SAME");
/*
TTree* tree_Events;
root_file->GetObject("Events", tree_Events);


TCanvas* cJet_mass = new TCanvas ("Jet mass");
 

tree_Events->Draw("Jet_mass", "Jet_mass>>10&&Jet_mass<<50");

tree_Events->Draw("Jet_mass", "Jet_mass>>10&&Jet_mass<<50&&Jet_nMuons>>1", "SAME");

root_file->Close()
*/


}
