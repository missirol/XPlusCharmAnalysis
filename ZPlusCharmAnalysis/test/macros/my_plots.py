import ROOT
from ZPlusCharm_Data_v_MC import beautify_rp, my_legend, MC_stack, ratio_plot, lumi_scale_factor, make_rp



def make_hstack(Data_file, MC_files, histo_key_list, scale_facts):

    histos = [Data_file.Get(histo_key_list[0])]
    for i in range(len(MC_files)):
        if i == 0:
            for MC_histo_key in histo_key_list[1:]:
                MC_histo = MC_files[i].Get(MC_histo_key)
                MC_histo.Scale(scale_facts[i])
                histos.append(MC_histo)
        else:
            tmp_histo = ROOT.TH1D()
            for MC_histo_key in histo_key_list[1:]:
                MC_histo = MC_files[i].Get(MC_histo_key)
                MC_histo.Scale(scale_facts[i])
                tmp_histo.Add(MC_histo)
            histos.append(tmp_histo)


    return MC_stack(histos[1:])


if __name__ == "__main__":
    import os
    import sys

    args = sys.argv
    pwd = os.getcwd()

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

    ## write to a new root file ##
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





    ## Jet pt ##
    jet_pt_histo_keys = ["Z_Data_event_Jet_pt",
                         "Z_b_event_Jet_pt",
                         "Z_cc_event_Jet_pt",
                         "Z_c_event_Jet_pt",
                         "Z_light_event_Jet_pt",
                         "Z_none_event_Jet_pt"]



    cnv_jet_pt = ROOT.TCanvas("cnv_jet_pt", "jet_pt")
    cnv_jet_pt.cd()
    hstack = make_hstack(fData, [fMC1, fMC2], jet_pt_histo_keys, [DY_lumi_scale, TTJets_Dileptonic_lumi_scale])
    cnv_jet_pt.Draw()
    #cnv_jet_pt.Print(out_path, "pdf")
    cnv_jet_pt.SaveAs(out_path)


    #fout.Close()
input("close")
