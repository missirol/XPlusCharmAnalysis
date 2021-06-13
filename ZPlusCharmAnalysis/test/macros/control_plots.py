import ROOT
from ZPlusCharm_Data_v_MC import lumi_scale_factor
from my_plots import *
from colorama import Fore, Back, Style


def get_color_palett():
    #color_palett = [860-5, 632+1, 800-3, 820-6, 920+1, 880-3]
    light_color = ROOT.kSpring-6
    c_color = ROOT.kOrange-3
    cc_color = ROOT.kRed+1
    b_color = ROOT.kAzure-5
    none_color = ROOT.kGray+1
    tt_color = ROOT.kViolet-3
    return [tt_color, light_color, none_color, b_color, cc_color, c_color]

def standard_muon_plots(add_info, data_file, dy_file, bg_mc_files, dy_scale, bg_mc_scales, out_path):
    color_palett = get_color_palett()

    # common strings
    boson = "Z"
    event_flavours = ["Data", "light", "none", "b", "cc", "c"]
    channel = "MuCh"

    observables = ["pt", "eta"]

    objects = ["lepton1", "lepton2", "Z"]
    for obj in objects:
        ## Z mass
        if obj == "Z":
            keys = []
            for evt_flav in event_flavours:
                key_name = "{0}_{1}_{2}_{3}_{4}_{5}".format(boson, evt_flav, channel, add_info, obj, "mass")
                keys.append(key_name)

            histos = get_histos(keys, data_file, dy_file, bg_mc_files, dy_scale, bg_mc_scales)

            make_my_rp("{0} {1} - {2}".format(obj, "mass", add_info), 
                       "{0} {1}".format("mass", "/GeV"), 
                       "amount of {0}s".format(obj), 
                       "Data/MC", histos, 
                       color_palett, out_path)
        ## other observables (pt, eta)
        for obs in observables:
            keys = []
            for evt_flav in event_flavours:
                key_name = "{0}_{1}_{2}_{3}_{4}_{5}".format(boson, evt_flav, channel, add_info, obj, obs)
                keys.append(key_name)

            histos = get_histos(keys, data_file, dy_file, bg_mc_files, dy_scale, bg_mc_scales)

            unit = "/GeV" if obs == "pt" else ""
            make_my_rp("{0} {1} - {2}".format(obj, obs, add_info), 
                       "{0} {1}".format(obs, unit), 
                       "amount of {0}s".format(obj), 
                       "Data/MC", histos, 
                       color_palett, out_path)

def Muon_control_plots(data_file, dy_file, bg_mc_files, dy_scale, bg_mc_scales, out_path):
    ## without any jet requirements
    ## after jet selection with njet>1
    ## with only central jet passing c-tagging
    stages = ["after_Z_mass_window", "after_jet_cuts", "c_tagged_jets"]
    for stage in stages:
        standard_muon_plots(stage, data_file, dy_file, bg_mc_files, dy_scale, bg_mc_scales, out_path)

def standard_jet_plots(add_info, data_file, dy_file, bg_mc_files, dy_scale, bg_mc_scales, out_path):
    color_palett = get_color_palett()

    # common strings
    boson = "Z"
    event_flavours = ["Data", "light", "none", "b", "cc", "c"]
    channel = "MuCh"

    observables = ["pt", "eta"]
    obj = "jet"
    for obs in observables:
        keys = []
        for evt_flav in event_flavours:
            key_name = "{0}_{1}_{2}_{3}_{4}_{5}".format(boson, evt_flav, channel, add_info, obj, obs)
            keys.append(key_name)

        histos = get_histos(keys, data_file, dy_file, bg_mc_files, dy_scale, bg_mc_scales)

        unit = "/GeV" if obs == "pt" else ""
        make_my_rp("{0} {1} - {2}".format(obj, obs, add_info), 
                   "{0} {1}".format(obs, unit), 
                   "amount of {0}s".format(obj), 
                   "Data/MC", histos, 
                   color_palett, out_path)
    
def Jet_control_plots(data_file, dy_file, bg_mc_files, dy_scale, bg_mc_scales, out_path):
    ## after all selections, leading jet only
    ## only leading c-tagged jet
    stages = ["leading_jet", "leading_c_tagged_jet"]
    for stage in stages:
        standard_jet_plots(stage, data_file, dy_file, bg_mc_files, dy_scale, bg_mc_scales, out_path)

