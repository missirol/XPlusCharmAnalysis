import ROOT
import numpy as np
import matplotlib
#matplotlib.use('GTK3Cairo')
import matplotlib.pyplot as plt



def ROC_curve(histo_backgr, histo_signal):
    #bin_width = histo_signal.GetXaxis().GetBinWidth(1)
    n_bins = histo_signal.GetNbinsX()
    lower_edge = histo_signal.FindBin(0)

    signal_ratio = []
    backgr_ratio = []

    for i in range(lower_edge,n_bins):
        tot_signal_integral = histo_signal.Integral(lower_edge, n_bins)
        tot_backgr_integral = histo_backgr.Integral(lower_edge, n_bins)
        signal_integral     = histo_signal.Integral(i, n_bins)
        backgr_integral     = histo_backgr.Integral(i, n_bins)

        if(tot_signal_integral == 0 or tot_backgr_integral == 0):
            continue
        signal_ratio.append(signal_integral/tot_signal_integral)
        backgr_ratio.append(backgr_integral/tot_backgr_integral)
    return [backgr_ratio, signal_ratio]
 


def merge_all_event_flavours(t_file, event_type):
    ## load histos from TFile ##
    histo_b_event_b_CSV_CvsL  = t_file.Get(event_type + "_b_event_Jet_true_b_DeepCSV_CvsL")
    histo_b_event_b_Flav_CvsL = t_file.Get(event_type + "_b_event_Jet_true_b_DeepFlav_CvsL")

    histo_b_event_b_CSV_CvsB  = t_file.Get(event_type + "_b_event_Jet_true_b_DeepCSV_CvsB")
    histo_b_event_b_Flav_CvsB = t_file.Get(event_type + "_b_event_Jet_true_b_DeepFlav_CvsB")

    histo_b_event_c_CSV_CvsL  = t_file.Get(event_type + "_b_event_Jet_true_c_DeepCSV_CvsL")
    histo_b_event_c_Flav_CvsL = t_file.Get(event_type + "_b_event_Jet_true_c_DeepFlav_CvsL")

    histo_b_event_c_CSV_CvsB  = t_file.Get(event_type + "_b_event_Jet_true_c_DeepCSV_CvsB")
    histo_b_event_c_Flav_CvsB = t_file.Get(event_type + "_b_event_Jet_true_c_DeepFlav_CvsB")

    histo_b_event_other_CSV_CvsL  = t_file.Get(event_type + "_b_event_Jet_true_otherFlav_DeepCSV_CvsL")
    histo_b_event_other_Flav_CvsL = t_file.Get(event_type + "_b_event_Jet_true_otherFlav_DeepFlav_CvsL")

    histo_b_event_other_CSV_CvsB  = t_file.Get(event_type + "_b_event_Jet_true_otherFlav_DeepCSV_CvsB")
    histo_b_event_other_Flav_CvsB = t_file.Get(event_type + "_b_event_Jet_true_otherFlav_DeepFlav_CvsB")

    histo_cc_event_b_CSV_CvsL  = t_file.Get(event_type + "_cc_event_Jet_true_b_DeepCSV_CvsL")
    histo_cc_event_b_Flav_CvsL = t_file.Get(event_type + "_cc_event_Jet_true_b_DeepFlav_CvsL")

    histo_cc_event_b_CSV_CvsB  = t_file.Get(event_type + "_cc_event_Jet_true_b_DeepCSV_CvsB")
    histo_cc_event_b_Flav_CvsB = t_file.Get(event_type + "_cc_event_Jet_true_b_DeepFlav_CvsB")

    histo_cc_event_c_CSV_CvsL  = t_file.Get(event_type + "_cc_event_Jet_true_c_DeepCSV_CvsL")
    histo_cc_event_c_Flav_CvsL = t_file.Get(event_type + "_cc_event_Jet_true_c_DeepFlav_CvsL")

    histo_cc_event_c_CSV_CvsB  = t_file.Get(event_type + "_cc_event_Jet_true_c_DeepCSV_CvsB")
    histo_cc_event_c_Flav_CvsB = t_file.Get(event_type + "_cc_event_Jet_true_c_DeepFlav_CvsB")

    histo_cc_event_other_CSV_CvsL  = t_file.Get(event_type + "_cc_event_Jet_true_otherFlav_DeepCSV_CvsL")
    histo_cc_event_other_Flav_CvsL = t_file.Get(event_type + "_cc_event_Jet_true_otherFlav_DeepFlav_CvsL")

    histo_cc_event_other_CSV_CvsB  = t_file.Get(event_type + "_cc_event_Jet_true_otherFlav_DeepCSV_CvsB")
    histo_cc_event_other_Flav_CvsB = t_file.Get(event_type + "_cc_event_Jet_true_otherFlav_DeepFlav_CvsB")

    histo_c_event_b_CSV_CvsL  = t_file.Get(event_type + "_c_event_Jet_true_b_DeepCSV_CvsL")
    histo_c_event_b_Flav_CvsL = t_file.Get(event_type + "_c_event_Jet_true_b_DeepFlav_CvsL")

    histo_c_event_b_CSV_CvsB  = t_file.Get(event_type + "_c_event_Jet_true_b_DeepCSV_CvsB")
    histo_c_event_b_Flav_CvsB = t_file.Get(event_type + "_c_event_Jet_true_b_DeepFlav_CvsB")

    histo_c_event_c_CSV_CvsL  = t_file.Get(event_type + "_c_event_Jet_true_c_DeepCSV_CvsL")
    histo_c_event_c_Flav_CvsL = t_file.Get(event_type + "_c_event_Jet_true_c_DeepFlav_CvsL")

    histo_c_event_c_CSV_CvsB  = t_file.Get(event_type + "_c_event_Jet_true_c_DeepCSV_CvsB")
    histo_c_event_c_Flav_CvsB = t_file.Get(event_type + "_c_event_Jet_true_c_DeepFlav_CvsB")

    histo_c_event_other_CSV_CvsL  = t_file.Get(event_type + "_c_event_Jet_true_otherFlav_DeepCSV_CvsL")
    histo_c_event_other_Flav_CvsL = t_file.Get(event_type + "_c_event_Jet_true_otherFlav_DeepFlav_CvsL")

    histo_c_event_other_CSV_CvsB  = t_file.Get(event_type + "_c_event_Jet_true_otherFlav_DeepCSV_CvsB")
    histo_c_event_other_Flav_CvsB = t_file.Get(event_type + "_c_event_Jet_true_otherFlav_DeepFlav_CvsB")

    histo_light_event_b_CSV_CvsL  = t_file.Get(event_type + "_light_event_Jet_true_b_DeepCSV_CvsL")
    histo_light_event_b_Flav_CvsL = t_file.Get(event_type + "_light_event_Jet_true_b_DeepFlav_CvsL")

    histo_light_event_b_CSV_CvsB  = t_file.Get(event_type + "_light_event_Jet_true_b_DeepCSV_CvsB")
    histo_light_event_b_Flav_CvsB = t_file.Get(event_type + "_light_event_Jet_true_b_DeepFlav_CvsB")

    histo_light_event_c_CSV_CvsL  = t_file.Get(event_type + "_light_event_Jet_true_c_DeepCSV_CvsL")
    histo_light_event_c_Flav_CvsL = t_file.Get(event_type + "_light_event_Jet_true_c_DeepFlav_CvsL")

    histo_light_event_c_CSV_CvsB  = t_file.Get(event_type + "_light_event_Jet_true_c_DeepCSV_CvsB")
    histo_light_event_c_Flav_CvsB = t_file.Get(event_type + "_light_event_Jet_true_c_DeepFlav_CvsB")

    histo_light_event_other_CSV_CvsL  = t_file.Get(event_type + "_light_event_Jet_true_otherFlav_DeepCSV_CvsL")
    histo_light_event_other_Flav_CvsL = t_file.Get(event_type + "_light_event_Jet_true_otherFlav_DeepFlav_CvsL")

    histo_light_event_other_CSV_CvsB  = t_file.Get(event_type + "_light_event_Jet_true_otherFlav_DeepCSV_CvsB")
    histo_light_event_other_Flav_CvsB = t_file.Get(event_type + "_light_event_Jet_true_otherFlav_DeepFlav_CvsB")

    histo_none_event_b_CSV_CvsL  = t_file.Get(event_type + "_none_event_Jet_true_b_DeepCSV_CvsL")
    histo_none_event_b_Flav_CvsL = t_file.Get(event_type + "_none_event_Jet_true_b_DeepFlav_CvsL")

    histo_none_event_b_CSV_CvsB  = t_file.Get(event_type + "_none_event_Jet_true_b_DeepCSV_CvsB")
    histo_none_event_b_Flav_CvsB = t_file.Get(event_type + "_none_event_Jet_true_b_DeepFlav_CvsB")

    histo_none_event_c_CSV_CvsL  = t_file.Get(event_type + "_none_event_Jet_true_c_DeepCSV_CvsL")
    histo_none_event_c_Flav_CvsL = t_file.Get(event_type + "_none_event_Jet_true_c_DeepFlav_CvsL")

    histo_none_event_c_CSV_CvsB  = t_file.Get(event_type + "_none_event_Jet_true_c_DeepCSV_CvsB")
    histo_none_event_c_Flav_CvsB = t_file.Get(event_type + "_none_event_Jet_true_c_DeepFlav_CvsB")

    histo_none_event_other_CSV_CvsL  = t_file.Get(event_type + "_none_event_Jet_true_otherFlav_DeepCSV_CvsL")
    histo_none_event_other_Flav_CvsL = t_file.Get(event_type + "_none_event_Jet_true_otherFlav_DeepFlav_CvsL")

    histo_none_event_other_CSV_CvsB  = t_file.Get(event_type + "_none_event_Jet_true_otherFlav_DeepCSV_CvsB")
    histo_none_event_other_Flav_CvsB = t_file.Get(event_type + "_none_event_Jet_true_otherFlav_DeepFlav_CvsB")

    ## define histos to combine the event flavours
    histo_true_b_CSV_CvsL = histo_b_event_b_CSV_CvsL
    histo_true_b_CSV_CvsL.Add(histo_cc_event_b_CSV_CvsL)
    histo_true_b_CSV_CvsL.Add(histo_c_event_b_CSV_CvsL)
    histo_true_b_CSV_CvsL.Add(histo_light_event_b_CSV_CvsL)
    histo_true_b_CSV_CvsL.Add(histo_none_event_b_CSV_CvsL)
    histo_true_c_CSV_CvsL = histo_b_event_c_CSV_CvsL
    histo_true_c_CSV_CvsL.Add(histo_cc_event_c_CSV_CvsL)
    histo_true_c_CSV_CvsL.Add(histo_c_event_c_CSV_CvsL)
    histo_true_c_CSV_CvsL.Add(histo_light_event_c_CSV_CvsL)
    histo_true_c_CSV_CvsL.Add(histo_none_event_c_CSV_CvsL)
    histo_true_other_CSV_CvsL= histo_b_event_other_CSV_CvsL
    histo_true_other_CSV_CvsL.Add(histo_cc_event_other_CSV_CvsL)
    histo_true_other_CSV_CvsL.Add(histo_c_event_other_CSV_CvsL)
    histo_true_other_CSV_CvsL.Add(histo_light_event_other_CSV_CvsL)
    histo_true_other_CSV_CvsL.Add(histo_none_event_other_CSV_CvsL)

    histo_true_b_CSV_CvsB = histo_b_event_b_CSV_CvsB
    histo_true_b_CSV_CvsB.Add(histo_cc_event_b_CSV_CvsB)
    histo_true_b_CSV_CvsB.Add(histo_c_event_b_CSV_CvsB)
    histo_true_b_CSV_CvsB.Add(histo_light_event_b_CSV_CvsB)
    histo_true_b_CSV_CvsB.Add(histo_none_event_b_CSV_CvsB)
    histo_true_c_CSV_CvsB = histo_b_event_c_CSV_CvsB
    histo_true_c_CSV_CvsB.Add(histo_cc_event_c_CSV_CvsB)
    histo_true_c_CSV_CvsB.Add(histo_c_event_c_CSV_CvsB)
    histo_true_c_CSV_CvsB.Add(histo_light_event_c_CSV_CvsB)
    histo_true_c_CSV_CvsB.Add(histo_none_event_c_CSV_CvsB)
    histo_true_other_CSV_CvsB = histo_b_event_other_CSV_CvsB
    histo_true_other_CSV_CvsB.Add(histo_cc_event_other_CSV_CvsB)
    histo_true_other_CSV_CvsB.Add(histo_c_event_other_CSV_CvsB)
    histo_true_other_CSV_CvsB.Add(histo_light_event_other_CSV_CvsB)
    histo_true_other_CSV_CvsB.Add(histo_none_event_other_CSV_CvsB)

    histo_true_b_Flav_CvsL = histo_b_event_b_Flav_CvsL
    histo_true_b_Flav_CvsL.Add(histo_cc_event_b_Flav_CvsL)
    histo_true_b_Flav_CvsL.Add(histo_c_event_b_Flav_CvsL)
    histo_true_b_Flav_CvsL.Add(histo_light_event_b_Flav_CvsL)
    histo_true_b_Flav_CvsL.Add(histo_none_event_b_Flav_CvsL)
    histo_true_c_Flav_CvsL = histo_b_event_c_Flav_CvsL
    histo_true_c_Flav_CvsL.Add(histo_cc_event_c_Flav_CvsL)
    histo_true_c_Flav_CvsL.Add(histo_c_event_c_Flav_CvsL)
    histo_true_c_Flav_CvsL.Add(histo_light_event_c_Flav_CvsL)
    histo_true_c_Flav_CvsL.Add(histo_none_event_c_Flav_CvsL)
    histo_true_other_Flav_CvsL = histo_b_event_other_Flav_CvsL
    histo_true_other_Flav_CvsL.Add(histo_cc_event_other_Flav_CvsL)
    histo_true_other_Flav_CvsL.Add(histo_c_event_other_Flav_CvsL)
    histo_true_other_Flav_CvsL.Add(histo_light_event_other_Flav_CvsL)
    histo_true_other_Flav_CvsL.Add(histo_none_event_other_Flav_CvsL)

    histo_true_b_Flav_CvsB = histo_b_event_b_Flav_CvsB
    histo_true_b_Flav_CvsB.Add(histo_cc_event_b_Flav_CvsB)
    histo_true_b_Flav_CvsB.Add(histo_c_event_b_Flav_CvsB)
    histo_true_b_Flav_CvsB.Add(histo_light_event_b_Flav_CvsB)
    histo_true_b_Flav_CvsB.Add(histo_none_event_b_Flav_CvsB)
    histo_true_c_Flav_CvsB = histo_b_event_c_Flav_CvsB
    histo_true_c_Flav_CvsB.Add(histo_cc_event_c_Flav_CvsB)
    histo_true_c_Flav_CvsB.Add(histo_c_event_c_Flav_CvsB)
    histo_true_c_Flav_CvsB.Add(histo_light_event_c_Flav_CvsB)
    histo_true_c_Flav_CvsB.Add(histo_none_event_c_Flav_CvsB)
    histo_true_other_Flav_CvsB = histo_b_event_other_Flav_CvsB
    histo_true_other_Flav_CvsB.Add(histo_cc_event_other_Flav_CvsB)
    histo_true_other_Flav_CvsB.Add(histo_c_event_other_Flav_CvsB)
    histo_true_other_Flav_CvsB.Add(histo_light_event_other_Flav_CvsB)
    histo_true_other_Flav_CvsB.Add(histo_none_event_other_Flav_CvsB)

    output_dict ={"CvsL" : {"CSV" : {"true_b" : histo_true_b_CSV_CvsL, "true_c" : histo_true_c_CSV_CvsL, "true_other" : histo_true_other_CSV_CvsL}, 
                            "Flav" : {"true_b" : histo_true_b_Flav_CvsL, "true_c" : histo_true_c_Flav_CvsL, "true_other" : histo_true_other_Flav_CvsL}
                           },
                  "CvsB" : {"CSV" : {"true_b" : histo_true_b_CSV_CvsB, "true_c" : histo_true_c_CSV_CvsB, "true_other" : histo_true_other_CSV_CvsB}, 
                            "Flav" : {"true_b" : histo_true_b_Flav_CvsB, "true_c" : histo_true_c_Flav_CvsB, "true_other" : histo_true_other_Flav_CvsB}
                           }
                 }

    return output_dict


