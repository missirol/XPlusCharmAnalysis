import ROOT
import numpy as np
import time

def muon_sieve(event, muon_indices, muon_iso_tightness, muon_pt_leading, muon_pt_subleading, muon_eta_cut):
    good_muons = []
    better_muons = []
    for i in range(len(muon_indices)):
        muon_Idx = muon_indices[i]
        #pass_eta_cut = abs(event.Muon_eta[muon_Idx]) < muon_eta_cut
        #pass_isolation = abs(event.Muon_pfRelIso04_all[muon_Idx]) < muon_iso_tightness
        #pass_subleading_pt_cut = abs(event.Muon_pt[muon_Idx]) > muon_pt_subleading
        #pass_tightId = event.Muon_tightId[muon_Idx]
        if (abs(event.Muon_eta[muon_Idx]) < muon_eta_cut and
            abs(event.Muon_pfRelIso04_all[muon_Idx]) < muon_iso_tightness and
            abs(event.Muon_pt[muon_Idx]) > muon_pt_subleading and
            event.Muon_tightId[muon_Idx]):
            #(pass_eta_cut and pass_isolation and pass_subleading_pt_cut and pass_tightId):
            good_muons.append(muon_Idx)

    charge_sum = 0
    has_leading_pt_muon = False
    for muon_Idx in good_muons:
        charge_sum = charge_sum + event.Muon_charge[muon_Idx]
        if event.Muon_pt[muon_Idx] > muon_pt_leading:
            has_leading_pt_muon = True;

    if event.HLT_IsoMu24 and has_leading_pt_muon and (abs(charge_sum) != len(good_muons)):
        better_muons = good_muons

    return better_muons

def muon_pair_p4(event, muon_indices):
    muon1p4 = ROOT.Math.PtEtaPhiMVector(event.Muon_pt[muon_indices[0]],
                                        event.Muon_eta[muon_indices[0]],
                                        event.Muon_phi[muon_indices[0]],
                                        event.Muon_mass[muon_indices[0]])
    muon2p4 = ROOT.Math.PtEtaPhiMVector(event.Muon_pt[muon_indices[1]],
                                        event.Muon_eta[muon_indices[1]],
                                        event.Muon_phi[muon_indices[1]],
                                        event.Muon_mass[muon_indices[1]])
    return muon1p4 + muon2p4

def jet_p4(event, jet_index):
    return ROOT.Math.PtEtaPhiMVector(event.Jet_pt[jet_index],
                                     event.Jet_eta[jet_index],
                                     event.Jet_phi[jet_index],
                                     event.Jet_mass[jet_index])

def mass_window(event, muon_indices, mass_center, mass_margin):
    if (abs(muon_pair_p4(event, muon_indices).M() - mass_center) < mass_margin): 
        return muon_indices
    else:
        return []


def deltaPhi(phi1, phi2):
  dphi = abs(phi1 - phi2);
  if dphi > np.pi:
      dphi -= 2 * np.pi
  return dphi

def deltaR2(eta1, phi1, eta2, phi2):
    return (eta1 - eta2)**2 + deltaPhi(phi1, phi2)**2

def openingAngle(vec1, vec2):
    abs_vec1 = np.sqrt(vec1.X()**2 + vec1.Y()**2 + vec1.Z()**2)
    abs_vec2 = np.sqrt(vec2.X()**2 + vec2.Y()**2 + vec2.Z()**2)

    vec1_dot_vec2 = vec1.X()*vec2.X() + vec1.Y()*vec2.Y() + vec1.Z()*vec2.Z()
    return np.arccos(vec1_dot_vec2 / (abs_vec1 * abs_vec2))



def jet_sieve(event,
              jet_indices,
              muon_indices,
              least_jet_Id,
              least_jet_puId,
              jet_pt_cut,
              jet_eta_cut,
              deltaR_cut):
    good_jets = []
    for jet_Idx in jet_indices:
        pass_loose_Id = event.Jet_jetId[jet_Idx] >= least_jet_Id

        pass_puId = True
        if(event.Jet_pt[jet_Idx] < 50):
            pass_puId = event.Jet_puId[jet_Idx] >= least_jet_puId

        pass_jet_eta_cut = abs(event.Jet_eta[jet_Idx]) < jet_eta_cut
        pass_jet_pt_cut = event.Jet_pt[jet_Idx] > jet_pt_cut

        ## muon cleaning ##
        intersec_signal_muon = False
        if(np.sqrt(deltaR2(event.Jet_eta[jet_Idx], event.Jet_phi[jet_Idx], event.Muon_eta[muon_indices[0]], event.Muon_phi[muon_indices[0]])) < deltaR_cut or 
           np.sqrt(deltaR2(event.Jet_eta[jet_Idx], event.Jet_phi[jet_Idx], event.Muon_eta[muon_indices[1]], event.Muon_phi[muon_indices[1]])) < deltaR_cut):
            intersec_signal_muon = True

        if pass_loose_Id and pass_puId and pass_jet_eta_cut and pass_jet_pt_cut and not intersec_signal_muon:
            good_jets.append(jet_Idx)

    return good_jets


