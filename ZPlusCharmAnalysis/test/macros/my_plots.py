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
    ## inverte ratio plot
    for i in range(rp.GetLowerRefGraph().GetN()):
        y_val = rp.GetLowerRefGraph().GetPointY(i)
        y_val = 1/y_val if y_val != 0 else 0
        rp.GetLowerRefGraph().SetPointY(i, y_val)

    rp.Draw()
    
    legend_x = 0.695
    legend_y = 0.725
    legend_width = 0.2
    legend_height = 0.2
    
    legend = ROOT.TLegend(legend_x, legend_y, legend_x + legend_width, legend_y + legend_height)
    legend.SetHeader(title)
    leg_entries = ["Data", "ttbar dileptonic", "DY light event", "DY none event", "DY b event", "DY cc event", "DY c event"]
    for i in range(len(histos)-1, -1, -1):
        legend.AddEntry(histos[i], leg_entries[i])
    legend.SetFillColor(0)
    legend.Draw("same")

    c_rp.Update()
    #c_rp.SaveAs(path[:-4] + title + ".pdf")
    c_rp.Print(path, "pdf")

    ## second plot with log scale on y axis ##
    c_rp_log = ROOT.TCanvas(title+"_log")
    c_rp_log.cd()
    c_rp_log.Clear()
    ROOT.gPad.SetLogy()
    hs.SetMinimum(0.1)
    rp.Draw()
    legend.Draw("same")
    c_rp_log.Update()
    c_rp_log.Print(path, "pdf")

def get_integrals(histos, xlow, xhigh):
    integral_list = []
    binlow = histos[0].FindBin(xlow)
    binhigh = histos[0].FindBin(xhigh)

    for hist in histos:
        tmp_integral = hist.Integral(binlow, binhigh)
        integral_list.append(tmp_integral)

    return integral_list

def get_histos(keys, data_file, dy_file, bg_mc_files, dy_scale, bg_mc_scales):

    output_histos = [data_file.Get(keys[0])]


    for i in range(len(bg_mc_files)):
        tmp_bg_hist = bg_mc_files[i].Get(keys[1])
        for key in keys[2:]:
            tmp_bg_hist = tmp_bg_hist + bg_mc_files[i].Get(key)
        tmp_bg_hist.Scale(bg_mc_scales[i])
        output_histos.append(tmp_bg_hist)

    for key in keys[1:]:
        tmp_dy_hist = dy_file.Get(key)
        tmp_dy_hist.Scale(dy_scale)
        output_histos.append(tmp_dy_hist)

    return output_histos

def get_Z_histos(variable, data_file, dy_file, bg_mc_files, dy_scale, bg_mc_scales):
    keys = ["Data_event_Muon_channel_Z_" + variable,
            "light_event_Muon_channel_Z_" + variable,
            "none_event_Muon_channel_Z_" + variable,
            "b_event_Muon_channel_Z_" + variable,
            "cc_event_Muon_channel_Z_" + variable,
            "c_event_Muon_channel_Z_" + variable]
    output_histos = get_histos(keys, data_file, dy_file, bg_mc_files, dy_scale, bg_mc_scales)
    return output_histos

def get_Jet_histos(variable, data_file, dy_file, bg_mc_files, dy_scale, bg_mc_scales):
    keys = ["Z_Data_event_Jet_" + variable,
            "Z_light_event_Jet_" + variable,
            "Z_none_event_Jet_" + variable,
            "Z_b_event_Jet_" + variable,
            "Z_cc_event_Jet_" + variable,
            "Z_c_event_Jet_" + variable]
    output_histos = get_histos(keys, data_file, dy_file, bg_mc_files, dy_scale, bg_mc_scales)
    return output_histos

