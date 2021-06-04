import ROOT
from ZPlusCharm_Data_v_MC import lumi_scale_factor
from control_plots import Print_event_yields
    
if __name__ == "__main__":
    import os
    import sys
    from colorama import Fore, Back, Style

    args = sys.argv
    pwd = os.getcwd()

    ROOT.gROOT.SetBatch()
    ROOT.gErrorIgnoreLevel = 6001


    ## load data and MC files ##
    Data_path = os.path.join(pwd, args[1])
    Data_fname = os.path.split(args[1])[:-5]
    fData = ROOT.TFile(Data_path)
    print("Data_file:\t", Data_path)

    MC1_path = os.path.join(pwd, args[2])
    MC1_fname = os.path.split(args[2])[:-5]
    fMC1 = ROOT.TFile(MC1_path)
    print("MC1 file:\t", MC1_path)

    MC2_path = os.path.join(pwd, args[3])
    MC2_fname = os.path.split(args[3])[:-5]
    fMC2 = ROOT.TFile(MC2_path)
    print("MC2 file:\t", MC2_path)

    ## output file file ##
    out_path = os.path.join(pwd, args[-1])
    print("output path:\t", out_path)
    #fout = ROOT.TFile(out_path, 'RECREATE')


    ## Lumi scale factor ##
    DY_Data_Lumi = 49936600.918724045 # in 1/ub
    DY_Data_Lumi = DY_Data_Lumi / 1000000 # in 1/pb

    DY_cross_section = 5765.4 # in pb
    n_MC_events_DYToLL = 1206474 # for one file
    DY_lumi_scale = lumi_scale_factor(n_MC_events_DYToLL, DY_cross_section, DY_Data_Lumi)


    TTJets_cross_section = 831.76 # in pb
    n_MC_events_TTJets = 884637 # for one file
    TTJets_lumi_scale = lumi_scale_factor(n_MC_events_TTJets, TTJets_cross_section, DY_Data_Lumi)

    BR_tt_full_hadr = 0.457
    BR_tt_lept_jets = 0.438
    BR_tt_dilept_jets = 0.105

    TTJets_Dileptonic_xsec = TTJets_cross_section * BR_tt_dilept_jets # in pb
    n_MC_events_TTJets_Dileptonic = 719178
    TTJets_Dileptonic_lumi_scale = lumi_scale_factor(n_MC_events_TTJets_Dileptonic, TTJets_Dileptonic_xsec, DY_Data_Lumi)

    print("\n")
    print("Data lumi (1/pb):", DY_Data_Lumi, "\n")
    print("Lumi scale factors:")
    print("DY:", DY_lumi_scale)
    print("tt dilept:", TTJets_Dileptonic_lumi_scale)
    
    ## Event yields ##
    Print_event_yields(fData, fMC1, fMC2, DY_lumi_scale, TTJets_Dileptonic_lumi_scale)