def event_flavour(event, genjet_pt_cut, genjet_eta_cut):
    nb = 0
    nc = 0
    nlight = 0
    if event.nGenJet == 0:
        return "none"
    else:
        for genjet_Idx in range(event.nGenJet):
            if (abs(event.GenJet_eta[genjet_Idx]) >= genjet_eta_cut or event.GenJet_pt[genjet_Idx] <= genjet_pt_cut):
                continue
            gen_hadrFlav = event.GenJet_hadronFlavour[genjet_Idx]
            if gen_hadrFlav == 5:
                nb += 1
            elif gen_hadrFlav == 4:
                nc += 1
            else:
                nlight += 1
        
        if nb > 0:
            return "b"
        elif nc == 1:
            return "c"
        elif nc > 1:
            return "cc"
        elif nlight > 0:
            return "light"
        else:
            return "none"


def DeepCSV_CvsB(Pc, Pb_bb) :
    if (Pc < 0 or Pb_bb < 0):
        return -1
    else:
        return Pc/(Pc+Pb_bb)

def DeepCSV_CvsL(Pc, Pb_bb) :
    if (Pc < 0 or Pb_bb < 0):
        return -1
    else :
        Pudsg = 1 - Pc - Pb_bb
    return Pc/(Pc+Pudsg)

def DeepFlav_CvsB(Pc, Pb_bb_lepb):
    return Pc/(Pc+Pb_bb_lepb)

def DeepFlav_CvsL(Pc, Pb_bb_lepb): 
    Pudsg = 1 - Pc - Pb_bb_lepb
    return Pc/(Pc+Pudsg)





