import ROOT
from ZPlusCharm_Data_v_MC import lumi_scale_factor
from colorama import Fore, Back, Style

def add_histos(keys, files, scales):
    output_histos = []
    
    for i in range(len(files)):
        tmp_hist = files[i].Get(keys[0])
        for key in keys[1:]:
            tmp_hist.Add(files[i].Get(key))
        output_histos.append(tmp_hist)
        
    out_hist = output_histos[0]
    out_hist.Scale(scales[0])
    for i in range(1,len(output_histos)):
        output_histos[i].Scale(scales[i])
        out_hist.Add(output_histos[i])
    return out_hist

def get_histos(keys, data_files, dy_files, tt_files, diboson_files, dy_scales, tt_scales, diboson_scales):
    data_histo = add_histos([keys[0]], data_files, [1]*len(data_files))

    tt_output_histo = add_histos(keys[1:], tt_files, tt_scales)
    diboson_output_histo = add_histos(keys[1:], diboson_files, diboson_scales)
    
    dy_output_histos = []

    for key in keys[1:]:
        tmp_dy_hist = add_histos([key], dy_files, dy_scales)
        dy_output_histos.append(tmp_dy_hist)

    output = [data_histo] + [diboson_output_histo] + [tt_output_histo] + dy_output_histos
    return output

def get_generators(keys, amcatnlo_files, madgraph_files, sherpa_files, amcatnlo_scales, madgraph_scales, sherpa_scales):
    amcatnlo = add_histos(keys[1:], amcatnlo_files, amcatnlo_scales)
    madgraph = add_histos(keys[1:], madgraph_files, madgraph_scales)
    sherpa   = add_histos(keys[1:],   sherpa_files,   sherpa_scales)
    output = [amcatnlo] + [madgraph] + [sherpa]
    return output

def get_color_palett(): # https://root.cern.ch/doc/master/classTColor.html
    light_color = ROOT.kSpring-6
    c_color = ROOT.kOrange-3
    cc_color = ROOT.kRed+1
    b_color = ROOT.kAzure-5
    none_color = ROOT.kGray+1
    tt_color = ROOT.kViolet-3
    diboson_color = ROOT.kOrange+3
    return [diboson_color, tt_color, light_color, none_color, b_color, cc_color, c_color]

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
    leg_entries = ["Data", "diboson", "ttbar dileptonic", "DY light event", "DY none event", "DY b event", "DY cc event", "DY c event"]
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
    hs.SetMinimum(1)
    rp.Draw()
    legend.Draw("same")
    c_rp_log.Update()
    c_rp_log.Print(path, "pdf")

def compare_histos(title, x_label, y_label, rp_label, histos, path):
    color_alpha = 0
    color_palett = [ROOT.kRed, ROOT.kGreen, ROOT.kBlue]
    leg_entries = ["amcatnlo", "madgraph", "sherpa"]
    
    c_comp = ROOT.TCanvas(title)
    c_comp.cd()
    c_comp.Clear()

    hs = ROOT.THStack(title + "_MC_comparison", title + "_MC_comparison")
    y_max = 0
    for i in range(len(histos)):
        tmp_hist = histos[i]#.Clone("tmp_hist")
        tmp_hist.SetFillColorAlpha(color_palett[i], color_alpha)
        tmp_hist.SetMarkerStyle(1)
        tmp_hist.SetMarkerColor(color_palett[i])
        tmp_hist.SetLineColor(color_palett[i])
        tmp_hist.SetTitle(leg_entries[i])
        tmp_hist.SetXTitle(x_label)
        tmp_hist.SetYTitle(y_label)
        hs.Add(tmp_hist)
        
        if y_max < tmp_hist.GetMaximum():
            y_max = tmp_hist.GetMaximum()

    plot_max = 1.2 * y_max
    hs.SetMaximum(plot_max)

    hs.Draw("nostack")
    hs.SetTitle(title)
    hs.GetXaxis().SetTitle(x_label)
    #hs.SetXTitle(x_label)
    hs.GetYaxis().SetTitle(y_label)
    #hs.SetYTitle(y_label)

    hs.Draw("nostack")
    
    legend_x = 0.695
    legend_y = 0.725
    legend_width = 0.2
    legend_height = 0.2
    ROOT.gPad.BuildLegend(legend_x, legend_y, legend_x + legend_width, legend_y + legend_height)
    
    #legend = ROOT.TLegend(legend_x, legend_y, legend_x + legend_width, legend_y + legend_height)
    #legend.SetHeader(title)
    ##for i in range(len(histos)-1, -1, -1):
    ##    legend.AddEntry(histos[i], leg_entries[i])
    #for i in range(len(histos)):
    #    legend.AddEntry(histos[i], leg_entries[i])
    #legend.SetFillColor(0)
    #legend.Draw("same")

    c_comp.Update()
    c_comp.Print(path, "pdf")

    ## second plot with log scale on y axis ##
    c_comp_log = ROOT.TCanvas(title+"_log")
    c_comp_log.cd()
    c_comp_log.Clear()
    ROOT.gPad.SetLogy()
    hs.SetMinimum(1)
    hs.Draw("nostack")
    hs.SetMaximum(plot_max)
    hs.Draw("nostack")
    #legend.Draw("same")
    ROOT.gPad.BuildLegend(legend_x, legend_y, legend_x + legend_width, legend_y + legend_height)
    c_comp_log.Update()
    c_comp_log.Print(path, "pdf")
    
def my_ratio_plot(histo1, histo2, x_label, y_label, color):
    color_alpha = 1
    tmp_h1d = ROOT.TH1D()
    histo1.Copy(tmp_h1d)
    tmp_h1d.Divide(histo2)
    tmp_h1d.GetYaxis().SetTitle(y_label)
    tmp_h1d.GetXaxis().SetTitle(x_label)
    tmp_h1d.SetMaximum(1.5)
    tmp_h1d.SetMinimum(0.5)
    tmp_h1d.SetTitle(histo1.GetTitle() + "/" + histo2.GetTitle())
    tmp_h1d.SetLineColor(color)
    tmp_h1d.SetMarkerColor(color)
    return tmp_h1d

