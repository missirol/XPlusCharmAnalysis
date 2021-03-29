{
  #include <fstream>
  #include <iostream>
  TFile *root_file = TFile::Open("nanoAOD_MC_testFile.root");

  TTreeReader Events_Reader("Events", root_file);

  TTreeReaderArray<Int_t> Jet_hadronFlavour(Events_Reader, "Jet_hadronFlavour");
  TTreeReaderArray<UChar_t> GenJet_hadronFlavour(Events_Reader, "GenJet_hadronFlavour");

  std::ofstream out("check_hadronFlav.txt");
  while (Events_Reader.Next()){
    out << "-----" << "\n";
    out << "GenJet_hadronFlavour:\t";
    for (const auto& GenJetFlav : GenJet_hadronFlavour) {
      out << size_t(GenJetFlav) << " ";
    }
    out << "\n";
    out << "Jet_hadronFlavour:   \t";
    for (const auto& JetFlav : Jet_hadronFlavour) {
      out << JetFlav << " ";
    }
    out << "\n";
    out << "-----" << "\n";
  }
  out.close();
}
