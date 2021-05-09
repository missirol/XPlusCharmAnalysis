import os
import numpy as np
import sys

arguments = sys.argv
how_to_execute = "python3 " + __file__ + " <path_to_output_file> <Data/MC>"


pwd = os.getcwd()

try:
  mypath = arguments[1]
except: 
  print("Error: please give a path\n", how_to_execute)
finally:
  print("Path ", mypath, "was given as input")

path = os.path.join(pwd, mypath)


# ----- Current Default config ----- #
is_MC_analysis_          = "true"
with_pileup_reweighting_ = "true"
muon_iso_tightness_      = 0.15
muon_pt_leading_         = 26
muon_pt_subleading_      = 10
muon_eta_                = 2.4
muon_Z_margin_           = 20
elec_iso_tightness_      = 0.15
elec_pt_leading_         = 28
elec_pt_subleading_      = 10
elec_eta_                = 2.4
elec_Z_margin_           = 20
least_jet_Id_            = 1
least_jet_puId_          = 4
jet_pt_cut_              = 15
jet_eta_cut_             = 2.4
deltaR_cut_              = 0.4
genjet_pt_cut_           = 10
genjet_eta_cut_          = 2.4

if arguments[2] == "MC":
  is_MC_analysis_ = "true"
elif arguments[2] == "Data":
  is_MC_analysis_ = "false"
else:
  print("Error: MC or Data argument missing!\n", how_to_execute)

output = np.array(["is_MC_analysis_          = " + str(is_MC_analysis_),
                   "with_pileup_reweighting_ = " + str(with_pileup_reweighting_),
                   "muon_iso_tightness_      = " + str(muon_iso_tightness_),
                   "muon_pt_leading_         = " + str(muon_pt_leading_),
                   "muon_pt_subleading_      = " + str(muon_pt_subleading_),
                   "muon_eta_                = " + str(muon_eta_),
                   "muon_Z_margin_           = " + str(muon_Z_margin_),
                   "elec_iso_tightness_      = " + str(elec_iso_tightness_),
                   "elec_pt_leading_         = " + str(elec_pt_leading_),
                   "elec_pt_subleading_      = " + str(elec_pt_subleading_),
                   "elec_eta_                = " + str(elec_eta_),
                   "elec_Z_margin_           = " + str(elec_Z_margin_),
                   "least_jet_Id_            = " + str(least_jet_Id_),
                   "least_jet_puId_          = " + str(least_jet_puId_),
                   "jet_pt_cut_              = " + str(jet_pt_cut_),
                   "jet_eta_cut_             = " + str(jet_eta_cut_),
                   "deltaR_cut_              = " + str(deltaR_cut_),
                   "genjet_pt_cut_           = " + str(genjet_pt_cut_),
                   "genjet_eta_cut_          = " + str(genjet_eta_cut_) ])



if __name__ == "__main__":
  with open(path, 'w') as file_object:
    for line in output:
      string_line = line + "\n"
      file_object.write(string_line) 