def data_vs_generators(title, x_label, y_label, rp_label, data_histo, dy_histos, tt_histo, diboson_histo, path):
    #rp_label = "MC/Data"
    color_palett = [ROOT.kRed, ROOT.kGreen, ROOT.kBlue]
    color_alpha = 0
    dy_names = ["amcatnlo + tt-dilept + dibison", "madgraph + tt-dilept + dibison", "sherpa + tt-dilept + dibison"]
    c = ROOT.TCanvas()
    c.Divide(1,2)
    
    hs = ROOT.THStack(title, title)
    hs_ratio = ROOT.THStack(rp_label, title)
    for dy_histo, color, dy_name in zip(dy_histos, color_palett, dy_names):
        #print(dy_name, color, dy_histo)
        histo = ROOT.TH1D()
        dy_histo.Copy(histo)
        histo.Add(tt_histo)
        histo.Add(diboson_histo)
        histo.SetName(dy_name)
        histo.SetTitle(dy_name)
        histo.SetLineColor(color)
        histo.SetFillColorAlpha(color, color_alpha)
        hs.Add(histo)
        #histo.Draw("h,same")
        #c.Update()
        ratio = ROOT.TH1D()
        my_ratio_plot(data_histo, histo, x_label, rp_label, color).Copy(ratio) ## swapped for quick comparison
        hs_ratio.Add(ratio)
    
    c.cd(1)
    ROOT.gPad.SetPad(0, 0.25, 1, 1)
    ROOT.gPad.SetLogy()
    
    data_cp = ROOT.TH1D()
    data_histo.Copy(data_cp)
    data_cp.SetLineColor(ROOT.kBlack)
    data_cp.SetName("Data 2016")
    data_cp.SetTitle(title)
    data_cp.Draw("e")
    
    hs.Draw("nostack,h,same")
    data_cp.Draw("e,same")
    
    c.Update()
    
    legend_x = 0.78
    legend_y = 0.5
    legend_width = 0.2
    legend_height = 0.2
    ROOT.gPad.BuildLegend(legend_x, legend_y, legend_x + legend_width, legend_y + legend_height)
    
    c.Update()
    
    c.cd(2)
    ROOT.gPad.SetPad(0, 0, 1, 0.3)
    ROOT.gPad.SetGrid()
    #ROOT.gPad.GetYaxis().
    
    hs_ratio.SetMaximum(1.5)
    hs_ratio.SetMinimum(0.5)
    hs_ratio.Draw("nostack")
    hs_ratio.GetYaxis().SetTitle(rp_label)
    
    legend_x = 0.6
    legend_y = 0.1
    legend_width = 0.3
    legend_height = 0.3
    #ROOT.gPad.BuildLegend(legend_x, legend_y, legend_x + legend_width, legend_y + legend_height)
    
    c.Update()
    c.Print(path, "pdf")

def standard_muon_plots(add_info, data_files, dy_files, tt_files, diboson_files, dy_scales, tt_scales, diboso_scales, out_path):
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

            histos = get_histos(keys, data_files, dy_files, tt_files, diboson_files, dy_scales, tt_scales, diboso_scales)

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

            histos = get_histos(keys, data_files, dy_files, tt_files, diboson_files, dy_scales, tt_scales, diboso_scales)

            unit = "/GeV" if obs == "pt" else ""
            make_my_rp("{0} {1} - {2}".format(obj, obs, add_info), 
                       "{0} {1}".format(obs, unit), 
                       "amount of {0}s".format(obj), 
                       "Data/MC", histos, 
                       color_palett, out_path)


def standard_muon_gen_plots(add_info, data_files, amcatnlo_files, madgraph_files, sherpa_files, tt_files, diboson_files, amcatnlo_scales, madgraph_scales, sherpa_scales, tt_scales, diboson_scales, out_path):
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

            #histos = get_generators(keys, amcatnlo_files, madgraph_files, sherpa_files, amcatnlo_scales, madgraph_scales, sherpa_scales)
            
            data     = add_histos([keys[0]],data_files,     [1]*len(data_files))
            amcatnlo = add_histos(keys[1:], amcatnlo_files, amcatnlo_scales)
            madgraph = add_histos(keys[1:], madgraph_files, madgraph_scales)
            sherpa   = add_histos(keys[1:], sherpa_files,   sherpa_scales)
            tt       = add_histos(keys[1:], tt_files,       tt_scales)
            diboson  = add_histos(keys[1:], diboson_files,  diboson_scales)
            
            dy_histos = [amcatnlo, madgraph, sherpa]
            
            compare_histos("{0} {1} - {2}".format(obj, "mass", add_info), 
                           "{0} {1}".format("mass", "/GeV"), 
                           "amount of {0}s".format(obj), 
                           "Data/MC", dy_histos, 
                           out_path)
            
            data_vs_generators("{0} {1} - {2}".format(obj, "mass", add_info), 
                               "{0} {1}".format("mass", "/GeV"), 
                               "amount of {0}s".format(obj), 
                               "Data/MC", 
                               data, dy_histos, tt, diboson, 
                               out_path)
        ## other observables (pt, eta)
        for obs in observables:
            keys = []
            for evt_flav in event_flavours:
                key_name = "{0}_{1}_{2}_{3}_{4}_{5}".format(boson, evt_flav, channel, add_info, obj, obs)
                keys.append(key_name)

            #histos = get_generators(keys, amcatnlo_files, madgraph_files, sherpa_files, amcatnlo_scales, madgraph_scales, sherpa_scales)
            
            data     = add_histos([keys[0]],data_files,     [1]*len(data_files))
            amcatnlo = add_histos(keys[1:], amcatnlo_files, amcatnlo_scales)
            madgraph = add_histos(keys[1:], madgraph_files, madgraph_scales)
            sherpa   = add_histos(keys[1:], sherpa_files,   sherpa_scales)
            tt       = add_histos(keys[1:], tt_files,       tt_scales)
            diboson  = add_histos(keys[1:], diboson_files,  diboson_scales)
            
            dy_histos = [amcatnlo, madgraph, sherpa]

            unit = "/GeV" if obs == "pt" else ""
            compare_histos("{0} {1} - {2}".format(obj, obs, add_info), 
                           "{0} {1}".format(obs, unit), 
                           "amount of {0}s".format(obj), 
                           "Data/MC", dy_histos, 
                           out_path)
            
            data_vs_generators("{0} {1} - {2}".format(obj, obs, add_info), 
                               "{0} {1}".format(obs, unit), 
                               "amount of {0}s".format(obj), 
                               "Data/MC", 
                               data, dy_histos, tt, diboson, 
                               out_path)


def Muon_control_plots(data_files, dy_files, tt_files, diboson_files, dy_scales, tt_scales, diboso_scales, out_path):
    ## without any jet requirements
    ## after jet selection with njet>1
    ## with only central jet passing c-tagging
    stages = ["after_Z_mass_window", "after_jet_cuts", "c_tagged_jets"]
    for stage in stages:
        standard_muon_plots(stage, data_files, dy_files, tt_files, diboson_files, dy_scales, tt_scales, diboso_scales, out_path)