def plot_ROC_curves2(t_file, event_type, discriminator, output_path):
    ## get histos ##
    histo_b_CSV_CvsB  = merge_all_event_flavours(t_file, event_type)["CvsB"]["CSV"]["true_b"]
    histo_b_Flav_CvsB = merge_all_event_flavours(t_file, event_type)["CvsB"]["Flav"]["true_b"]

    histo_c_CSV_CvsB  = merge_all_event_flavours(t_file, event_type)["CvsB"]["CSV"]["true_c"]
    histo_c_Flav_CvsB = merge_all_event_flavours(t_file, event_type)["CvsB"]["Flav"]["true_c"]

    histo_c_CSV_CvsL  = merge_all_event_flavours(t_file, event_type)["CvsL"]["CSV"]["true_c"]
    histo_c_Flav_CvsL = merge_all_event_flavours(t_file, event_type)["CvsL"]["Flav"]["true_c"]

    histo_other_CSV_CvsL  = merge_all_event_flavours(t_file, event_type)["CvsL"]["CSV"]["true_other"]
    histo_other_Flav_CvsL = merge_all_event_flavours(t_file, event_type)["CvsL"]["Flav"]["true_other"]


    ## get ROC curve data ##
    ROC11 = ROC_curve(histo_b_CSV_CvsB, histo_c_CSV_CvsB)
    ROC12 = ROC_curve(histo_b_Flav_CvsB, histo_c_Flav_CvsB)

    ROC41 = ROC_curve(histo_other_CSV_CvsL, histo_c_CSV_CvsL)
    ROC42 = ROC_curve(histo_other_Flav_CvsL, histo_c_Flav_CvsL)

    ## reference line
    x = np.linspace(0,1,101)
    y = x

    ## plot the data
    fig = plt.figure(figsize=[5,5])
    ax = fig.add_axes([0.15,0.1,0.8,0.8])

    ax.set_title("ROC curve - " + discriminator)
    ax.set_xlabel("false positive rate")
    ax.set_ylabel("true positive rate")

    g1 = ax.plot(x,y, "--")

    if discriminator == "CvsB":
        g11 = ax.plot(ROC11[0], ROC11[1])
        g12 = ax.plot(ROC12[0], ROC12[1])
    elif discriminator == "CvsL":
        g41 = ax.plot(ROC41[0], ROC41[1])
        g42 = ax.plot(ROC42[0], ROC42[1])

    ax.grid(b=True, which='both', axis='both')

    mylabels = []
    mylabels.append("f(x) = x")
    if discriminator == "CvsB":
        mylabels.append("true b DeepCSV  CvsB")
        mylabels.append("true b DeepFlav CvsB")
    elif discriminator == "CvsL":
        mylabels.append("true light DeepCSV  CvsL")
        mylabels.append("true light DeepFlav CvsL")
    ax.legend(labels=mylabels, loc="lower right")
    fig.savefig(output_path, dpi=150)


