import ROOT
import inspect


def beautify_rp(rp, title, x_label, y_label, rp_label):
    c = ROOT.TCanvas(title)
    c.cd()
    rp.Draw()
    rp.GetUpperRefXaxis().SetTitle(x_label)
    rp.GetUpperRefYaxis().SetTitle(y_label)
    rp.GetLowerRefYaxis().SetTitle(rp_label)
    rp.GetLowerRefGraph().SetMaximum(1.4);
    rp.GetLowerRefGraph().SetMinimum(0.6);
    #if len(x_range) != 0:
    #    rp.GetLowerRefGraph().GetXaxis().SetRangeUser(x_range[0], x_range[1])
    rp.Draw()
    c.Update()
    return c
    

def my_legend(histos, x, y, width, height):
    leg = ROOT.TLegend(x, y, width, height)
    for histo in histos:
        leg.AddEntry(histo)
    leg.SetLineWidth(0)
    return leg


def MC_stack(list_of_histos):
    hs = ROOT.THStack()

    color_palett = [860-5, 632+1, 800-3, 820-6, 920+1, 880-3]
    color_alpha = 0.5
    
    for i in range(len(list_of_histos)):
        #print(inspect.getframeinfo(inspect.currentframe()).lineno)
        list_of_histos[i].SetFillColorAlpha(color_palett[i], color_alpha)
        list_of_histos[i].SetMarkerStyle(1)
        list_of_histos[i].SetMarkerColor(color_palett[i])
        list_of_histos[i].SetLineColor(color_palett[i])
        hs.Add(list_of_histos[i])
    return hs

def ratio_plot(data_histo, mc_histo):
    data_max = data_histo.GetMaximum()
    mc_max = mc_histo.GetMaximum()
    plot_max = data_max * 1.1 if data_max > mc_max else mc_max * 1.1
    data_histo.SetMaximum(plot_max)
    mc_histo.SetMaximum(plot_max)
    c = ROOT.TCanvas()
    c.cd()
    rp = ROOT.TRatioPlot(mc_histo, data_histo)
    rp.Draw()
    c.Update()
    return rp

def lumi_scale_factor(n_MC_events, cross_section, data_lumi):
    return data_lumi / (n_MC_events / cross_section)


def make_rp(title, x_label, y_label, rp_label, Data_file, MC_files, histo_key_list, scale_facts):

    histos = [Data_file.Get(histo_key_list[0])]
    for i in range(len(MC_files)):
        if i == 0:
            for MC_histo_key in histo_key_list[1:]:
                MC_histo = MC_files[i].Get(MC_histo_key)
                MC_histo.Scale(scale_facts[i])
                histos.append(MC_histo)
        else:
            tmp_histo = histo_key_list[1]
            for MC_histo_key in histo_key_list[2:]:
                MC_histo = MC_files[i].Get(MC_histo_key)
                tmp_histo.Add(MC_histo)
            tmp_histo.Scale(scale_facts[i])
            histos.append(tmp_histo)


    rp = ratio_plot(histos[0], MC_stack(histos[1:]))
    canv = beautify_rp(rp, title, x_label, y_label, rp_label)
    return canv



