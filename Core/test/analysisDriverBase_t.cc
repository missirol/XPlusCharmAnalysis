#include <iostream>
#include <chrono>

#include <XPlusCharmAnalysis/Core/interface/AnalysisDriverBase.h>

int main(int argc, char** argv) {
  if (argc == 2) {
    std::string const str(argv[1]);
    if ((str == "-h") or (str == "--help")) {
      std::cout << "analysisDriverBase_t";
      std::cout << " [maxEvents=10]";
      std::cout << " [inputFilePath=root://cms-xrd-global.cern.ch//store/data/Run2016D/SingleMuon/NANOAOD/"
                   "Nano1June2019-v1/40000/09A9474C-D502-7446-940B-129D9F56B01B.root]";
      std::cout << std::endl;
      return 0;
    }
  }

  auto t1(std::chrono::steady_clock::now());

  long long const maxEvents(argc > 1 ? std::stoll(argv[1]) : 10);
  std::string const inputFilePath(argc > 2 ? std::string(argv[2])
                                           : "root://cms-xrd-global.cern.ch//store/data/Run2016D/SingleMuon/NANOAOD/"
                                             "Nano1June2019-v1/40000/09A9474C-D502-7446-940B-129D9F56B01B.root");

  AnalysisDriverBase analyzer;
  analyzer.setVerbosity(11);
  analyzer.init();
  analyzer.setInputTTree(inputFilePath, "Events");

  std::cout << "--------------------------------\n";

  auto t2(std::chrono::steady_clock::now());
  analyzer.process(0, maxEvents);

  std::cout << "--------------------------------\n";

  auto t3(std::chrono::steady_clock::now());

  std::chrono::duration<double> time_diff1(t2 - t1);
  std::chrono::duration<double> time_diff2(t3 - t2);
  std::chrono::duration<double> time_diff3(t3 - t1);

  std::cout << "Time - Setup and Remote Data Access = " << time_diff1.count() << "s\n";
  std::cout << "Time - Analysis of " << analyzer.eventsProcessed() << " Events = " << time_diff2.count() << "s\n";
  std::cout << "Time - Total = " << time_diff3.count() << "s\n";

  std::cout << "--------------------------------\n";

  return 0;
}
