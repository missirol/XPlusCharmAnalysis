#include <iostream>
void show_object_keys () {
  std::string file_name;
  std::cin >> file_name;
  TFile *_file0 = TFile::Open(file_name.c_str());

  for( TObject* keyAsObj : *_file0->GetListOfKeys()) { auto key = dynamic_cast<TKey*>(keyAsObj); std::cout << "key name: " << key->GetName() << " Type: " << key->GetClassName() << std::endl;}
}