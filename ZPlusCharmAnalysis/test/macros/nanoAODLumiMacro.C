//#include <iostream>

//void nanoAODLumiMacro {
{
    char file_name[] = "nanoAOD_testFile.root";
    TFile *root_file = TFile::Open(file_name);

	TTreeReader Events_Reader("Events", root_file);


	TTreeReaderValue<unsigned int> read_run(Events_Reader, "run");

	TTreeReaderValue<unsigned int> read_luminosityBlock(Events_Reader, "luminosityBlock");
    std::vector<unsigned int> vec_run;
    std::vector<unsigned int> vec_lumiBlock;
    std::vector<std::vector<std::vector<unsigned int>>> vec_run_lumi;
	while (Events_Reader.Next()){
      vec_run.push_back(*read_run);
      vec_lumiBlock.push_back(*read_luminosityBlock);
	}
    std::cout << "vec_run size: " << vec_run.size() << "\t" << "vec_lumiBlock size: " << vec_lumiBlock.size() << std::endl;

    std::vector<unsigned int>tmp_vec_run {vec_run[0]};
    std::vector<unsigned int>tmp_vec_lumi {vec_lumiBlock[0]};
    std::vector<std::vector<unsigned int>> tmp_vec_lumi_blocks;

    for(size_t run_entry = 0; run_entry < vec_run.size(); ++run_entry) {
      if(vec_run[run_entry] != tmp_vec_run.back()){
        tmp_vec_lumi_blocks.push_back(tmp_vec_lumi);
        tmp_vec_run.push_back(vec_run[run_entry]);
        tmp_vec_lumi.clear();
        tmp_vec_lumi.push_back(vec_lumiBlock[run_entry]);
      } else {
        tmp_vec_lumi.push_back(vec_lumiBlock[run_entry]);
      }
      if(run_entry == vec_run.size()-1) {
        tmp_vec_lumi_blocks.push_back(tmp_vec_lumi);
        
      }
    }
    std::cout << "tmp_vec_run size: " << tmp_vec_run.size() << "\t" << "tmp_vec_lumi_blocks size: " << tmp_vec_lumi_blocks.size() << std::endl;
    std::ofstream json_file;
    std::string tmp_file_name = file_name; 
    std::string name_ending = ".json";
    std::string json_name = tmp_file_name + name_ending;
    json_file.open(json_name);
    json_file << "{";
    for(size_t i = 0; i < tmp_vec_run.size(); ++i) {
      json_file << "\"" << tmp_vec_run[i] << "\"" << ": [";
      int first_lumi = tmp_vec_lumi_blocks[i][0];
      int last_lumi = tmp_vec_lumi_blocks[i][0];
      for(size_t j = 0; j < tmp_vec_lumi_blocks[i].size(); ++j) {
        int this_lumi = tmp_vec_lumi_blocks[i][j];
        if(tmp_vec_lumi_blocks[i][j+1] - this_lumi > 1) {
          last_lumi = this_lumi;
          json_file << "[" << first_lumi << ", " << last_lumi << "]";
          if(j != tmp_vec_lumi_blocks[i].size()-1) {
            json_file << ", ";
          }
          first_lumi = tmp_vec_lumi_blocks[i][j+1];
        } else {
          last_lumi = this_lumi;
        }
      }
      
      if(i == tmp_vec_run.size()-1) {
        json_file << "]";
      } else {
        json_file << "]," << "\n";
      }
    }
    json_file << "}";
    json_file.close();
}