def Muon_gen_plots(data_files, amcatnlo_files, madgraph_files, sherpa_files, tt_files, diboson_files, amcatnlo_scales, madgraph_scales, sherpa_scales, tt_scales, diboson_scales, out_path):
    ## without any jet requirements
    ## after jet selection with njet>1
    ## with only central jet passing c-tagging
    stages = ["after_Z_mass_window", "after_jet_cuts", "c_tagged_jets"]
    for stage in stages:
        standard_muon_gen_plots(stage, data_files, amcatnlo_files, madgraph_files, sherpa_files, tt_files, diboson_files, amcatnlo_scales, madgraph_scales, sherpa_scales, tt_scales, diboson_scales, out_path)
        number_of_jets_plots(stage, data_files, amcatnlo_files, madgraph_files, sherpa_files, tt_files, diboson_files, amcatnlo_scales, madgraph_scales, sherpa_scales, tt_scales, diboson_scales, out_path)


def standard_jet_plots(add_info, data_files, dy_files, tt_files, diboson_files, dy_scales, tt_scales, diboso_scales, out_path):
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

        histos = get_histos(keys, data_files, dy_files, tt_files, diboson_files, dy_scales, tt_scales, diboso_scales)

        unit = "/GeV" if obs == "pt" else ""
        make_my_rp("{0} {1} - {2}".format(obj, obs, add_info), 
                   "{0} {1}".format(obs, unit), 
                   "amount of {0}s".format(obj), 
                   "Data/MC", histos, 
                   color_palett, out_path)

def standard_jet_gen_plots(add_info, data_files, amcatnlo_files, madgraph_files, sherpa_files, tt_files, diboson_files, amcatnlo_scales, madgraph_scales, sherpa_scales, tt_scales, diboson_scales, out_path):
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

        #histos = get_generators(keys, amcatnlo_files, madgraph_files, sherpa_files, amcatnlo_scales, madgraph_scales, sherpa_scales)

        data     = add_histos([keys[0]],data_files,     [1]*len(data_files))
        amcatnlo = add_histos(keys[1:], amcatnlo_files, amcatnlo_scales)
        madgraph = add_histos(keys[1:], madgraph_files, madgraph_scales)
        sherpa   = add_histos(keys[1:], sherpa_files,   sherpa_scales)
        tt       = add_histos(keys[1:], tt_files,       tt_scales)
        diboson  = add_histos(keys[1:], diboson_files,  diboson_scales)

        dy_histos = [amcatnlo, madgraph, sherpa]

        unit = "/GeV" if obs == "pt" else ""
        compare_histos("{0} {1} - {2}".format(obj, obs, add_info), 
                       "{0} {1}".format(obs, unit), 
                       "amount of {0}s".format(obj), 
                       "Data/MC", dy_histos, 
                       out_path)

        data_vs_generators("{0} {1} - {2}".format(obj, obs, add_info), 
                           "{0} {1}".format(obs, unit), 
                           "amount of {0}s".format(obj), 
                           "MC/Data", ## swapped for quick comparison
                           data, dy_histos, tt, diboson, 
                           out_path)

def number_of_jets_plots(add_info, data_files, amcatnlo_files, madgraph_files, sherpa_files, tt_files, diboson_files, amcatnlo_scales, madgraph_scales, sherpa_scales, tt_scales, diboson_scales, out_path):
    color_palett = get_color_palett()

    # common strings
    boson = "Z"
    event_flavours = ["Data", "light", "none", "b", "cc", "c"]
    channel = "MuCh"
    obj, obs, unit = "jet", "amount_per_event", ""
    keys = []
    for evt_flav in event_flavours:
        n_jets_key = "{0}_{1}_{2}_{3}_{4}_{5}".format(boson, evt_flav, channel, add_info, obj, obs)
        keys.append(n_jets_key)
    #histos = get_generators(keys, amcatnlo_files, madgraph_files, sherpa_files, amcatnlo_scales, madgraph_scales, sherpa_scales)

    data     = add_histos([keys[0]],data_files,     [1]*len(data_files))
    amcatnlo = add_histos(keys[1:], amcatnlo_files, amcatnlo_scales)
    madgraph = add_histos(keys[1:], madgraph_files, madgraph_scales)
    sherpa   = add_histos(keys[1:], sherpa_files,   sherpa_scales)
    tt       = add_histos(keys[1:], tt_files,       tt_scales)
    diboson  = add_histos(keys[1:], diboson_files,  diboson_scales)

    dy_histos = [amcatnlo, madgraph, sherpa]

    compare_histos("{0} {1} - {2}".format(obj, obs, add_info), 
                   "{0} {1}".format(obs, unit), 
                   "amount of {0}s".format(obj), 
                   "Data/MC", dy_histos, 
                   out_path)

    data_vs_generators("{0} {1} - {2}".format(obj, obs, add_info), 
                       "{0} {1}".format(obs, unit), 
                       "amount of {0}s".format(obj), 
                       "Data/MC", 
                       data, dy_histos, tt, diboson, 
                       out_path)

def genjet_plots(add_info, data_files, amcatnlo_files, madgraph_files, sherpa_files, tt_files, diboson_files, amcatnlo_scales, madgraph_scales, sherpa_scales, tt_scales, diboson_scales, out_path):
    color_palett = get_color_palett()

    # common strings
    boson = "Z"
    event_flavours = ["Data", "light", "none", "b", "cc", "c"]
    channel = "MuCh"

    observables = ["amount_per_event", "pt", "eta", "phi"]
    objects = ["goodgenjet", "goodcgenjet", "goodbgenjet", "goodlightgenjet", "genjet", "cgenjet", "bgenjet", "lightgenjet"]
    for obs in observables:
        for obj in objects:
            keys = []
            for evt_flav in event_flavours:
                key_name = "{0}_{1}_{2}_{3}_{4}_{5}".format(boson, evt_flav, channel, add_info, obj, obs)
                keys.append(key_name)

            amcatnlo = add_histos(keys[1:], amcatnlo_files, amcatnlo_scales)
            madgraph = add_histos(keys[1:], madgraph_files, madgraph_scales)
            sherpa   = add_histos(keys[1:], sherpa_files,   sherpa_scales)
            #tt       = add_histos(keys[1:], tt_files,       tt_scales)
            #diboson  = add_histos(keys[1:], diboson_files,  diboson_scales)

            dy_histos = [amcatnlo, madgraph, sherpa]

            unit = "/GeV" if obs == "pt" else ""
            compare_histos("{0} {1} - {2}".format(obj, obs, add_info), 
                           "{0} {1}".format(obs, unit), 
                           "amount of {0}s".format(obj), 
                           "Data/MC", dy_histos, 
                           out_path)



def GenJet_control_plots(data_files, amcatnlo_files, madgraph_files, sherpa_files, tt_files, diboson_files, amcatnlo_scales, madgraph_scales, sherpa_scales, tt_scales, diboson_scales, out_path):
    stage = "before_any_cut"
    genjet_plots(stage, data_files, amcatnlo_files, madgraph_files, sherpa_files, tt_files, diboson_files, amcatnlo_scales, madgraph_scales, sherpa_scales, tt_scales, diboson_scales, out_path)



