#include <iostream>
#include <chrono>

#include <XPlusCharmAnalysis/Core/interface/AnalysisDriverBase.h>

int main(int argc, char** argv){
  auto t1(std::chrono::steady_clock::now());

  AnalysisDriverBase analyzer;
  analyzer.setVerbosity(11);
  analyzer.init();
  analyzer.setInputTTree("root://cms-xrd-global.cern.ch//store/data/Run2016D/SingleMuon/NANOAOD/Nano1June2019-v1/40000/09A9474C-D502-7446-940B-129D9F56B01B.root", "Events");
  auto t2(std::chrono::steady_clock::now());

  auto const skipEvents(0), maxEvents(-1);
  analyzer.process(skipEvents, maxEvents);
  auto t3(std::chrono::steady_clock::now());

  std::chrono::duration<double> time_diff1(t2-t1);
  std::chrono::duration<double> time_diff2(t3-t2);
  std::chrono::duration<double> time_diff3(t3-t1);

  std::cout << "Time - Setup and Remote Data Access = " << time_diff1.count() << "s\n";
  std::cout << "Time - Analysis of " << analyzer.eventsProcessed() << " Events = " << time_diff2.count() << "s\n";
  std::cout << "Time - Total = " << time_diff3.count() << "s\n";

  return 0;
}