#########################################
#############     MAIN     ##############
#########################################
if __name__ == '__main__':
    import os
    import sys
    args = sys.argv
    pwd = os.getcwd()

    tfile = ROOT.TFile.Open(os.path.join(pwd, args[1]))
    ttree = tfile.Get('Events')

    nEvent = 0
    maxEvents = 1200000
    nBins = int(np.sqrt(maxEvents/10))

    ###############
    ## variables ##
    ###############

    #is_MC_analysis_          = true
    #with_pileup_reweighting_ = true
    muon_iso_tightness_      = 0.15
    muon_pt_leading_         = 26.
    muon_pt_subleading_      = 10.
    muon_eta_                = 2.4
    muon_Z_margin_           = 20.
    least_jet_Id_            = 3
    least_jet_puId_          = 4
    jet_pt_cut_              = 20.
    jet_eta_cut_             = 2.5
    deltaR_cut_              = 0.4
    genjet_pt_cut_           = 10.
    genjet_eta_cut_          = 2.5
    DeepCSV_b_tag_cut_       = 0.8953
    DeepCSV_CvsL_c_tag_cut_  = 0.59
    DeepCSV_CvsB_c_tag_cut_  = 0.05
    DeepFlav_b_tag_cut_      = 0.7221
    DeepFlav_CvsL_c_tag_cut_ = 0.48
    DeepFlav_CvsB_c_tag_cut_ = 0.05


    ############################
    ## initiallize histograms ##
    ############################

    ## Z histograms ##
    Z_pt_hist = ROOT.TH1D("Z_pt_hist", "Z p_{T}", 100, 0, 200)
    Z_mass_hist = ROOT.TH1D("Z_mass_hist", "Z mass", 100, 91.-muon_Z_margin_, 91.+muon_Z_margin_)
    Z_eta_hist = ROOT.TH1D("Z_eta_hist", "Z #\eta", 100, -6, 6)
    Z_phi_hist = ROOT.TH1D("Z_phi_hist", "Z #\phi", 100, -4, 4)


    ## opening angle vs Jet mass ##
    oAngle_cJetMass_hist = ROOT.TH2D("oAngle_cJetMass_hist", "opening angle vs c jet mass", nBins, 0, 50, nBins, 0, np.pi)
    oAngle_bJetMass_hist = ROOT.TH2D("oAngle_bJetMass_hist", "opening angle vs b jet mass", nBins, 0, 50, nBins, 0, np.pi)
    oAngle_lJetMass_hist = ROOT.TH2D("oAngle_lJetMass_hist", "opening angle vs light jet mass", nBins, 0, 50, nBins, 0, np.pi)

    ################
    ## event loop ##
    ################
    time_event_loop_start = time.time()
    for evt in ttree:
        if nEvent >= maxEvents: break
        nEvent += 1

        if nEvent%1000 == 0:
            print(nEvent, "events analyzed", end = "\r")

        ###########
        ## muons ##
        ###########
        muon_Idxs = range(evt.nMuon)
        #for muoIdx in range(evt.nMuon):
        #    print(muoIdx, 'Muon pT:', evt.Muon_pt[muoIdx])

        better_muons = np.array(muon_sieve(evt, muon_Idxs, muon_iso_tightness_, muon_pt_leading_, muon_pt_subleading_, muon_eta_), copy=True)

        Z_muons = []
        if len(better_muons) != 0: 
            #print(better_muons)
            Z_muons = mass_window(evt, better_muons, 91., muon_Z_margin_)
            #print(Z_muons)

        ##########
        ## jets ##
        ##########
        if len(Z_muons) == 0: continue

        jet_Idxs = range(evt.nJet)
        #for jet_Idx in range(evt.nJet):
        #    print(jet_Idx, 'Jet pT:', evt.Jet_pt[jet_Idx])

        good_jets = jet_sieve(evt, jet_Idxs, Z_muons, least_jet_Id_, least_jet_puId_, jet_pt_cut_, jet_eta_cut_, deltaR_cut_)
        #print(good_jets)




        #######################
        ## fill Z histograms ##
        #######################
        Z_pt_hist.Fill(muon_pair_p4(evt, Z_muons).Pt())
        Z_mass_hist.Fill(muon_pair_p4(evt, Z_muons).M())
        Z_eta_hist.Fill(muon_pair_p4(evt, Z_muons).Eta())
        Z_phi_hist.Fill(muon_pair_p4(evt, Z_muons).Phi())

        for good_jet_Idx in good_jets:
            if evt.Jet_hadronFlavour[good_jet_Idx] == 4:
                oAngle_cJetMass_hist.Fill(evt.Jet_mass[good_jet_Idx], openingAngle(jet_p4(evt, good_jet_Idx), muon_pair_p4(evt, Z_muons)))
            if evt.Jet_hadronFlavour[good_jet_Idx] == 5:
                oAngle_bJetMass_hist.Fill(evt.Jet_mass[good_jet_Idx], openingAngle(jet_p4(evt, good_jet_Idx), muon_pair_p4(evt, Z_muons)))
            if (evt.Jet_hadronFlavour[good_jet_Idx] != 5) and (evt.Jet_hadronFlavour[good_jet_Idx] != 4):
                oAngle_lJetMass_hist.Fill(evt.Jet_mass[good_jet_Idx], openingAngle(jet_p4(evt, good_jet_Idx), muon_pair_p4(evt, Z_muons)))


    ## timer ##
    time_event_loop_finish = time.time()
    time_event_loop_exe = time_event_loop_finish - time_event_loop_start
    time_event_loop = 'execution time [sec]: {:.2f}'.format(time_event_loop_exe)
    print(time_event_loop)
    print('number of processed events:', nEvent)
    timeratio_str = ''
    if nEvent > 0:
        timeratio_str += ' ({:.5f} evts/sec)'.format(nEvent/time_event_loop_exe)
        print(timeratio_str)

    ############
    ## canvas ##
    ############

    color_palett = {"b": 860-5, "cc": 632+1, "c": 800-3, "light": 820-6, "none": 920+1, "other": 880-3}
    color_alpha = 0.5
    cnvX, cnvY = 1000, 1000

    cnvZ = ROOT.TCanvas("cnvZ")
    cnvZ.Divide(2,2)
    cnvZ.cd(1)
    Z_mass_hist.Draw()
    cnvZ.cd(2)
    Z_pt_hist.Draw()
    cnvZ.cd(3)
    Z_eta_hist.Draw()
    cnvZ.cd(4)
    Z_phi_hist.Draw()
    cnvZ.Update()

    cnvOpeningCorr = ROOT.TCanvas("cnvOpeningCorr")
    cnvOpeningCorr.SetCanvasSize(cnvX, cnvY)
    cnvOpeningCorr.SetWindowSize(cnvX+50, cnvY+50)
    cnvOpeningCorr.Divide(2,2)
    cnvOpeningCorr.cd(1)
    oAngle_cJetMass_hist.Draw("colz")
    cnvOpeningCorr.Update()
    cnvOpeningCorr.cd(2)
    oAngle_bJetMass_hist.Draw("colz")
    cnvOpeningCorr.Update()
    cnvOpeningCorr.cd(3)
    oAngle_lJetMass_hist.Draw("colz")
    cnvOpeningCorr.Update()
    cnvOpeningCorr.cd(4)
    oAngle_lJetMass_hist.SetMarkerColor(color_palett["light"])
    oAngle_lJetMass_hist.SetLineColor(color_palett["light"])
    oAngle_lJetMass_hist.Draw()
    oAngle_bJetMass_hist.SetMarkerColor(color_palett["b"])
    oAngle_bJetMass_hist.SetLineColor(color_palett["b"])
    oAngle_bJetMass_hist.Draw("same")
    oAngle_cJetMass_hist.SetMarkerColor(color_palett["c"])
    oAngle_cJetMass_hist.SetLineColor(color_palett["c"])
    oAngle_cJetMass_hist.Draw("same")
    lgnd = ROOT.TLegend()
    lgnd.AddEntry(oAngle_lJetMass_hist)
    lgnd.AddEntry(oAngle_cJetMass_hist)
    lgnd.AddEntry(oAngle_bJetMass_hist)
    lgnd.SetLineWidth(0)
    lgnd.Draw("same")
    cnvOpeningCorr.Update()
    cnvOpeningCorr.SaveAs("openingAngle_JetMass.pdf")





    tfile.Close()
    input("close")