def Jet_control_plots(data_files, dy_files, tt_files, diboson_files, dy_scales, tt_scales, diboso_scales, out_path):
    ## after all selections, leading jet only
    ## only leading c-tagged jet
    stages = ["leading_jet", "leading_c_tagged_jet"]
    for stage in stages:
        standard_jet_plots(stage, data_files, dy_files, tt_files, diboson_files, dy_scales, tt_scales, diboso_scales, out_path)


def Jet_gen_plots(data_files, amcatnlo_files, madgraph_files, sherpa_files, tt_files, diboson_files, amcatnlo_scales, madgraph_scales, sherpa_scales, tt_scales, diboson_scales, out_path):
    ## after all selections, leading jet only
    ## only leading c-tagged jet
    stages = ["leading_jet", "leading_c_tagged_jet"]
    for stage in stages:
        standard_jet_gen_plots(stage, data_files, amcatnlo_files, madgraph_files, sherpa_files, tt_files, diboson_files, amcatnlo_scales, madgraph_scales, sherpa_scales, tt_scales, diboson_scales, out_path)




def Print_event_yields(fData, fMC1, fMC2, DY_lumi_scale, TTJets_Dileptonic_lumi_scale):
    boson = "Z"
    MC_flavs = ["light", "none", "b", "cc", "c"]
    ch = "MuCh"
    stages = ["after_Z_mass_window", "after_jet_cuts", "c_tagged_jets"]
    obj = "Z"
    obs = "phi"

    s = "{0}_{1}_{2}_{3}_{4}_{5}"
    
    print(Fore.YELLOW + '')

    column0, column1, column2, column3 = 7, 7, 9, 9
    f = '| {0:<%d} | {1:>%d} | {2:>%d} | {3:>%d} |' % (column0, column1, column2, column3)
    separator_line = "| " + "-"*(column0)+" | "+"-"*(column1)+" | "+"-"*(column2)+" | "+"-"*(column3) + " |"

    print(f.format("", "Data", "Drell-Yan", "tt dilept"))
    print(separator_line)

    n_phi_RUN2016B      = f_RUN2016B.Get(     s.format(boson,"Data",ch,stages[0],obj,obs)).GetEntries()
    n_phi_RUN2016C      = f_RUN2016C.Get(     s.format(boson,"Data",ch,stages[0],obj,obs)).GetEntries()
    n_phi_RUN2016D      = f_RUN2016D.Get(     s.format(boson,"Data",ch,stages[0],obj,obs)).GetEntries()
    n_phi_RUN2016E      = f_RUN2016E.Get(     s.format(boson,"Data",ch,stages[0],obj,obs)).GetEntries()
    n_phi_RUN2016F      = f_RUN2016F.Get(     s.format(boson,"Data",ch,stages[0],obj,obs)).GetEntries()
    n_phi_RUN2016G      = f_RUN2016G.Get(     s.format(boson,"Data",ch,stages[0],obj,obs)).GetEntries()
    n_phi_RUN2016H      = f_RUN2016H.Get(     s.format(boson,"Data",ch,stages[0],obj,obs)).GetEntries()
    n_phi_DY01234jets   = sum([f_DY01234jets.Get(  s.format(boson,flav,ch,stages[0],obj,obs)).GetEntries()for flav in MC_flavs])
    n_phi_DYJetsToLL    = sum([f_DYJetsToLL.Get(   s.format(boson,flav,ch,stages[0],obj,obs)).GetEntries()for flav in MC_flavs])
    n_phi_DYToLL_0J     = sum([f_DYToLL_0J.Get(    s.format(boson,flav,ch,stages[0],obj,obs)).GetEntries()for flav in MC_flavs])
    n_phi_DYToLL_1J     = sum([f_DYToLL_1J.Get(    s.format(boson,flav,ch,stages[0],obj,obs)).GetEntries()for flav in MC_flavs])
    n_phi_DYToLL_2J     = sum([f_DYToLL_2J.Get(    s.format(boson,flav,ch,stages[0],obj,obs)).GetEntries()for flav in MC_flavs])
    n_phi_TTJets_Dilept = sum([f_TTJets_Dilept.Get(s.format(boson,flav,ch,stages[0],obj,obs)).GetEntries()for flav in MC_flavs])
    n_phi_WW            = sum([f_WW.Get(           s.format(boson,flav,ch,stages[0],obj,obs)).GetEntries()for flav in MC_flavs])
    n_phi_WZ            = sum([f_WZ.Get(           s.format(boson,flav,ch,stages[0],obj,obs)).GetEntries()for flav in MC_flavs])
    n_phi_ZZ            = sum([f_ZZ.Get(           s.format(boson,flav,ch,stages[0],obj,obs)).GetEntries()for flav in MC_flavs])
                                                
    n_phi_data = n_phi_RUN2016B + n_phi_RUN2016C + n_phi_RUN2016D + n_phi_RUN2016E + n_phi_RUN2016F + n_phi_RUN2016G + n_phi_RUN2016H    
    n_phi_amcatnlo = n_phi_DYToLL_0J*lumi_scale_DYToLL_0J + n_phi_DYToLL_1J*lumi_scale_DYToLL_1J + n_phi_DYToLL_2J*lumi_scale_DYToLL_2J
    n_phi_madgraph = n_phi_DYJetsToLL*lumi_scale_DYJetsToLL
    n_phi_sherpa = n_phi_DY01234jets*lumi_scale_DY01234jets
    n_phi_tt = n_phi_TTJets_Dilept*lumi_scale_TTJets_Dilept
    n_phi_diboson = n_phi_WW*lumi_scale_WW + n_phi_WZ*lumi_scale_WZ + n_phi_ZZ*lumi_scale_ZZ 
    
    print(f.format(stage,n_phi_data, round(N_entries["any"]["dy"]*DY_lumi_scale,2), round(N_entries["any"]["tt"]*TTJets_Dileptonic_lumi_scale,2)))
    
    N_entries = { "any": { "data": fData.Get(s.format(boson,"Data",ch,stages[0],obj,obs)).GetEntries(),
                             "dy": sum([fMC1.Get(s.format(boson,flav,ch,stages[0],obj,obs)).GetEntries() for flav in MC_flavs]),
                             "tt": sum([fMC2.Get(s.format(boson,flav,ch,stages[0],obj,obs)).GetEntries() for flav in MC_flavs])},
                  "jet": { "data": fData.Get(s.format(boson,"Data",ch,stages[1],obj,obs)).GetEntries(),
                             "dy": sum([fMC1.Get(s.format(boson,flav,ch,stages[1],obj,obs)).GetEntries() for flav in MC_flavs]),
                             "tt": sum([fMC2.Get(s.format(boson,flav,ch,stages[1],obj,obs)).GetEntries() for flav in MC_flavs])},
                  "tag": { "data": fData.Get(s.format(boson,"Data",ch,stages[2],obj,obs)).GetEntries(),
                             "dy": sum([fMC1.Get(s.format(boson,flav,ch,stages[2],obj,obs)).GetEntries() for flav in MC_flavs]),
                             "tt": sum([fMC2.Get(s.format(boson,flav,ch,stages[2],obj,obs)).GetEntries() for flav in MC_flavs])}}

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
    








