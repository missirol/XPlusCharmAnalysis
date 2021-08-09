#include <string>

#include <TFile.h>
#include <TH1F.h>
#include <TTreeReader.h>
#include <TTreeReaderValue.h>
#include <TFile.h>
#include <TFile.h>
void GetNTrueInt_plot(std::string input, std::string output)
{

  TH1F *nTrueInt_hist = new TH1F("nTrueInt_hist", "Pileup_nTrueInt", 100, 0, 100); 

  TFile *root_file = TFile::Open(input.c_str());

  TTreeReader Events_Reader("Events", root_file);


  TTreeReaderValue<Float_t> read_nTrueInt(Events_Reader, "Pileup_nTrueInt");

  while (Events_Reader.Next()){
            nTrueInt_hist->Fill(*read_nTrueInt);
              }

  nTrueInt_hist->SaveAs(output.c_str());

}