## MAIN ##
if __name__ == "__main__":
    import os
    import sys
    args = sys.argv
    pwd = os.getcwd()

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

    ## ratio plot with MC stack ##
    ## Z mass ##
    Z_mass_histo_keys = ["Data_event_Muon_channel_Z_mass",
                         "b_event_Muon_channel_Z_mass",
                         "cc_event_Muon_channel_Z_mass",
                         "c_event_Muon_channel_Z_mass",
                         "light_event_Muon_channel_Z_mass",
                         "none_event_Muon_channel_Z_mass"]
    Z_mass_canv = make_rp("Z mass", "mass /GeV", "amount of muon pairs", "MC/Data", fData, [fMC1, fMC2], Z_mass_histo_keys, [DY_lumi_scale, TTJets_Dileptonic_lumi_scale])
    Z_mass_canv.Print(out_path+"(", "pdf")

    ## Z pt ##
    Z_pt_histo_keys = ["Data_event_Muon_channel_Z_pt",
                         "b_event_Muon_channel_Z_pt",
                         "cc_event_Muon_channel_Z_pt",
                         "c_event_Muon_channel_Z_pt",
                         "light_event_Muon_channel_Z_pt",
                         "none_event_Muon_channel_Z_pt"]
    Z_pt_canv = make_rp("Z p_{T}", "p_{T} /GeV", "amount of muon pairs", "MC/Data", fData, [fMC1, fMC2], Z_pt_histo_keys, [DY_lumi_scale, TTJets_Dileptonic_lumi_scale])
    Z_pt_canv.Print(out_path, "pdf")

    ## Z eta ##
    Z_eta_histo_keys = ["Data_event_Muon_channel_Z_eta",
                         "b_event_Muon_channel_Z_eta",
                         "cc_event_Muon_channel_Z_eta",
                         "c_event_Muon_channel_Z_eta",
                         "light_event_Muon_channel_Z_eta",
                         "none_event_Muon_channel_Z_eta"]
    Z_eta_canv = make_rp("Z \eta", "\eta", "amount of muon pairs", "MC/Data", fData, [fMC1, fMC2], Z_eta_histo_keys, [DY_lumi_scale, TTJets_Dileptonic_lumi_scale])
    Z_eta_canv.Print(out_path, "pdf")

    ## Z phi ##
    Z_phi_histo_keys = ["Data_event_Muon_channel_Z_phi",
                         "b_event_Muon_channel_Z_phi",
                         "cc_event_Muon_channel_Z_phi",
                         "c_event_Muon_channel_Z_phi",
                         "light_event_Muon_channel_Z_phi",
                         "none_event_Muon_channel_Z_phi"]
    Z_phi_canv = make_rp("Z \phi", "\phi", "amount of muon pairs", "MC/Data", fData, [fMC1, fMC2], Z_phi_histo_keys, [DY_lumi_scale, TTJets_Dileptonic_lumi_scale])
    Z_phi_canv.Print(out_path, "pdf")

    ## Jet mass ##
    jet_mass_histo_keys = ["Z_Data_event_Jet_mass",
                         "Z_b_event_Jet_mass",
                         "Z_cc_event_Jet_mass",
                         "Z_c_event_Jet_mass",
                         "Z_light_event_Jet_mass",
                         "Z_none_event_Jet_mass"]
    jet_mass_canv = make_rp("jet mass", "mass /GeV", "amount of jets", "MC/Data", fData, [fMC1, fMC2], jet_mass_histo_keys, [DY_lumi_scale, TTJets_Dileptonic_lumi_scale])
    jet_mass_canv.Print(out_path, "pdf")

    ## Jet pt ##
    jet_pt_histo_keys = ["Z_Data_event_Jet_pt",
                         "Z_b_event_Jet_pt",
                         "Z_cc_event_Jet_pt",
                         "Z_c_event_Jet_pt",
                         "Z_light_event_Jet_pt",
                         "Z_none_event_Jet_pt"]
    jet_pt_canv = make_rp("jet p_{T}", "p_{T} /GeV", "amount of jets", "MC/Data", fData, [fMC1, fMC2], jet_pt_histo_keys, [DY_lumi_scale, TTJets_Dileptonic_lumi_scale])
    jet_pt_canv.Print(out_path, "pdf")

    ## Jet eta ##
    jet_eta_histo_keys = ["Z_Data_event_Jet_eta",
                         "Z_b_event_Jet_eta",
                         "Z_cc_event_Jet_eta",
                         "Z_c_event_Jet_eta",
                         "Z_light_event_Jet_eta",
                         "Z_none_event_Jet_eta"]
    jet_eta_canv = make_rp("jet \eta", "\eta", "amount of jets", "MC/Data", fData, [fMC1, fMC2], jet_eta_histo_keys, [DY_lumi_scale, TTJets_Dileptonic_lumi_scale])
    jet_eta_canv.Print(out_path, "pdf")

    ## Jet phi ##
    jet_phi_histo_keys = ["Z_Data_event_Jet_phi",
                         "Z_b_event_Jet_phi",
                         "Z_cc_event_Jet_phi",
                         "Z_c_event_Jet_phi",
                         "Z_light_event_Jet_phi",
                         "Z_none_event_Jet_phi"]
    jet_phi_canv = make_rp("jet \phi", "\phi", "amount of jets", "MC/Data", fData, [fMC1, fMC2], jet_phi_histo_keys, [DY_lumi_scale, TTJets_Dileptonic_lumi_scale])
    jet_phi_canv.Print(out_path+")", "pdf")






    #fout.Close()

    input("close")