def plot_ROC_curves_strange(t_file, event_type, discriminator, output_path):
    ## get histos ##
    histo_b_CSV_CvsB  = merge_all_event_flavours(t_file, event_type)["CvsB"]["CSV"]["true_b"]
    histo_b_Flav_CvsB = merge_all_event_flavours(t_file, event_type)["CvsB"]["Flav"]["true_b"]

    histo_c_CSV_CvsB  = merge_all_event_flavours(t_file, event_type)["CvsB"]["CSV"]["true_c"]
    histo_c_Flav_CvsB = merge_all_event_flavours(t_file, event_type)["CvsB"]["Flav"]["true_c"]

    histo_c_CSV_CvsL  = merge_all_event_flavours(t_file, event_type)["CvsL"]["CSV"]["true_c"]
    histo_c_Flav_CvsL = merge_all_event_flavours(t_file, event_type)["CvsL"]["Flav"]["true_c"]

    histo_other_CSV_CvsL  = merge_all_event_flavours(t_file, event_type)["CvsL"]["CSV"]["true_other"]
    histo_other_Flav_CvsL = merge_all_event_flavours(t_file, event_type)["CvsL"]["Flav"]["true_other"]


    ## get ROC curve data ##
    ROC11 = ROC_curve(histo_b_CSV_CvsB, histo_c_CSV_CvsB)
    ROC12 = ROC_curve(histo_b_Flav_CvsB, histo_c_Flav_CvsB)

    ROC41 = ROC_curve(histo_other_CSV_CvsL, histo_c_CSV_CvsL)
    ROC42 = ROC_curve(histo_other_Flav_CvsL, histo_c_Flav_CvsL)

    ## reference line
    x = np.linspace(0,1,101)
    y = x

    ## plot the data
    fig = plt.figure(figsize=[5,5])
    ax = fig.add_axes([0.15,0.1,0.8,0.8])

    ax.set_title("ROC curve - " + discriminator)
    ax.set_ylabel("mistagging rate")
    ax.set_xlabel("tagging efficiency")

    g1 = ax.plot(x,y, "--")

    if discriminator == "CvsB":
        g11 = ax.semilogy(ROC11[1], ROC11[0])
        g12 = ax.semilogy(ROC12[1], ROC12[0])
    elif discriminator == "CvsL":
        g41 = ax.semilogy(ROC41[1], ROC41[0])
        g42 = ax.semilogy(ROC42[1], ROC42[0])

    ax.grid(b=True, which='both', axis='both')
    ax.set_xlim([0.,1.])
    ax.set_ylim([10**(-3),10**0])

    mylabels = []
    mylabels.append("f(x) = x")
    if discriminator == "CvsB":
        mylabels.append("true b DeepCSV  CvsB")
        mylabels.append("true b DeepFlav CvsB")
    elif discriminator == "CvsL":
        mylabels.append("true light DeepCSV  CvsL")
        mylabels.append("true light DeepFlav CvsL")
    ax.legend(labels=mylabels, loc="lower right")
    fig.savefig(output_path, dpi=150)