##### MAIN #####

if __name__ == "__main__":
    import os
    import sys

    args = sys.argv
    pwd = os.getcwd()

    input_dir = os.path.join(pwd,args[-2])
    out_dir = os.path.join(pwd, args[-1])
    print("input path:\t", input_dir)
    print("output path:\t", out_dir)
    
    ROOT.gROOT.SetBatch()
    ROOT.gErrorIgnoreLevel = 6001

    ## file names ##
    RUN2016B      = os.path.join(input_dir,'RUN2016B_slurm_output.root')
    RUN2016C      = os.path.join(input_dir,'RUN2016C_slurm_output.root')
    RUN2016D      = os.path.join(input_dir,'RUN2016D_slurm_output.root')
    RUN2016E      = os.path.join(input_dir,'RUN2016E_slurm_output.root')
    RUN2016F      = os.path.join(input_dir,'RUN2016F_slurm_output.root')
    RUN2016G      = os.path.join(input_dir,'RUN2016G_slurm_output.root')
    RUN2016H      = os.path.join(input_dir,'RUN2016H_slurm_output.root')
    DY01234jets   = os.path.join(input_dir,'DY01234jets_13TeV-sherpa_slurm_output.root')
    DYJetsToLL    = os.path.join(input_dir,'DYJetsToLL_M-50_TuneCUETP8M1_13TeV-madgraphMLM-pythia8_slurm_output.root')
    DYToLL_0J     = os.path.join(input_dir,'DYToLL_0J_13TeV-amcatnloFXFX-pythia8_slurm_output.root')
    DYToLL_1J     = os.path.join(input_dir,'DYToLL_1J_13TeV-amcatnloFXFX-pythia8_slurm_output.root')
    DYToLL_2J     = os.path.join(input_dir,'DYToLL_2J_13TeV-amcatnloFXFX-pythia8_slurm_output.root')
    TTJets_Dilept = os.path.join(input_dir,'TTJets_Dilept_TuneCUETP8M2T4_13TeV-amcatnloFXFX-pythia8_slurm_output.root')
    WW            = os.path.join(input_dir,'WW_TuneCUETP8M1_13TeV-pythia8_slurm_output.root')
    WZ            = os.path.join(input_dir,'WZ_TuneCUETP8M1_13TeV-pythia8_slurm_output.root')
    ZZ            = os.path.join(input_dir,'ZZ_TuneCUETP8M1_13TeV-pythia8_slurm_output.root')

    ## load data and MC files ##
    f_RUN2016B      = ROOT.TFile(RUN2016B     )
    f_RUN2016C      = ROOT.TFile(RUN2016C     )
    f_RUN2016D      = ROOT.TFile(RUN2016D     )
    f_RUN2016E      = ROOT.TFile(RUN2016E     )
    f_RUN2016F      = ROOT.TFile(RUN2016F     )
    f_RUN2016G      = ROOT.TFile(RUN2016G     )
    f_RUN2016H      = ROOT.TFile(RUN2016H     )
    f_DY01234jets   = ROOT.TFile(DY01234jets  )
    f_DYJetsToLL    = ROOT.TFile(DYJetsToLL   )
    f_DYToLL_0J     = ROOT.TFile(DYToLL_0J    )
    f_DYToLL_1J     = ROOT.TFile(DYToLL_1J    )
    f_DYToLL_2J     = ROOT.TFile(DYToLL_2J    )
    f_TTJets_Dilept = ROOT.TFile(TTJets_Dilept)
    f_WW            = ROOT.TFile(WW           )
    f_WZ            = ROOT.TFile(WZ           )
    f_ZZ            = ROOT.TFile(ZZ           )

    data_files = [f_RUN2016B, f_RUN2016C, f_RUN2016D, f_RUN2016E, f_RUN2016F, f_RUN2016G, f_RUN2016H]
    DYToLL_files = [f_DYToLL_0J, f_DYToLL_1J, f_DYToLL_2J]
    diboson_files = [f_WW, f_WZ, f_ZZ]

    ## number of events ##
    nEvents_RUN2016B      = f_RUN2016B.Get("eventsProcessed").GetEntries()
    nEvents_RUN2016C      = f_RUN2016C.Get("eventsProcessed").GetEntries()
    nEvents_RUN2016D      = f_RUN2016D.Get("eventsProcessed").GetEntries()
    nEvents_RUN2016E      = f_RUN2016E.Get("eventsProcessed").GetEntries()
    nEvents_RUN2016F      = f_RUN2016F.Get("eventsProcessed").GetEntries()
    nEvents_RUN2016G      = f_RUN2016G.Get("eventsProcessed").GetEntries()
    nEvents_RUN2016H      = f_RUN2016H.Get("eventsProcessed").GetEntries()
    nEvents_DY01234jets   = f_DY01234jets.Get(  "eventsProcessed_genweighted").Integral()
    nEvents_DYJetsToLL    = f_DYJetsToLL.Get(   "eventsProcessed_genweighted").Integral()
    nEvents_DYToLL_0J     = f_DYToLL_0J.Get(    "eventsProcessed_genweighted").Integral()
    nEvents_DYToLL_1J     = f_DYToLL_1J.Get(    "eventsProcessed_genweighted").Integral()
    nEvents_DYToLL_2J     = f_DYToLL_2J.Get(    "eventsProcessed_genweighted").Integral()
    nEvents_TTJets_Dilept = f_TTJets_Dilept.Get("eventsProcessed_genweighted").Integral()
    nEvents_WW            = f_WW.Get(           "eventsProcessed_genweighted").Integral()
    nEvents_WZ            = f_WZ.Get(           "eventsProcessed_genweighted").Integral()
    nEvents_ZZ            = f_ZZ.Get(           "eventsProcessed_genweighted").Integral()

    print('nEvents_RUN2016B     ', nEvents_RUN2016B     )
    print('nEvents_RUN2016C     ', nEvents_RUN2016C     )
    print('nEvents_RUN2016D     ', nEvents_RUN2016D     )
    print('nEvents_RUN2016E     ', nEvents_RUN2016E     )
    print('nEvents_RUN2016F     ', nEvents_RUN2016F     )
    print('nEvents_RUN2016G     ', nEvents_RUN2016G     )
    print('nEvents_RUN2016H     ', nEvents_RUN2016H     )
    print('nEvents_DY01234jets  ', nEvents_DY01234jets  )
    print('nEvents_DYJetsToLL   ', nEvents_DYJetsToLL   )
    print('nEvents_DYToLL_0J    ', nEvents_DYToLL_0J    )
    print('nEvents_DYToLL_1J    ', nEvents_DYToLL_1J    )
    print('nEvents_DYToLL_2J    ', nEvents_DYToLL_2J    )
    print('nEvents_TTJets_Dilept', nEvents_TTJets_Dilept)
    print('nEvents_WW           ', nEvents_WW           )
    print('nEvents_WZ           ', nEvents_WZ           )
    print('nEvents_ZZ           ', nEvents_ZZ           )


    ## Lumi ##
    #Data_Lumi = 49936600.918724045 # in 1/ub
    #Data_Lumi = DY_Data_Lumi / 1000000 # in 1/pb

    ## in 1/pb ##
    Lumi_RUN2016B = 5440.447
    Lumi_RUN2016C = 2385.032
    Lumi_RUN2016D = 4254.329
    Lumi_RUN2016E = 4043.236
    Lumi_RUN2016F = 3105.456
    Lumi_RUN2016G = 7544.016
    Lumi_RUN2016H = 8526.350
    Data_Lumi = Lumi_RUN2016B + Lumi_RUN2016C + Lumi_RUN2016D + Lumi_RUN2016E + Lumi_RUN2016F + Lumi_RUN2016G + Lumi_RUN2016H
    #Data_Lumi = Data_Lumi/10
    print("Data Lumi =", Data_Lumi, "pb^{-1}")

    ## branching ratios ##
    BR_tt_full_hadr = 0.457
    BR_tt_lept_jets = 0.438
    BR_tt_dilept_jets = 0.105

    ## cross sections in pb ##
    xsection_DY01234jets   = 5765.4
    xsection_DYJetsToLL    = 5765.4
    xsection_DYToLL_0J     = 4578
    xsection_DYToLL_1J     = 851.76
    xsection_DYToLL_2J     = 335
    xsection_TTJets_Dilept = 831.76 * BR_tt_dilept_jets
    xsection_WW            = 64.3
    xsection_WZ            = 47.13
    xsection_ZZ            = 16.5

    ## lumi scale factors ##
    lumi_scale_DY01234jets   = lumi_scale_factor(nEvents_DY01234jets  , xsection_DY01234jets  , Data_Lumi)
    lumi_scale_DYJetsToLL    = lumi_scale_factor(nEvents_DYJetsToLL   , xsection_DYJetsToLL   , Data_Lumi)
    lumi_scale_DYToLL_0J     = lumi_scale_factor(nEvents_DYToLL_0J    , xsection_DYToLL_0J    , Data_Lumi)
    lumi_scale_DYToLL_1J     = lumi_scale_factor(nEvents_DYToLL_1J    , xsection_DYToLL_1J    , Data_Lumi)
    lumi_scale_DYToLL_2J     = lumi_scale_factor(nEvents_DYToLL_2J    , xsection_DYToLL_2J    , Data_Lumi)
    lumi_scale_TTJets_Dilept = lumi_scale_factor(nEvents_TTJets_Dilept, xsection_TTJets_Dilept, Data_Lumi)
    lumi_scale_WW            = lumi_scale_factor(nEvents_WW           , xsection_WW           , Data_Lumi)
    lumi_scale_WZ            = lumi_scale_factor(nEvents_WZ           , xsection_WZ           , Data_Lumi)
    lumi_scale_ZZ            = lumi_scale_factor(nEvents_ZZ           , xsection_ZZ           , Data_Lumi)

    print("lumi_scale_DY01234jets   =", lumi_scale_DY01234jets  )
    print("lumi_scale_DYJetsToLL    =", lumi_scale_DYJetsToLL   )
    print("lumi_scale_DYToLL_0J     =", lumi_scale_DYToLL_0J    )
    print("lumi_scale_DYToLL_1J     =", lumi_scale_DYToLL_1J    )
    print("lumi_scale_DYToLL_2J     =", lumi_scale_DYToLL_2J    )
    print("lumi_scale_TTJets_Dilept =", lumi_scale_TTJets_Dilept)
    print("lumi_scale_WW            =", lumi_scale_WW           )
    print("lumi_scale_WZ            =", lumi_scale_WZ           )
    print("lumi_scale_ZZ            =", lumi_scale_ZZ           )

    lumi_scales_DYToLL = [lumi_scale_DYToLL_0J, lumi_scale_DYToLL_1J, lumi_scale_DYToLL_2J]
    lumi_scales_diboson = [lumi_scale_WW, lumi_scale_WZ, lumi_scale_ZZ]


    if args[1] == "amcatnlo":
        ## Plots ##
        ## amc at NLO DY generator ##
        out_path = os.path.join(out_dir, "control_plots_amcatnlo.pdf")
        ## init multipage PDF ##
        c1 = ROOT.TCanvas("c1")
        c1.cd()
        c1.Print(out_path+"(", "pdf")
    
        Muon_control_plots(data_files, DYToLL_files, [f_TTJets_Dilept], diboson_files, lumi_scales_DYToLL, [lumi_scale_TTJets_Dilept], lumi_scales_diboson, out_path)
        Jet_control_plots(data_files, DYToLL_files, [f_TTJets_Dilept], diboson_files, lumi_scales_DYToLL, [lumi_scale_TTJets_Dilept], lumi_scales_diboson, out_path)
    
        ## close multipage PDF ##
        c2 = ROOT.TCanvas("c2")
        c2.cd()
        c2.Print(out_path+")", "pdf")
        print("Output file:", out_path)
    

    
    
    elif args[1] == "madgraph":
        ## MadGraph LO DY generator ##
        out_path = os.path.join(out_dir, "control_plots_madgraph.pdf")
        ## init multipage PDF ##
        c1 = ROOT.TCanvas("c1")
        c1.cd()
        c1.Print(out_path+"(", "pdf")
    
        Muon_control_plots(data_files, [f_DYJetsToLL], [f_TTJets_Dilept], diboson_files, [lumi_scale_DYJetsToLL], [lumi_scale_TTJets_Dilept], lumi_scales_diboson, out_path)
        Jet_control_plots(data_files, [f_DYJetsToLL], [f_TTJets_Dilept], diboson_files, [lumi_scale_DYJetsToLL], [lumi_scale_TTJets_Dilept], lumi_scales_diboson, out_path)
    
        ## close multipage PDF ##
        c2 = ROOT.TCanvas("c2")
        c2.cd()
        c2.Print(out_path+")", "pdf")
        print("Output file:", out_path)

    elif args[1] == "sherpa":
        ## Sherpa DY generator ##
        out_path = os.path.join(out_dir, "control_plots_sherpa.pdf")
        ## init multipage PDF ##
        c1 = ROOT.TCanvas("c1")
        c1.cd()
        c1.Print(out_path+"(", "pdf")

        Muon_control_plots(data_files, [f_DY01234jets], [f_TTJets_Dilept], diboson_files, [lumi_scale_DY01234jets], [lumi_scale_TTJets_Dilept], lumi_scales_diboson, out_path)
        Jet_control_plots(data_files, [f_DY01234jets], [f_TTJets_Dilept], diboson_files, [lumi_scale_DY01234jets], [lumi_scale_TTJets_Dilept], lumi_scales_diboson, out_path)

        ## close multipage PDF ##
        c2 = ROOT.TCanvas("c2")
        c2.cd()
        c2.Print(out_path+")", "pdf")
        print("Output file:", out_path)





    elif args[1] == "generator":
        ## generator comparison ##
        out_path = os.path.join(out_dir, "generator_comparison.pdf")
        ## init multipage PDF ##
        c1 = ROOT.TCanvas("c1")
        c1.cd()
        c1.Print(out_path+"(", "pdf")

        Muon_gen_plots(data_files, DYToLL_files, [f_DYJetsToLL], [f_DY01234jets], [f_TTJets_Dilept], diboson_files, lumi_scales_DYToLL, [lumi_scale_DYJetsToLL], [lumi_scale_DY01234jets], [lumi_scale_TTJets_Dilept], lumi_scales_diboson, out_path)
        Jet_gen_plots( data_files, DYToLL_files, [f_DYJetsToLL], [f_DY01234jets], [f_TTJets_Dilept], diboson_files, lumi_scales_DYToLL, [lumi_scale_DYJetsToLL], [lumi_scale_DY01234jets], [lumi_scale_TTJets_Dilept], lumi_scales_diboson, out_path)

        ## close multipage PDF ##
        c2 = ROOT.TCanvas("c2")
        c2.cd()
        c2.Print(out_path+")", "pdf")
        print("Output file:", out_path)

    elif args[1] == "genjet":
        out_path = os.path.join(out_dir, "genjet_comparison.pdf")
        ## init multipage PDF ##
        c1 = ROOT.TCanvas("c1")
        c1.cd()
        c1.Print(out_path+"(", "pdf")

        GenJet_control_plots( data_files, DYToLL_files, [f_DYJetsToLL], [f_DY01234jets], [f_TTJets_Dilept], diboson_files, lumi_scales_DYToLL, [lumi_scale_DYJetsToLL], [lumi_scale_DY01234jets], [lumi_scale_TTJets_Dilept], lumi_scales_diboson, out_path)

        ## close multipage PDF ##
        c2 = ROOT.TCanvas("c2")
        c2.cd()
        c2.Print(out_path+")", "pdf")
        print("Output file:", out_path)







    elif args[1] == "efficiencies":

        boson = "Z"
        MC_flavs = ["light", "none", "b", "cc", "c"]
        ch = "MuCh"
        stages = ["after_Z_mass_window", "after_jet_cuts", "c_tagged_jets"]
        obj = "Z"
        obs = "phi"

        s = "{0}_{1}_{2}_{3}_{4}_{5}"

        print(Fore.YELLOW + '')

        column0, column1, column2, column3, column4, column5, column6 = 19, 10, 11, 11, 11, 9, 9
        f = '| {0:<%d} | {1:>%d} | {2:>%d} | {3:>%d} | {4:>%d} | {5:>%d} | {6:>%d} |' % (column0, column1, column2, column3, column4, column5, column6)
        separator_line = "| " + "-"*(column0)+" | "+"-"*(column1)+" | "+"-"*(column2)+" | "+"-"*(column3)+" | "+"-"*(column4)+" | "+"-"*(column5)+" | "+"-"*(column6) + " |"
    
        print(f.format("", "Data", "DY amcatnlo", "DY madgraph", "DY sherpa", "tt dilept", "diboson"))
        print(separator_line)
    
        for stage in stages:
            n_phi_RUN2016B      = f_RUN2016B.Get(     s.format(boson,"Data",ch,stage,obj,obs)).Integral()
            n_phi_RUN2016C      = f_RUN2016C.Get(     s.format(boson,"Data",ch,stage,obj,obs)).Integral()
            n_phi_RUN2016D      = f_RUN2016D.Get(     s.format(boson,"Data",ch,stage,obj,obs)).Integral()
            n_phi_RUN2016E      = f_RUN2016E.Get(     s.format(boson,"Data",ch,stage,obj,obs)).Integral()
            n_phi_RUN2016F      = f_RUN2016F.Get(     s.format(boson,"Data",ch,stage,obj,obs)).Integral()
            n_phi_RUN2016G      = f_RUN2016G.Get(     s.format(boson,"Data",ch,stage,obj,obs)).Integral()
            n_phi_RUN2016H      = f_RUN2016H.Get(     s.format(boson,"Data",ch,stage,obj,obs)).Integral()
            n_phi_DY01234jets   = sum([f_DY01234jets.Get(  s.format(boson,flav,ch,stage,obj,obs)).Integral()for flav in MC_flavs])
            n_phi_DYJetsToLL    = sum([f_DYJetsToLL.Get(   s.format(boson,flav,ch,stage,obj,obs)).Integral()for flav in MC_flavs])
            n_phi_DYToLL_0J     = sum([f_DYToLL_0J.Get(    s.format(boson,flav,ch,stage,obj,obs)).Integral()for flav in MC_flavs])
            n_phi_DYToLL_1J     = sum([f_DYToLL_1J.Get(    s.format(boson,flav,ch,stage,obj,obs)).Integral()for flav in MC_flavs])
            n_phi_DYToLL_2J     = sum([f_DYToLL_2J.Get(    s.format(boson,flav,ch,stage,obj,obs)).Integral()for flav in MC_flavs])
            n_phi_TTJets_Dilept = sum([f_TTJets_Dilept.Get(s.format(boson,flav,ch,stage,obj,obs)).Integral()for flav in MC_flavs])
            n_phi_WW            = sum([f_WW.Get(           s.format(boson,flav,ch,stage,obj,obs)).Integral()for flav in MC_flavs])
            n_phi_WZ            = sum([f_WZ.Get(           s.format(boson,flav,ch,stage,obj,obs)).Integral()for flav in MC_flavs])
            n_phi_ZZ            = sum([f_ZZ.Get(           s.format(boson,flav,ch,stage,obj,obs)).Integral()for flav in MC_flavs])
                                                        
            n_phi_data = n_phi_RUN2016B + n_phi_RUN2016C + n_phi_RUN2016D + n_phi_RUN2016E + n_phi_RUN2016F + n_phi_RUN2016G + n_phi_RUN2016H    
            n_phi_amcatnlo = n_phi_DYToLL_0J*lumi_scale_DYToLL_0J + n_phi_DYToLL_1J*lumi_scale_DYToLL_1J + n_phi_DYToLL_2J*lumi_scale_DYToLL_2J
            n_phi_madgraph = n_phi_DYJetsToLL*lumi_scale_DYJetsToLL
            n_phi_sherpa = n_phi_DY01234jets*lumi_scale_DY01234jets
            n_phi_tt = n_phi_TTJets_Dilept*lumi_scale_TTJets_Dilept
            n_phi_diboson = n_phi_WW*lumi_scale_WW + n_phi_WZ*lumi_scale_WZ + n_phi_ZZ*lumi_scale_ZZ 
            
            print(f.format(stage,n_phi_data, round(n_phi_amcatnlo,2), round(n_phi_madgraph,2), round(n_phi_sherpa,2), round(n_phi_tt,2), round(n_phi_diboson,2)))
        
    
    
        labels = ["w/o jet requirements", "with good jets", "with good c-jets"]
        column0, column1, column2, column3, column4, column5 = 19, 11+9, 10, 9+9, 9+9, 10+9
        f = '| {0:<%d} | {1:>%d} | {2:>%d} | {3:>%d} | {4:>%d} | {5:>%d} |' % (column0, column1, column2, column3, column4, column5)
        separator_line = "| " + "-"*(column0)+" | "+"-"*(column1)+" | "+"-"*(column2)+" | "+"-"*(column3)+" | "+"-"*(column4)+" | "+"-"*(column5) + " |"
        
            
        amcatnlo_lines = []
        madgraph_lines = []
        sherpa_lines = []
    
        for stage in stages:
            n_phi_DY01234jets_list   = [f_DY01234jets.Get(  s.format(boson,flav,ch,stage,obj,obs)).Integral() for flav in MC_flavs]
            n_phi_DYJetsToLL_list    = [f_DYJetsToLL.Get(   s.format(boson,flav,ch,stage,obj,obs)).Integral() for flav in MC_flavs]
            n_phi_DYToLL_0J_list     = [f_DYToLL_0J.Get(    s.format(boson,flav,ch,stage,obj,obs)).Integral() for flav in MC_flavs]
            n_phi_DYToLL_1J_list     = [f_DYToLL_1J.Get(    s.format(boson,flav,ch,stage,obj,obs)).Integral() for flav in MC_flavs]
            n_phi_DYToLL_2J_list     = [f_DYToLL_2J.Get(    s.format(boson,flav,ch,stage,obj,obs)).Integral() for flav in MC_flavs]
            
            Integral_amcatnlo = [n_phi_DYToLL_0J_list[i]*lumi_scale_DYToLL_0J +n_phi_DYToLL_1J_list[i]*lumi_scale_DYToLL_1J +n_phi_DYToLL_2J_list[i]*lumi_scale_DYToLL_2J for i in range(len(MC_flavs))]
            Integral_madgraph = [n_phi_DYJetsToLL_list[i]*lumi_scale_DYJetsToLL for i in range(len(MC_flavs))]
            Integral_sherpa = [n_phi_DY01234jets_list[i]*lumi_scale_DY01234jets for i in range(len(MC_flavs))]
            
            amcatnlo_lines.append(f.format(stage, "{} ({}%)".format(round(Integral_amcatnlo[0],2), round(100*Integral_amcatnlo[0]/sum(Integral_amcatnlo),2)), 
                                                  "{} ({}%)".format(round(Integral_amcatnlo[1],2), round(100*Integral_amcatnlo[1]/sum(Integral_amcatnlo),2)), 
                                                  "{} ({}%)".format(round(Integral_amcatnlo[2],2), round(100*Integral_amcatnlo[2]/sum(Integral_amcatnlo),2)), 
                                                  "{} ({}%)".format(round(Integral_amcatnlo[3],2), round(100*Integral_amcatnlo[3]/sum(Integral_amcatnlo),2)), 
                                                  "{} ({}%)".format(round(Integral_amcatnlo[4],2), round(100*Integral_amcatnlo[4]/sum(Integral_amcatnlo),2))))
            madgraph_lines.append(f.format(stage, "{} ({}%)".format(round(Integral_madgraph[0],2), round(100*Integral_madgraph[0]/sum(Integral_madgraph),2)), 
                                                  "{} ({}%)".format(round(Integral_madgraph[1],2), round(100*Integral_madgraph[1]/sum(Integral_madgraph),2)), 
                                                  "{} ({}%)".format(round(Integral_madgraph[2],2), round(100*Integral_madgraph[2]/sum(Integral_madgraph),2)), 
                                                  "{} ({}%)".format(round(Integral_madgraph[3],2), round(100*Integral_madgraph[3]/sum(Integral_madgraph),2)), 
                                                  "{} ({}%)".format(round(Integral_madgraph[4],2), round(100*Integral_madgraph[4]/sum(Integral_madgraph),2))))
            sherpa_lines.append(f.format(stage, "{} ({}%)".format(round(Integral_sherpa[0],2), round(100*Integral_sherpa[0]/sum(Integral_sherpa),2)), 
                                                "{} ({}%)".format(round(Integral_sherpa[1],2), round(100*Integral_sherpa[1]/sum(Integral_sherpa),2)), 
                                                "{} ({}%)".format(round(Integral_sherpa[2],2), round(100*Integral_sherpa[2]/sum(Integral_sherpa),2)), 
                                                "{} ({}%)".format(round(Integral_sherpa[3],2), round(100*Integral_sherpa[3]/sum(Integral_sherpa),2)), 
                                                "{} ({}%)".format(round(Integral_sherpa[4],2), round(100*Integral_sherpa[4]/sum(Integral_sherpa),2))))
            
        print(Fore.GREEN + '')
        
        print(f.format("amcatnlo", "light", "none", "b", "cc", "c"))
        print(separator_line)
        for line in amcatnlo_lines:
            print(line)
        print(separator_line)
        print(separator_line)
            
        print(f.format("madgraph", "light", "none", "b", "cc", "c"))
        print(separator_line)
        for line in madgraph_lines:
            print(line)
        print(separator_line)
        print(separator_line)
            
        print(f.format("sherpa", "light", "none", "b", "cc", "c"))
        print(separator_line)
        for line in sherpa_lines:
            print(line)
            
        print(Style.RESET_ALL)
    else:
        print("Argument", args[1], "not known.")
    
    
    
    
    
    
    
    
    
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
