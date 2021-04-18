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
        leg.Add(histo)
    leg.SetLineWidth(0)
    return leg


def MC_stack(list_of_histos):
    hs = ROOT.THStack()

    color_palett = [860-5, 632+1, 800-3, 820-6, 920+1,
                    860-5, 632+1, 800-3, 820-6, 920+1]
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
        for MC_histo_key in histo_key_list[1:]:
            MC_histo = MC_files[i].Get(MC_histo_key)
            MC_histo.Scale(scale_facts[i])
            histos.append(MC_histo)

    rp = ratio_plot(histos[0], MC_stack(histos[1:]))
    canv = beautify_rp(rp, title, x_label, y_label, rp_label)
    return canv



## MAIN ##
if __name__ == "__main__":
    import os
    import sys
    args = sys.argv
    pwd = os.getcwd()

    DY_cross_section = 5765.4 # in pb
    DY_Data_Lumi = 49936600.918724045 # in 1/ub
    DY_Data_Lumi = DY_Data_Lumi / 1000000 # in 1/pb
    n_MC_events_DYToLL = 1206474 # for one file

    DY_lumi_scale = lumi_scale_factor(n_MC_events_DYToLL, DY_cross_section, DY_Data_Lumi)


    TTJets_cross_section = 831.76 # in pb
    n_MC_events_TTJets = 884637 # for one file

    TTJets_lumi_scale = lumi_scale_factor(n_MC_events_TTJets, TTJets_cross_section, DY_Data_Lumi)

    ## load data and MC files ##
    Data_path = os.path.join(pwd, args[1])
    Data_fname = os.path.split(args[1])[:-5]
    fData = ROOT.TFile(Data_path)
    print("Data_file:\t", Data_path)

    MC1_path = os.path.join(pwd, args[2])
    MC1_fname = os.path.split(args[2])[:-5]
    fMC1 = ROOT.TFile(MC1_path)
    print("MC file:\t", MC1_path)

    MC2_path = os.path.join(pwd, args[3])
    MC2_fname = os.path.split(args[3])[:-5]
    fMC2 = ROOT.TFile(MC2_path)
    print("MC file:\t", MC2_path)

    ## write to a new root file ##
    out_path = os.path.join(pwd, args[-1])
    print("output path:\t", out_path)
    fout = ROOT.TFile(out_path, 'RECREATE')

    ## ratio plot with MC stack ##
    ## Z mass ##
    Z_mass_histo_keys = ["Data_event_Muon_channel_Z_mass",
                         "b_event_Muon_channel_Z_mass",
                         "cc_event_Muon_channel_Z_mass",
                         "c_event_Muon_channel_Z_mass",
                         "light_event_Muon_channel_Z_mass",
                         "none_event_Muon_channel_Z_mass"]
    Z_mass_canv = make_rp("Z mass", "mass /GeV", "amount of muon pairs", "MC/Data", fData, [fMC1, fMC2], Z_mass_histo_keys, [DY_lumi_scale, TTJets_lumi_scale])
    Z_mass_canv.Write()

    ## Z pt ##
    Z_pt_histo_keys = ["Data_event_Muon_channel_Z_pt",
                         "b_event_Muon_channel_Z_pt",
                         "cc_event_Muon_channel_Z_pt",
                         "c_event_Muon_channel_Z_pt",
                         "light_event_Muon_channel_Z_pt",
                         "none_event_Muon_channel_Z_pt"]
    Z_pt_canv = make_rp("Z p_{T}", "p_{T} /GeV", "amount of muon pairs", "MC/Data", fData, [fMC1, fMC2], Z_pt_histo_keys, [DY_lumi_scale, TTJets_lumi_scale])
    Z_pt_canv.Write()


    fout.Close()

input("close")