def get_DeepCSV_c_Jet_histos(variable, data_file, dy_file, bg_mc_files, dy_scale, bg_mc_scales):
    keys = ["Z_Data_event_Jet_DeepCSV_tag_c_" + variable,
            "Z_light_event_Jet_DeepCSV_tag_c_" + variable,
            "Z_none_event_Jet_DeepCSV_tag_c_" + variable,
            "Z_b_event_Jet_DeepCSV_tag_c_" + variable,
            "Z_cc_event_Jet_DeepCSV_tag_c_" + variable,
            "Z_c_event_Jet_DeepCSV_tag_c_" + variable]
    output_histos = get_histos(keys, data_file, dy_file, bg_mc_files, dy_scale, bg_mc_scales)
    return output_histos

def get_DeepFlav_c_Jet_histos(variable, data_file, dy_file, bg_mc_files, dy_scale, bg_mc_scales):
    keys = ["Z_Data_event_Jet_DeepFlav_tag_c_" + variable,
            "Z_light_event_Jet_DeepFlav_tag_c_" + variable,
            "Z_none_event_Jet_DeepFlav_tag_c_" + variable,
            "Z_b_event_Jet_DeepFlav_tag_c_" + variable,
            "Z_cc_event_Jet_DeepFlav_tag_c_" + variable,
            "Z_c_event_Jet_DeepFlav_tag_c_" + variable]
    output_histos = get_histos(keys, data_file, dy_file, bg_mc_files, dy_scale, bg_mc_scales)
    return output_histos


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

    print("#### Lumi scale factors ####")
    print("## DY:\t", DY_lumi_scale)
    print("## tt dilept:\t", TTJets_Dileptonic_lumi_scale)
    print("############################")

    ### Plots ###
    #color_palett = [860-5, 632+1, 800-3, 820-6, 920+1, 880-3]
    light_color = ROOT.kSpring-6
    c_color = ROOT.kOrange-3
    cc_color = ROOT.kRed+1
    b_color = ROOT.kAzure-5
    none_color = ROOT.kGray+1
    tt_color = ROOT.kViolet-3
    color_palett = [tt_color, light_color, none_color, b_color, cc_color, c_color]

    c1 = ROOT.TCanvas("c1")
    c1.cd()
    c1.Print(out_path+"(", "pdf")

    ## Z muons ##
    Z_mass_histos = get_Z_histos("mass", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("Z mass", "mass /GeV", "amount of Zs", "MC/Data", Z_mass_histos, color_palett, out_path)

    Z_pt_histos = get_Z_histos("pt", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("Z pt", "pt /GeV", "amount of Zs", "MC/Data", Z_pt_histos, color_palett, out_path)

    Z_eta_histos = get_Z_histos("eta", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("Z eta", "#eta", "amount of Zs", "MC/Data", Z_eta_histos, color_palett, out_path)

    Z_phi_histos = get_Z_histos("phi", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("Z pt", "#phi", "amount of Zs", "MC/Data", Z_phi_histos, color_palett, out_path)


    ## Jets ##
    Jet_mass_histos = get_Jet_histos("mass", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("reco jet mass", "mass /GeV", "amount of jets", "MC/Data", Jet_mass_histos, color_palett, out_path)

    Jet_pt_histos = get_Jet_histos("pt", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("reco jet pt", "pt /GeV", "amount of jets", "MC/Data", Jet_pt_histos, color_palett, out_path)

    Jet_eta_histos = get_Jet_histos("eta", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("reco jet eta", "#eta", "amount of jets", "MC/Data", Jet_eta_histos, color_palett, out_path)

    Jet_phi_histos = get_Jet_histos("phi", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("reco jet pt", "#phi", "amount of jets", "MC/Data", Jet_phi_histos, color_palett, out_path)


    Jet_multiplicity_keys = ["Amount_of_Z_Data_event_Jets_after_deltaRmuon_cut",
                             "Amount_of_Z_light_event_Jets_after_deltaRmuon_cut",
                             "Amount_of_Z_none_event_Jets_after_deltaRmuon_cut",
                             "Amount_of_Z_b_event_Jets_after_deltaRmuon_cut",
                             "Amount_of_Z_cc_event_Jets_after_deltaRmuon_cut",
                             "Amount_of_Z_c_event_Jets_after_deltaRmuon_cut"]
    Jet_multiplicity_histos = get_histos(Jet_multiplicity_keys, fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("jet multiplicity", "amount of jets per events", "amount of events", "MC/Data", Jet_multiplicity_histos, color_palett, out_path)

    ## Event yields ##
    DY_event_flavs = [key[12:-32] for key in Jet_multiplicity_keys]
    event_flavs = [DY_event_flavs[0]] + ["tt dilept"] + DY_event_flavs[1:]
    event_yield = get_integrals(Jet_multiplicity_histos, 1., 10.)
    rel_event_yield = [x / event_yield[0] for x in event_yield]

    print(Fore.YELLOW + '')

    column0, column1, column2 = 10, 14, 14
    f = '{0:>%d} | {1:>%d} | {2:>%d}' % (column0, column1, column2)
    separator_line = "-"*(column0+1)+"+"+"-"*(column1+2)+"+"+"-"*(column2+1)

    print(f.format("Event Flav", "absolute yield", "relative yield"))
    print(separator_line)
    print(separator_line)

    for i in range(len(event_flavs)):
        print(f.format(event_flavs[i], round(event_yield[i], 1), round(rel_event_yield[i], 3)))
        if i==0 or i== range(len(event_flavs))[-1]: 
            print(separator_line)

    bg_sum = 0
    rel_bg_sum = 0
    for j in range(1, len(event_yield), 1):
        bg_sum += event_yield[j]
        rel_bg_sum += rel_event_yield[j]

    print(f.format("sum bg", round(bg_sum, 1), round(rel_bg_sum, 3)))
    print(separator_line)
    print(f.format("sum all MC", round(bg_sum+event_yield[-1], 1), round(rel_bg_sum+rel_event_yield[-1], 3)))
    print(Style.RESET_ALL)


    ## c tagged jets CSV ##
    CSV_c_Jet_mass_histos = get_DeepCSV_c_Jet_histos("mass", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("CSV c_tagged jet mass", "mass /GeV", "amount of jets", "MC/Data", CSV_c_Jet_mass_histos, color_palett, out_path)

    CSV_c_Jet_pt_histos = get_DeepCSV_c_Jet_histos("pt", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("CSV c_tagged jet pt", "pt /GeV", "amount of jets", "MC/Data", CSV_c_Jet_pt_histos, color_palett, out_path)

    CSV_c_Jet_eta_histos = get_DeepCSV_c_Jet_histos("eta", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("CSV c_tagged jet eta", "#eta", "amount of jets", "MC/Data", CSV_c_Jet_eta_histos, color_palett, out_path)

    CSV_c_Jet_phi_histos = get_DeepCSV_c_Jet_histos("phi", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("CSV c tagged jet pt", "#phi", "amount of jets", "MC/Data", CSV_c_Jet_phi_histos, color_palett, out_path)

    ## c tagged jets Flav ##
    Flav_c_Jet_mass_histos = get_DeepFlav_c_Jet_histos("mass", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("Flav c_tagged jet mass", "mass /GeV", "amount of jets", "MC/Data", Flav_c_Jet_mass_histos, color_palett, out_path)

    Flav_c_Jet_pt_histos = get_DeepFlav_c_Jet_histos("pt", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("Flav c_tagged jet pt", "pt /GeV", "amount of jets", "MC/Data", Flav_c_Jet_pt_histos, color_palett, out_path)

    Flav_c_Jet_eta_histos = get_DeepFlav_c_Jet_histos("eta", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("Flav c_tagged jet eta", "#eta", "amount of jets", "MC/Data", Flav_c_Jet_eta_histos, color_palett, out_path)

    Flav_c_Jet_phi_histos = get_DeepFlav_c_Jet_histos("phi", fData, fMC1, [fMC2], DY_lumi_scale, [TTJets_Dileptonic_lumi_scale])
    make_my_rp("Flav c tagged jet pt", "#phi", "amount of jets", "MC/Data", Flav_c_Jet_phi_histos, color_palett, out_path)

    c2 = ROOT.TCanvas("c2")
    c2.cd()
    c2.Print(out_path+")", "pdf")
    print("Output file:", out_path)


    #fout.Close()
    #input("close")