def plot_ROC_curves(t_file, event_type, event_flavour, output_path):
    reduced = False
    ## load histos from TFile ##
    if not reduced:
        histo_b_CSV_CvsL  = t_file.Get(event_type + "_" + event_flavour + "_event_Jet_true_b_DeepCSV_CvsL")
        histo_b_Flav_CvsL = t_file.Get(event_type + "_" + event_flavour + "_event_Jet_true_b_DeepFlav_CvsL")

    histo_b_CSV_CvsB  = t_file.Get(event_type + "_" + event_flavour + "_event_Jet_true_b_DeepCSV_CvsB")
    histo_b_Flav_CvsB = t_file.Get(event_type + "_" + event_flavour + "_event_Jet_true_b_DeepFlav_CvsB")

    histo_c_CSV_CvsL  = t_file.Get(event_type + "_" + event_flavour + "_event_Jet_true_c_DeepCSV_CvsL")
    histo_c_Flav_CvsL = t_file.Get(event_type + "_" + event_flavour + "_event_Jet_true_c_DeepFlav_CvsL")

    histo_c_CSV_CvsB  = t_file.Get(event_type + "_" + event_flavour + "_event_Jet_true_c_DeepCSV_CvsB")
    histo_c_Flav_CvsB = t_file.Get(event_type + "_" + event_flavour + "_event_Jet_true_c_DeepFlav_CvsB")

    histo_other_CSV_CvsL  = t_file.Get(event_type + "_" + event_flavour + "_event_Jet_true_otherFlav_DeepCSV_CvsL")
    histo_other_Flav_CvsL = t_file.Get(event_type + "_" + event_flavour + "_event_Jet_true_otherFlav_DeepFlav_CvsL")

    if not reduced:
        histo_other_CSV_CvsB  = t_file.Get(event_type + "_" + event_flavour + "_event_Jet_true_otherFlav_DeepCSV_CvsB")
        histo_other_Flav_CvsB = t_file.Get(event_type + "_" + event_flavour + "_event_Jet_true_otherFlav_DeepFlav_CvsB")

    ## get ROC curve data ##
    ROC11 = ROC_curve(histo_b_CSV_CvsB, histo_c_CSV_CvsB)
    ROC12 = ROC_curve(histo_b_Flav_CvsB, histo_c_Flav_CvsB)

    if not reduced:
        ROC21 = ROC_curve(histo_b_CSV_CvsL, histo_c_CSV_CvsL)
        ROC22 = ROC_curve(histo_b_Flav_CvsL, histo_c_Flav_CvsL)

        ROC31 = ROC_curve(histo_other_CSV_CvsB, histo_c_CSV_CvsB)
        ROC32 = ROC_curve(histo_other_Flav_CvsB, histo_c_Flav_CvsB)

    ROC41 = ROC_curve(histo_other_CSV_CvsL, histo_c_CSV_CvsL)
    ROC42 = ROC_curve(histo_other_Flav_CvsL, histo_c_Flav_CvsL)

    ## reference line
    x = np.linspace(0,1,101)
    y = x

    ## plot the data
    fig = plt.figure()
    ax = fig.add_axes([0.1,0.1,0.8,0.8])

    ax.set_title("ROC curve - " + event_flavour + " event")
    ax.set_xlabel("false positive rate")
    ax.set_ylabel("true positive rate")

    g1 = ax.plot(x,y, "--")

    g11 = ax.plot(ROC11[0], ROC11[1])
    g12 = ax.plot(ROC12[0], ROC12[1])

    if not reduced:
        g21 = ax.plot(ROC21[0], ROC21[1])
        g22 = ax.plot(ROC22[0], ROC22[1])

        g31 = ax.plot(ROC31[0], ROC31[1])
        g32 = ax.plot(ROC32[0], ROC32[1])

    g41 = ax.plot(ROC41[0], ROC41[1])
    g42 = ax.plot(ROC42[0], ROC42[1])

    ax.grid(b=True, which='major', axis='both')

    mylabels = []
    mylabels.append("f(x) = x")
    mylabels.append("true b DeepCSV  CvsB")
    mylabels.append("true b DeepFlav CvsB")
    if not reduced:
        mylabels.append("true b DeepCSV  CvsL")
        mylabels.append("true b DeepFlav CvsL")
        mylabels.append("true light DeepCSV  CvsB")
        mylabels.append("true light DeepFlav CvsB")
    mylabels.append("true light DeepCSV  CvsL")
    mylabels.append("true light DeepFlav CvsL")
    ax.legend(labels=mylabels, loc="lower right")
    fig.savefig(output_path, dpi=150)
    #plt.show()