def Print_event_yields(fData, fMC1, fMC2, DY_lumi_scale, TTJets_Dileptonic_lumi_scale):
    boson = "Z"
    MC_flavs = ["light", "none", "b", "cc", "c"]
    ch = "MuCh"
    stages = ["after_Z_mass_window", "after_jet_cuts", "c_tagged_jets"]
    obj = "Z"
    obs = "phi"

    s = "{0}_{1}_{2}_{3}_{4}_{5}"
    N_entries = { "any": { "data": fData.Get(s.format(boson,"Data",ch,stages[0],obj,obs)).GetEntries(),
                             "dy": sum([fMC1.Get(s.format(boson,flav,ch,stages[0],obj,obs)).GetEntries() for flav in MC_flavs]),
                             "tt": sum([fMC2.Get(s.format(boson,flav,ch,stages[0],obj,obs)).GetEntries() for flav in MC_flavs])},
                  "jet": { "data": fData.Get(s.format(boson,"Data",ch,stages[1],obj,obs)).GetEntries(),
                             "dy": sum([fMC1.Get(s.format(boson,flav,ch,stages[1],obj,obs)).GetEntries() for flav in MC_flavs]),
                             "tt": sum([fMC2.Get(s.format(boson,flav,ch,stages[1],obj,obs)).GetEntries() for flav in MC_flavs])},
                  "tag": { "data": fData.Get(s.format(boson,"Data",ch,stages[2],obj,obs)).GetEntries(),
                             "dy": sum([fMC1.Get(s.format(boson,flav,ch,stages[2],obj,obs)).GetEntries() for flav in MC_flavs]),
                             "tt": sum([fMC2.Get(s.format(boson,flav,ch,stages[2],obj,obs)).GetEntries() for flav in MC_flavs])}}

    print(Fore.YELLOW + '')

    column0, column1, column2, column3 = 7, 7, 9, 9
    f = '| {0:<%d} | {1:>%d} | {2:>%d} | {3:>%d} |' % (column0, column1, column2, column3)
    separator_line = "| " + "-"*(column0)+" | "+"-"*(column1)+" | "+"-"*(column2)+" | "+"-"*(column3) + " |"

    print(f.format("", "Data", "Drell-Yan", "tt dilept"))
    print(separator_line)

    print(f.format("Z",N_entries["any"]["data"], round(N_entries["any"]["dy"]*DY_lumi_scale,2), round(N_entries["any"]["tt"]*TTJets_Dileptonic_lumi_scale,2)))
    print(f.format("Z+jet",N_entries["jet"]["data"], round(N_entries["jet"]["dy"]*DY_lumi_scale,2), round(N_entries["jet"]["tt"]*TTJets_Dileptonic_lumi_scale,2)))
    print(f.format("Z+c-jet",N_entries["tag"]["data"], round(N_entries["tag"]["dy"]*DY_lumi_scale,2), round(N_entries["tag"]["tt"]*TTJets_Dileptonic_lumi_scale,2)))

    N_entries_DY_any = [fMC1.Get(s.format(boson,flav,ch,stages[0],obj,obs)).GetEntries()*DY_lumi_scale for flav in MC_flavs] 
    N_entries_DY_jet = [fMC1.Get(s.format(boson,flav,ch,stages[1],obj,obs)).GetEntries()*DY_lumi_scale for flav in MC_flavs] 
    N_entries_DY_tag = [fMC1.Get(s.format(boson,flav,ch,stages[2],obj,obs)).GetEntries()*DY_lumi_scale for flav in MC_flavs] 
    N_entries_DY = [N_entries_DY_any, N_entries_DY_jet, N_entries_DY_tag]
    labels = ["w/o jet requirements", "with good jets", "with good c-jets"]
    
    column0, column1, column2, column3, column4, column5 = 20, 9, 9, 9, 9, 9
    f = '| {0:<%d} | {1:>%d} | {2:>%d} | {3:>%d} | {4:>%d} | {5:>%d} |' % (column0, column1, column2, column3, column4, column5)
    separator_line = "| " + "-"*(column0)+" | "+"-"*(column1)+" | "+"-"*(column2)+" | "+"-"*(column3)+" | "+"-"*(column4)+" | "+"-"*(column5) + " |"
    
    print(Fore.GREEN + '')
    
    print(f.format("Drell-Yan events", "light", "none", "b", "cc", "c"))
    print(separator_line)
    for N in N_entries_DY:
        print(f.format(labels[N_entries_DY.index(N)], round(N[0],2), round(N[1],2), round(N[2],2), round(N[3],2), round(N[4],2)))
    print(Style.RESET_ALL)
    
