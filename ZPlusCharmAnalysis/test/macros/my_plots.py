import ROOT
from ZPlusCharm_Data_v_MC import lumi_scale_factor


def make_my_rp(title, x_label, y_label, rp_label, histos, color_palett, path):
    color_alpha = 0.5

    c_rp = ROOT.TCanvas(title)
    c_rp.cd()
    c_rp.Clear()

    hs = ROOT.THStack(title + "_MC_stack", title + "_MC_stack")
    for i in range(len(histos)):
        if i == 0: continue

        tmp_hist = histos[i]#.Clone("tmp_hist")

        tmp_hist.SetFillColorAlpha(color_palett[i-1], color_alpha)
        tmp_hist.SetMarkerStyle(1)
        tmp_hist.SetMarkerColor(color_palett[i-1])
        tmp_hist.SetLineColor(color_palett[i-1])

        hs.Add(tmp_hist)

    data_hist = histos[0]#.Clone("data_hist")
    data_hist.SetMarkerColor(ROOT.kBlack)
    data_hist.SetLineColor(ROOT.kBlack)

    data_max = data_hist.GetMaximum()
    mc_max = hs.GetMaximum()
    plot_max = data_max * 1.1 if data_max > mc_max else mc_max * 1.1
    data_hist.SetMaximum(plot_max)
    hs.SetMaximum(plot_max)

    hs.SetTitle(title)

    rp = ROOT.TRatioPlot(hs, data_hist)
    rp.Draw()
    rp.GetUpperRefXaxis().SetTitle(x_label)
    rp.GetUpperRefYaxis().SetTitle(y_label)
    rp.GetLowerRefYaxis().SetTitle(rp_label)
    rp.GetLowerRefGraph().SetMaximum(1.4);
    rp.GetLowerRefGraph().SetMinimum(0.6);
    rp.Draw()

    legend = ROOT.TLegend()
    legend.SetHeader(title)
    leg_entries = ["Data", "DY b event", "DY cc event", "DY c event", "DY light event", "DY none event", "ttbar dileptonic"]
    for i in range(len(histos)):
        legend.AddEntry(histos[i], leg_entries[i])
    legend.SetFillColor(0)
    legend.Draw("same")

    c_rp.Update()
    #c_rp.SaveAs(path[:-4] + title + ".pdf")
    c_rp.Print(path, "pdf")


def get_Jet_histos(variable, data_file, dy_file, bg_mc_files, dy_scale, bg_mc_scales):
    keys = ["Z_Data_event_Jet_" + variable,
            "Z_b_event_Jet_" + variable,
            "Z_cc_event_Jet_" + variable,
            "Z_c_event_Jet_" + variable,
            "Z_light_event_Jet_" + variable,
            "Z_none_event_Jet_" + variable]

    output_histos = [data_file.Get(keys[0])]


    for key in keys[1:]:
        tmp_dy_hist = dy_file.Get(key)
        tmp_dy_hist.Scale(dy_scale)
        output_histos.append(tmp_dy_hist)

    for i in range(len(bg_mc_files)):
        tmp_bg_hist = bg_mc_files[i].Get(keys[1])
        for key in keys[2:]:
            tmp_bg_hist = tmp_bg_hist + bg_mc_files[i].Get(key)
        tmp_bg_hist.Scale(bg_mc_scales[i])
        output_histos.append(tmp_bg_hist)

    return output_histos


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



    ### Plots ###
    #color_palett = [860-5, 632+1, 800-3, 820-6, 920+1, 880-3]
    color_palett = [ROOT.kAzure-5, ROOT.kRed+1, ROOT.kOrange-3, ROOT.kSpring-6, ROOT.kGray+1, ROOT.kViolet-3]

    c1 = ROOT.TCanvas("c1")
    c1.cd()
    c1.Print(out_path+"(", "pdf")

    Jet_mass_histos = get_Jet_histos("mass", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("reco jet mass", "mass /GeV", "amount of jets", "MC/Data", Jet_mass_histos, color_palett, out_path)

    Jet_pt_histos = get_Jet_histos("pt", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("reco jet pt", "pt /GeV", "amount of jets", "MC/Data", Jet_pt_histos, color_palett, out_path)

    Jet_eta_histos = get_Jet_histos("eta", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("reco jet eta", "#eta", "amount of jets", "MC/Data", Jet_eta_histos, color_palett, out_path)

    Jet_phi_histos = get_Jet_histos("phi", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("reco jet pt", "#phi", "amount of jets", "MC/Data", Jet_phi_histos, color_palett, out_path)

    c2 = ROOT.TCanvas("c2")
    c2.cd()
    c2.Print(out_path+")", "pdf")

    #fout.Close()
input("close")