if __name__ == '__main__':
    import os
    import sys
    args = sys.argv

    #path = "ROOT_files/tmp_out_MC64.root"
    path = args[1]

    #out_fname = "MC64"
    #out_fname = os.path.split(path)[1][8:-5]
    #out_dir = "ROC_pdf/"
    out_dir = args[2]
    out_fname = os.path.split(args[1])[1][:-5]


    myfile = ROOT.TFile(path)

    event_type = "tt" #"Z"
    event_flavours = ["b", "cc", "c", "light"]

    for flavour in event_flavours:
        out_path = os.path.join(out_dir, out_fname + "_Z_" + flavour + "_ROC.pdf")
        plot_ROC_curves(myfile, event_type, flavour, out_path)
        print("plot created:", out_path)
         
    discriminators = ["CvsL", "CvsB"]
    for discriminator in discriminators:
        out_path = os.path.join(out_dir, out_fname + "_Z_" + discriminator + "_ROC.pdf")
        plot_ROC_curves2(myfile, event_type, discriminator, out_path)
        print("plot created:", out_path)

        out_path = os.path.join(out_dir, out_fname + "_Z_" + discriminator + "_strange" + "_ROC.pdf")
        plot_ROC_curves_strange(myfile, event_type, discriminator, out_path)
        print("plot created:", out_path)
        
#input("close")