if __name__ == "__main__":
    import os
    import sys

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
    n_MC_events_DYToLL = fMC1.Get("eventsProcessed").GetEntries() #1206474 # for one file
    DY_lumi_scale = lumi_scale_factor(n_MC_events_DYToLL, DY_cross_section, DY_Data_Lumi)


    TTJets_cross_section = 831.76 # in pb
    n_MC_events_TTJets = fMC2.Get("eventsProcessed").GetEntries()#884637 # for one file
    TTJets_lumi_scale = lumi_scale_factor(n_MC_events_TTJets, TTJets_cross_section, DY_Data_Lumi)

    BR_tt_full_hadr = 0.457
    BR_tt_lept_jets = 0.438
    BR_tt_dilept_jets = 0.105

    TTJets_Dileptonic_xsec = TTJets_cross_section * BR_tt_dilept_jets # in pb
    n_MC_events_TTJets_Dileptonic = fMC2.Get("eventsProcessed").GetEntries()#719178
    TTJets_Dileptonic_lumi_scale = lumi_scale_factor(n_MC_events_TTJets_Dileptonic, TTJets_Dileptonic_xsec, DY_Data_Lumi)

    #print("############################")
    #print("## Data lumi (1/pb):\t", DY_Data_Lumi)
    #print("#### Lumi scale factors ####")
    #print("## DY:\t", DY_lumi_scale)
    #print("## tt dilept:\t", TTJets_Dileptonic_lumi_scale)
    #print("############################")




    ### Plots ###

    ## init multipage PDF ##
    c1 = ROOT.TCanvas("c1")
    c1.cd()
    c1.Print(out_path+"(", "pdf")

    Muon_control_plots(fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale], out_path)
    Jet_control_plots(fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale], out_path)

    ## close multipage PDF ##
    c2 = ROOT.TCanvas("c2")
    c2.cd()
    c2.Print(out_path+")", "pdf")
    print("Output file:", out_path)


    ## Event yields ##
    #boson = "Z"
    #MC_flavs = ["light", "none", "b", "cc", "c"]
    #ch = "MuCh"
    #stages = ["after_Z_mass_window", "after_jet_cuts", "c_tagged_jets"]
    #obj = "Z"
    #obs = "phi"

    #s = "{0}_{1}_{2}_{3}_{4}_{5}"
    #N_entries = { "any": { "data": fData.Get(s.format(boson,"Data",ch,stages[0],obj,obs)).GetEntries(),
    #                         "dy": sum([fMC1.Get(s.format(boson,flav,ch,stages[0],obj,obs)).GetEntries() for flav in MC_flavs]),
    #                         "tt": sum([fMC2.Get(s.format(boson,flav,ch,stages[0],obj,obs)).GetEntries() for flav in MC_flavs])},
    #              "jet": { "data": fData.Get(s.format(boson,"Data",ch,stages[1],obj,obs)).GetEntries(),
    #                         "dy": sum([fMC1.Get(s.format(boson,flav,ch,stages[1],obj,obs)).GetEntries() for flav in MC_flavs]),
    #                         "tt": sum([fMC2.Get(s.format(boson,flav,ch,stages[1],obj,obs)).GetEntries() for flav in MC_flavs])},
    #              "tag": { "data": fData.Get(s.format(boson,"Data",ch,stages[2],obj,obs)).GetEntries(),
    #                         "dy": sum([fMC1.Get(s.format(boson,flav,ch,stages[2],obj,obs)).GetEntries() for flav in MC_flavs]),
    #                         "tt": sum([fMC2.Get(s.format(boson,flav,ch,stages[2],obj,obs)).GetEntries() for flav in MC_flavs])}}


    #print(Fore.YELLOW + '')

    #column0, column1, column2, column3 = 7, 7, 9, 9
    #f = '{0:<%d} | {1:>%d} | {2:>%d} | {3:>%d}' % (column0, column1, column2, column3)
    #separator_line = "-"*(column0+1)+"+"+"-"*(column1+2)+"+"+"-"*(column2+2)+"+"+"-"*(column3+1)

    #print(f.format("", "Data", "Drell-Yan", "tt dilept"))
    #print(separator_line)
    #print(separator_line)

    #print(f.format("Z",N_entries["any"]["data"], round(N_entries["any"]["dy"]*DY_lumi_scale,2), round(N_entries["any"]["tt"]*TTJets_Dileptonic_lumi_scale,2)))
    #print(f.format("Z+jet",N_entries["jet"]["data"], round(N_entries["jet"]["dy"]*DY_lumi_scale,2), round(N_entries["jet"]["tt"]*TTJets_Dileptonic_lumi_scale,2)))
    #print(f.format("Z+c-jet",N_entries["tag"]["data"], round(N_entries["tag"]["dy"]*DY_lumi_scale,2), round(N_entries["tag"]["tt"]*TTJets_Dileptonic_lumi_scale,2)))


    #print(Style.RESET_ALL)

    #fout.Close()
    #input("close")
