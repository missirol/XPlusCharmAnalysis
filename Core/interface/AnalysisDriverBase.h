#ifndef XPlusCharmAnalysis_Core_AnalysisDriverBase_h
#define XPlusCharmAnalysis_Core_AnalysisDriverBase_h

#include <map>
#include <memory>
#include <string>
#include <vector>
#include <sstream>
#include <stdexcept>
#include <typeinfo>
#include <TFile.h>
#include <TTreeReader.h>
#include <TTreeReaderValue.h>
#include <TTreeReaderArray.h>
#include <TH1D.h>
#include <TH2D.h>

class AnalysisDriverBase {
public:
  explicit AnalysisDriverBase(const std::string& outputFilePath = "", const std::string& outputFileMode = "recreate");
  explicit AnalysisDriverBase(const std::string& tfile,
                              const std::string& ttree,
                              const std::string& outputFilePath,
                              const std::string& outputFileMode = "recreate");
  virtual ~AnalysisDriverBase() {}

  int setInputTTree(const std::string& tfile, const std::string& ttree);

  virtual void init() {}
  virtual void analyze() {}
  virtual void write(TFile&);

  virtual void process(const Long64_t firstEntry = 0, const Long64_t maxEntries = -1);
  virtual void writeToFile(const std::string& output_file, const std::string& output_mode);

  void setOutputFilePath(const std::string& foo) { outputFilePath_ = foo; }
  void setOutputFileMode(const std::string& foo) { outputFileMode_ = foo; }

  void setVerbosity(const int foo) { verbosity_ = foo; }
  int getVerbosity() const { return verbosity_; }

  Long64_t eventsProcessed() const { return eventsProcessed_; }

  bool hasTTreeReaderValue(const std::string& key) const {
    return (map_TTreeReaderValues_.find(key) != map_TTreeReaderValues_.end());
  }
  bool hasTTreeReaderArray(const std::string& key) const {
    return (map_TTreeReaderArrays_.find(key) != map_TTreeReaderArrays_.end());
  }

  template <class T>
  T const* value_ptr(const std::string& key, const bool checkPtr = false) const;
  template <class T>
  TTreeReaderArray<T> const* array_ptr(const std::string& key, const bool checkPtr = false) const;

  virtual void addOption(const std::string& key, const std::string& opt);
  virtual bool hasOption(const std::string& key) const { return (map_options_.find(key) != map_options_.end()); }
  virtual std::string const& getOption(const std::string& key) const;

  bool hasTH1D(const std::string& key) const { return (mapTH1D_.find(key) != mapTH1D_.end()); }
  bool hasTH2D(const std::string& key) const { return (mapTH2D_.find(key) != mapTH2D_.end()); }

protected:
  TFile* theFile_;
  //TTree* analyzedEventsTree_; // added by Lars
  TTree* TestTree_; // added by Lars
  TFile* TestFile_ = new TFile("TestFile.root", "RECREATE"); // added by Lars
  std::unique_ptr<TTreeReader> theReader_;

  std::string outputFilePath_ = "";
  std::string outputFileMode_ = "recreate";

  int verbosity_ = 0;
  Long64_t eventsProcessed_ = 0;

  std::map<std::string, std::unique_ptr<ROOT::Internal::TTreeReaderValueBase>> map_TTreeReaderValues_;
  std::map<std::string, std::unique_ptr<ROOT::Internal::TTreeReaderArrayBase>> map_TTreeReaderArrays_;
  std::map<std::string, std::string> map_options_;

  TH1D* H1(const std::string&);
  TH2D* H2(const std::string&);

  void addTH1D(const std::string&, const std::vector<float>&);
  void addTH2D(const std::string&, const std::vector<float>&, const std::vector<float>&);

  std::map<std::string, std::unique_ptr<TH1D>> mapTH1D_;
  std::map<std::string, std::unique_ptr<TH2D>> mapTH2D_;
  //std::map<std::string, std::unique_ptr<TBranch>> mapBranch_; // added by Lars

  std::vector<std::string> outputKeys_;
  //std::vector<std::string> branchKeys_; // added by Lars
};

template <class T>
T const* AnalysisDriverBase::value_ptr(const std::string& key, const bool checkPtr) const {
  if (not hasTTreeReaderValue(key)) {
    return nullptr;
  }

  auto* ptr(dynamic_cast<TTreeReaderValue<T>*>(map_TTreeReaderValues_.at(key).get()));

  if (not ptr) {
    if (checkPtr) {
      std::ostringstream ss_str;
      ss_str << "value_ptr -- dynamic_cast to \"TTreeReaderValue<" << typeid(T).name() << ">*\" failed for key \""
             << key << "\".";
      throw std::runtime_error(ss_str.str());
    }

    return nullptr;
  }

  return ptr->Get();
}

template <class T>
TTreeReaderArray<T> const* AnalysisDriverBase::array_ptr(const std::string& key, const bool checkPtr) const {
  if (not hasTTreeReaderArray(key)) {
    return nullptr;
  }

  auto* ptr(dynamic_cast<TTreeReaderArray<T>*>(map_TTreeReaderArrays_.at(key).get()));

  if (not ptr) {
    if (checkPtr) {
      std::ostringstream ss_str;
      ss_str << "array_ptr -- dynamic_cast to \"TTreeReaderArray<" << typeid(T).name() << ">*\" failed for key \""
             << key << "\".";
      throw std::runtime_error(ss_str.str());
    }

    return nullptr;
  }

  return ptr;
}

#endif
