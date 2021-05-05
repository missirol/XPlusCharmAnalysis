import ROOT
import numpy as np
import time
import decimal


def muon_sieve(event, muon_indices, muon_iso_tightness, muon_pt_leading, muon_pt_subleading, muon_eta_cut):
	good_muons = []
	better_muons = []
	for muon_Idx in muon_indices:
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


def mass_window(event, muon_indices, mass_center, mass_margin):
	if (abs(muon_pair_p4(event, muon_indices).M() - mass_center) < mass_margin): 
		return muon_indices
	else:
		return []


def deltaPhi(phi1, phi2):
	dphi = abs(phi1 - phi2)
	if dphi > np.pi:
		dphi -= (2 * np.pi)
	return dphi

def deltaR2(eta1, phi1, eta2, phi2):
	return (eta1 - eta2)**2 + deltaPhi(phi1, phi2)**2
	

def deltaEta(theta1, theta2):
	return -np.log(np.tan(abs(theta1 - theta2) / 2))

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
	
def jet_p4(event, jet_index):
	return ROOT.Math.PtEtaPhiMVector(event.Jet_pt[jet_index],
									 event.Jet_eta[jet_index],
									 event.Jet_phi[jet_index],
									 event.Jet_mass[jet_index])
	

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


def ratio(param, all_histograms):
	ratio_output = []
	for m in types:
		ratio_list = []
		for n in range(all_histograms[m][param].GetNbinsX()):
			sum_param = 0
			
			for i in all_histograms:
				sum_param += all_histograms[i][param].GetBinContent(n)
				
			if sum_param != 0:
				ratio_list.append(all_histograms[m][param].GetBinContent(n)/sum_param)
			else:
				ratio_list.append(0)
		ratio_output.append(ratio_list)
			
	return ratio_output
	
	
def tick_nomenclature(parametr, ax):
	nomenclature = []
	for i in range(len(ticks)):
		nomenclature.append(round(((params_width[parametr][1]-params_width[parametr][0])/(len(ticks)-1))*(i)+params_width[parametr][0], 2))
	return nomenclature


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


def print_name():
	print(__name__)


#########################################
#############	 MAIN	 ##############
#########################################
if __name__ == '__main__':
	import os
	import sys
	import matplotlib
	
	matplotlib.use('agg')
	import matplotlib.pyplot as plt
	args = sys.argv
	pwd = os.getcwd()
	
	print(__name__)

	tfile = ROOT.TFile.Open(os.path.join(pwd, args[1]))
	print("input path:", os.path.join(pwd, args[1]))
	print(pwd)
	ttree = tfile.Get('Events')
	ROOT.gROOT.SetBatch()

	nEvent = 0
	maxEvents = 100000

	#good_events_file = open("good_events_list.txt", "r")
	#good_events_line = good_events_file.readline()
	#good_events = list(good_events_line.split(", "))[1:-2]
	
	###############
	## variables ##
	###############

	#is_MC_analysis_		  = true 
	#with_pileup_reweighting_ = true
	muon_iso_tightness_	  = 0.15
	muon_pt_leading_		 = 26.
	muon_pt_subleading_	  = 10.
	muon_eta_				= 2.4
	muon_Z_margin_		   = 20.
	least_jet_Id_			= 3
	least_jet_puId_		  = 4
	jet_pt_cut_			  = 20.
	jet_eta_cut_			 = 2.5
	deltaR_cut_			  = 0.4
	genjet_pt_cut_		   = 10.
	genjet_eta_cut_		  = 2.5
	DeepCSV_b_tag_cut_	   = 0.8953
	DeepCSV_CvsL_c_tag_cut_  = 0.59
	DeepCSV_CvsB_c_tag_cut_  = 0.05
	DeepFlav_b_tag_cut_	  = 0.7221
	DeepFlav_CvsL_c_tag_cut_ = 0.48
	DeepFlav_CvsB_c_tag_cut_ = 0.05


	############################
	## initiallize histograms ##
	############################

	nBins = int(np.sqrt(maxEvents/10))
	"""
	## Z histograms ##
	Z_pt_hist = ROOT.TH1D("Z_pt_hist", "Z p_{T}", nBins, 0, 200)
	Z_mass_hist = ROOT.TH1D("Z_mass_hist", "Z mass", nBins, 91.-muon_Z_margin_, 91.+muon_Z_margin_)
	Z_eta_hist = ROOT.TH1D("Z_eta_hist", "Z #\eta", nBins, -6, 6)
	Z_phi_hist = ROOT.TH1D("Z_phi_hist", "Z #\phi", nBins, -4, 4)
	
	
	## Jet histograms ##
	
	# all #
	Jet_pt_hist = ROOT.TH1D("Jet_pt_hist", "Jet p_{T}", nBins, 0, 200)
	Jet_mass_hist = ROOT.TH1D("Jet_mass_hist", "Jet mass", nBins, 0, 50)
	Jet_eta_hist = ROOT.TH1D("Jet_eta_hist", "Jet #\eta", nBins, -6, 6)
	Jet_phi_hist = ROOT.TH1D("Jet_phi_hist", "Jet #\phi", nBins, -4, 4)
	Jet_angle_to_Z_direct = ROOT.TH1D("Jet_angle_to_Z_direct", "Jet to Z Theta", nBins, -4, 4)
	Jet_angle_to_Z_Phi = ROOT.TH1D("Jet_angle_Phi", "Jet to Z phi", nBins, -4, 4)
	Jet_angle_to_Z_Eta = ROOT.TH1D("Jet_angle_Eta", "Jet to Z eta", nBins, -6, 6)
	"""
	
	types_dict = {"b" : {}, "cc" : {}, "c" : {}, "light" : {}, "none" : {}}
	types = ["b", "cc", "c", "light", "none"]
	params = ["pt", "mass", "eta", "phi", "thetaZ", "phiZ", "etaZ", "R", 
				"mass_thetaZ", "mass_etaZ", "mass_phiZ", "mass_deltaR", 
				"pt_thetaZ", "pt_etaZ", "pt_phiZ", "pt_deltaR",
				"both_mass_thetaZ", "both_mass_etaZ", "both_mass_phiZ", "both_mass_deltaR", 
				"both_pt_thetaZ", "both_pt_etaZ", "both_pt_phiZ", "both_pt_deltaR"]
	params_width = {"pt":[0, 200], "mass":[0,50], "eta":[-4,4], "phi":[-4,4], "thetaZ":[-4,4], "phiZ":[-4,4], "etaZ":[-6.5,6.5], "R" : [-2,10], 
					"mass_thetaZ" : [[0,50],[-0.5,4]], "mass_etaZ":[[0,50],[-6.5,6.5]], "mass_phiZ":[[0,50], [-2*np.pi,2*np.pi]], "mass_deltaR":[[0,50], [-2,10]], 
					"pt_thetaZ" : [[0,200],[-0.5,4]], "pt_etaZ":[[0,200],[-6.5,6.5]], "pt_phiZ":[[0,200], [-2*np.pi,2*np.pi]], "pt_deltaR":[[0,200], [-2,10]]}
					#"both_mass_thetaZ" : [[0,50],[-0.5,4]], "both_mass_etaZ":[[0,50],[-6.5,6.5]], "both_mass_phiZ":[[0,50], [-2*np.pi,2*np.pi]], "both_mass_deltaR":[[0,50], [-2,10]], 
					#"both_pt_thetaZ" : [[0,200],[-0.5,4]], "both_pt_etaZ":[[0,200],[-6.5,6.5]], "both_pt_phiZ":[[0,200], [-2*np.pi,2*np.pi]], "both_pt_deltaR":[[0,200], [-2,10]]}
					
	for type_name in range(len(types)):
		types_dict[types[type_name]]["pt"] = ROOT.TH1D("Jet_pt_hist_{0}".format(types[type_name]), "Jet p_{T}", nBins, params_width["pt"][0], params_width["pt"][1])
		types_dict[types[type_name]]["mass"] = ROOT.TH1D("Jet_mass_hist_{0}".format(types[type_name]), "Jet mass", nBins, params_width["mass"][0], params_width["mass"][1])
		types_dict[types[type_name]]["eta"] = ROOT.TH1D("Jet_eta_hist_{0}".format(types[type_name]), "Jet #\eta", nBins, params_width["eta"][0], params_width["eta"][1])
		types_dict[types[type_name]]["phi"] = ROOT.TH1D("Jet_phi_hist_{0}".format(types[type_name]), "Jet #\phi", nBins, params_width["phi"][0], params_width["phi"][1])
		types_dict[types[type_name]]["thetaZ"] = ROOT.TH1D("Jet_angle_to_Z_direct_{0}".format(types[type_name]), "Jet to Z Theta", nBins, params_width["thetaZ"][0], params_width["thetaZ"][1])
		types_dict[types[type_name]]["phiZ"] = ROOT.TH1D("Jet_angle_Phi_{0}".format(types[type_name]), "Jet to Z phi", nBins, params_width["phiZ"][0], params_width["phiZ"][1])
		types_dict[types[type_name]]["etaZ"] = ROOT.TH1D("Jet_angle_Eta_{0}".format(types[type_name]), "Jet to Z eta", nBins, params_width["etaZ"][0], params_width["etaZ"][1])
		types_dict[types[type_name]]["R"] = ROOT.TH1D("Delta_R_jet_to_Z{0}".format(types[type_name]), "Delta R Jet to Z", nBins, params_width["R"][0], params_width["R"][1])
		
		types_dict[types[type_name]]["mass_thetaZ"] = ROOT.TH2D("Jet_mass_theta_{0}".format(types[type_name]), "Jet mass vs delta theta", nBins, params_width["mass_thetaZ"][0][0], params_width["mass_thetaZ"][0][1], nBins, params_width["mass_thetaZ"][1][0], params_width["mass_thetaZ"][1][1])
		types_dict[types[type_name]]["mass_etaZ"] = ROOT.TH2D("Jet_mass_eta_{0}".format(types[type_name]), "Jet mass vs delta eta", nBins, params_width["mass_etaZ"][0][0], params_width["mass_etaZ"][0][1], nBins, params_width["mass_etaZ"][1][0], params_width["mass_etaZ"][1][1])
		types_dict[types[type_name]]["mass_phiZ"] = ROOT.TH2D("Jet_mass_phi_{0}".format(types[type_name]), "Jet mass vs delta phi", nBins, params_width["mass_phiZ"][0][0], params_width["mass_phiZ"][0][1], nBins, params_width["mass_phiZ"][1][0], params_width["mass_phiZ"][1][1])
		types_dict[types[type_name]]["mass_deltaR"] = ROOT.TH2D("Jet_mass_deltaR_{0}".format(types[type_name]), "Jet mass vs delta R", nBins, params_width["mass_deltaR"][0][0], params_width["mass_deltaR"][0][1], nBins, params_width["mass_deltaR"][1][0], params_width["mass_deltaR"][1][1])
		
		types_dict[types[type_name]]["pt_thetaZ"] = ROOT.TH2D("Jet_pt_theta_{0}".format(types[type_name]), "Jet pt vs delta theta", nBins, params_width["pt_thetaZ"][0][0], params_width["pt_thetaZ"][0][1], nBins, params_width["pt_thetaZ"][1][0], params_width["pt_thetaZ"][1][1])
		types_dict[types[type_name]]["pt_etaZ"] = ROOT.TH2D("Jet_pt_eta_{0}".format(types[type_name]), "Jet pt vs delta eta", nBins, params_width["pt_etaZ"][0][0], params_width["pt_etaZ"][0][1], nBins, params_width["pt_etaZ"][1][0], params_width["pt_etaZ"][1][1])
		types_dict[types[type_name]]["pt_phiZ"] = ROOT.TH2D("Jet_pt_phi_{0}".format(types[type_name]), "Jet pt vs delta phi", nBins, params_width["pt_phiZ"][0][0], params_width["pt_phiZ"][0][1], nBins, params_width["pt_phiZ"][1][0], params_width["pt_phiZ"][1][1])
		types_dict[types[type_name]]["pt_deltaR"] = ROOT.TH2D("Jet_pt_deltaR_{0}".format(types[type_name]), "Jet pt vs delta R", nBins, params_width["pt_deltaR"][0][0], params_width["pt_deltaR"][0][1], nBins, params_width["pt_deltaR"][1][0], params_width["pt_deltaR"][1][1])
		"""
		types_dict[types[type_name]]["mass_both_thetaZ"] = ROOT.TH2D("Both_mass_theta_{0}".format(types[type_name]), "Both mass vs delta theta", nBins, params_width["mass_thetaZ"][0][0], params_width["mass_thetaZ"][0][1], nBins, params_width["mass_thetaZ"][1][0], params_width["mass_thetaZ"][1][1])
		types_dict[types[type_name]]["mass_both_etaZ"] = ROOT.TH2D("Both_mass_eta_{0}".format(types[type_name]), "Both mass vs delta eta", nBins, params_width["mass_etaZ"][0][0], params_width["mass_etaZ"][0][1], nBins, params_width["mass_etaZ"][1][0], params_width["mass_etaZ"][1][1])
		types_dict[types[type_name]]["mass_both_phiZ"] = ROOT.TH2D("Both_mass_phi_{0}".format(types[type_name]), "Both mass vs delta phi", nBins, params_width["mass_phiZ"][0][0], params_width["mass_phiZ"][0][1], nBins, params_width["mass_phiZ"][1][0], params_width["mass_phiZ"][1][1])
		types_dict[types[type_name]]["mass_both_deltaR"] = ROOT.TH2D("Both_mass_deltaR_{0}".format(types[type_name]), "Both mass vs delta R", nBins, params_width["mass_deltaR"][0][0], params_width["mass_deltaR"][0][1], nBins, params_width["mass_deltaR"][1][0], params_width["mass_deltaR"][1][1])
		
		types_dict[types[type_name]]["pt_both_thetaZ"] = ROOT.TH2D("Both_pt_theta_{0}".format(types[type_name]), "Both pt vs delta theta", nBins, params_width["pt_thetaZ"][0][0], params_width["pt_thetaZ"][0][1], nBins, params_width["pt_thetaZ"][1][0], params_width["pt_thetaZ"][1][1])
		types_dict[types[type_name]]["pt_both_etaZ"] = ROOT.TH2D("Both_pt_eta_{0}".format(types[type_name]), "Both pt vs delta eta", nBins, params_width["pt_etaZ"][0][0], params_width["pt_etaZ"][0][1], nBins, params_width["pt_etaZ"][1][0], params_width["pt_etaZ"][1][1])
		types_dict[types[type_name]]["pt_both_phiZ"] = ROOT.TH2D("Both_pt_phi_{0}".format(types[type_name]), "Both pt vs delta phi", nBins, params_width["pt_phiZ"][0][0], params_width["pt_phiZ"][0][1], nBins, params_width["pt_phiZ"][1][0], params_width["pt_phiZ"][1][1])
		types_dict[types[type_name]]["pt_both_deltaR"] = ROOT.TH2D("Both_pt_deltaR_{0}".format(types[type_name]), "Both pt vs delta R", nBins, params_width["pt_deltaR"][0][0], params_width["pt_deltaR"][0][1], nBins, params_width["pt_deltaR"][1][0], params_width["pt_deltaR"][1][1])
		"""

	################
	## event loop ##
	################
	time_event_loop_start = time.time()
	for evt in ttree:
	#for evt_idx in good_events:
		#evt = ttree.GetEntry(int(evt_idx))
		if nEvent >= maxEvents: break ##################################################################################
		nEvent += 1
		#print("test ttree readback", ttree[nEvent].nMuon)
		if nEvent%1000 == 0:
			print(nEvent, "events analyzed", end = "\r")
		#if str(nEvent) not in good_events: continue
		#print("evt_idx", evt_idx)
		#print("evt", evt)
		###########
		## muons ##
		###########
		muon_Idxs = range(evt.nMuon)
		#for muoIdx in range(evt.nMuon):
		#	print(muoIdx, 'Muon pT:', evt.Muon_pt[muoIdx])

		better_muons = muon_sieve(evt, muon_Idxs, muon_iso_tightness_, muon_pt_leading_, muon_pt_subleading_, muon_eta_)

		Z_muons = []
		if len(better_muons) == 2: 
			#print(better_muons)
			Z_muons = mass_window(evt, better_muons, 91., muon_Z_margin_)
			#print(Z_muons)

		##########
		## jets ##
		##########
		if len(Z_muons) == 0: continue

		jet_Idxs = range(evt.nJet)
		#for jet_Idx in range(evt.nJet):
		#	print(jet_Idx, 'Jet pT:', evt.Jet_pt[jet_Idx])

		good_jets = jet_sieve(evt, jet_Idxs, Z_muons, least_jet_Id_, least_jet_puId_, jet_pt_cut_, jet_eta_cut_, deltaR_cut_)
		#print(evt[good_jets])




		#######################
		## fill histograms ##
		#######################
		
		## Z histograms ##
		"""
		Z_pt_hist.Fill(muon_pair_p4(evt, Z_muons).Pt())
		Z_mass_hist.Fill(muon_pair_p4(evt, Z_muons).M())
		Z_eta_hist.Fill(muon_pair_p4(evt, Z_muons).Eta())
		Z_phi_hist.Fill(muon_pair_p4(evt, Z_muons).Phi())
		"""
		## Jet histograms ##
							
		for good_jet_idxs in good_jets:
			filler = [evt.Jet_pt[good_jet_idxs],
						evt.Jet_mass[good_jet_idxs],
						evt.Jet_eta[good_jet_idxs],
						evt.Jet_phi[good_jet_idxs],
						abs(muon_pair_p4(evt, Z_muons).Theta()-jet_p4(evt, good_jet_idxs).Theta()),
						jet_p4(evt, good_jet_idxs).Phi() - muon_pair_p4(evt, Z_muons).Phi(),
						deltaEta(jet_p4(evt, good_jet_idxs).Theta(), muon_pair_p4(evt, Z_muons).Theta()),
						(deltaR2(jet_p4(evt, good_jet_idxs).Eta(), jet_p4(evt, good_jet_idxs).Phi(), muon_pair_p4(evt, Z_muons).Eta(), muon_pair_p4(evt, Z_muons).Phi()))**(1/2)]
						
			filler2D = [#[evt.Jet_mass[good_jet_idxs], abs(muon_pair_p4(evt, Z_muons).Theta()-jet_p4(evt, good_jet_idxs).Theta())],
                        [evt.Jet_mass[good_jet_idxs],  openingAngle(muon_pair_p4(evt, Z_muons), jet_p4(evt, good_jet_idxs))],
						[evt.Jet_mass[good_jet_idxs], deltaEta(jet_p4(evt, good_jet_idxs).Theta(), muon_pair_p4(evt, Z_muons).Theta())],
						[evt.Jet_mass[good_jet_idxs], jet_p4(evt, good_jet_idxs).Phi() - muon_pair_p4(evt, Z_muons).Phi()],
						[evt.Jet_mass[good_jet_idxs], (deltaR2(jet_p4(evt, good_jet_idxs).Eta(), jet_p4(evt, good_jet_idxs).Phi(), muon_pair_p4(evt, Z_muons).Eta(), muon_pair_p4(evt, Z_muons).Phi()))**(1/2)],
						
						#[evt.Jet_pt[good_jet_idxs], abs(muon_pair_p4(evt, Z_muons).Theta()-jet_p4(evt, good_jet_idxs).Theta())],
						[evt.Jet_pt[good_jet_idxs],   openingAngle(muon_pair_p4(evt, Z_muons), jet_p4(evt, good_jet_idxs))],
						[evt.Jet_pt[good_jet_idxs], deltaEta(jet_p4(evt, good_jet_idxs).Theta(), muon_pair_p4(evt, Z_muons).Theta())],
						[evt.Jet_pt[good_jet_idxs], jet_p4(evt, good_jet_idxs).Phi() - muon_pair_p4(evt, Z_muons).Phi()],
						[evt.Jet_pt[good_jet_idxs], (deltaR2(jet_p4(evt, good_jet_idxs).Eta(), jet_p4(evt, good_jet_idxs).Phi(), muon_pair_p4(evt, Z_muons).Eta(), muon_pair_p4(evt, Z_muons).Phi()))**(1/2)]
						]

			"""
			Jet_pt_hist.Fill(evt.Jet_pt[good_jet_idxs])
			Jet_mass_hist.Fill(evt.Jet_mass[good_jet_idxs])
			Jet_eta_hist.Fill(evt.Jet_eta[good_jet_idxs])
			Jet_phi_hist.Fill(evt.Jet_phi[good_jet_idxs])
			Jet_angle_to_Z_direct.Fill(muon_pair_p4(evt, Z_muons).Theta()-jet_p4(evt, good_jet_idxs).Theta())
			Jet_angle_to_Z_Eta.Fill(jet_p4(evt, good_jet_idxs).Eta() - muon_pair_p4(evt, Z_muons).Eta())
			Jet_angle_to_Z_Phi.Fill(jet_p4(evt, good_jet_idxs).Phi() - muon_pair_p4(evt, Z_muons).Phi())
			"""
			
			if event_flavour(evt, genjet_pt_cut_, genjet_eta_cut_) == "b":
				for hist_idx in range(len(types_dict["b"])):
					if hist_idx >= 8 :
						types_dict["b"][params[hist_idx]].Fill(filler2D[hist_idx-8][0], filler2D[hist_idx-8][1])
					else:
						types_dict["b"][params[hist_idx]].Fill(filler[hist_idx])
			
			if event_flavour(evt, genjet_pt_cut_, genjet_eta_cut_) == "cc":
				for hist_idx in range(len(types_dict["cc"])):
					if hist_idx >= 8 :
						types_dict["cc"][params[hist_idx]].Fill(filler2D[hist_idx-8][0], filler2D[hist_idx-8][1])
					else:
						types_dict["cc"][params[hist_idx]].Fill(filler[hist_idx])			
			if event_flavour(evt, genjet_pt_cut_, genjet_eta_cut_) == "c":
				for hist_idx in range(len(types_dict["c"])):
					if hist_idx >= 8 :
						types_dict["c"][params[hist_idx]].Fill(filler2D[hist_idx-8][0], filler2D[hist_idx-8][1])
					else:
						types_dict["c"][params[hist_idx]].Fill(filler[hist_idx])
			
			if event_flavour(evt, genjet_pt_cut_, genjet_eta_cut_) == "light":
				for hist_idx in range(len(types_dict["light"])):
					if hist_idx >= 8 :
						types_dict["light"][params[hist_idx]].Fill(filler2D[hist_idx-8][0], filler2D[hist_idx-8][1])
					else:
						types_dict["light"][params[hist_idx]].Fill(filler[hist_idx])
			
			if event_flavour(evt, genjet_pt_cut_, genjet_eta_cut_) == "none":
				for hist_idx in range(len(types_dict["none"])):
					if hist_idx < 8 :
						types_dict["none"][params[hist_idx]].Fill(filler[hist_idx])
					
					
			
	
	###########		
	## timer ##
	###########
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
	
	color_palett = [860-5, 632+1, 800-3, 820-6, 920+1, 880-3]
	color_alpha = 0.5
	"""
	cnvZ = ROOT.TCanvas("cnvZ")
	cnvZ.Divide(2,2)
	cnvZ.SetCanvasSize(1000,1000)
	cnvZ.SetWindowSize(1050,1050)
	cnvZ.cd(1)
	Z_mass_hist.Draw()
	cnvZ.cd(2)
	Z_pt_hist.Draw()
	cnvZ.cd(3)
	Z_eta_hist.Draw()
	cnvZ.cd(4)
	Z_phi_hist.Draw()
	cnvZ.Update()	
	cnvZ.SaveAs("Z.pdf")
	
	cnvJ = ROOT.TCanvas("cnvJ")
	cnvJ.SetCanvasSize(1000,1000)
	cnvJ.SetWindowSize(1050,1050)
	cnvJ.Divide(2,2)
	cnvJ.cd(1)
	Jet_mass_hist.Draw()
	cnvJ.cd(2)
	Jet_pt_hist.Draw()
	cnvJ.cd(3)
	Jet_eta_hist.Draw()
	cnvJ.cd(4)
	Jet_phi_hist.Draw()
	cnvJ.Update()
	cnvJ.SaveAs("Jet.pdf")
	
	cnvJ2 = ROOT.TCanvas("cnvJ2")
	cnvJ2.SetCanvasSize(1500,500)
	cnvJ2.SetWindowSize(1550,550)
	cnvJ2.Divide(3,1)
	cnvJ2.cd(1)
	Jet_angle_to_Z_Eta.Draw()
	cnvJ2.cd(2)
	Jet_angle_to_Z_Phi.Draw()
	cnvJ2.cd(3)
	Jet_angle_to_Z_direct.Draw()
	cnvJ2.Update()
	cnvJ2.SaveAs("Jet2.pdf")
	"""
	
	cnvs_name = ["cnv_b", "cnv_cc", "cnv_c", "cnv_light"]
	cnvs = {"cnv_b":[], "cnv_cc":[], "cnv_c":[], "cnv_light":[]}
	for canvas in range(len(cnvs_name)):
		cnvs[cnvs_name[canvas]] = (ROOT.TCanvas(cnvs_name[canvas]))
		cnvs[cnvs_name[canvas]].SetCanvasSize(3000,1500)
		cnvs[cnvs_name[canvas]].SetWindowSize(3050,1550)
		cnvs[cnvs_name[canvas]].Divide(4,2)
		for i in range(len(types_dict["b"])-8):
			cnvs[cnvs_name[canvas]].cd(i+1)
			types_dict[types[canvas]][params[i+8]].Draw("colz")
		cnvs[cnvs_name[canvas]].Update()
		cnvs[cnvs_name[canvas]].SaveAs(cnvs_name[canvas] + ".pdf")
		
		
	cnvs_combined = (ROOT.TCanvas(cnvs_name[canvas]))
	cnvs_combined.SetCanvasSize(3000,1500)
	cnvs_combined.SetWindowSize(3050,1550)
	cnvs_combined.Divide(4,2)
	
	for canvas in range(len(cnvs_name)):
		for i in range(len(types_dict["b"])-8):
			types_dict[types[canvas]][params[i+8]].SetMarkerColor(color_palett[canvas])
			cnvs_combined.cd(i+1)
			types_dict[types[canvas]][params[i+8]].Draw("same")
	cnvs_combined.Update()
	cnvs_combined.SaveAs("combined.pdf")
		
	cnvStack = ROOT.TCanvas("cnvStack")
	cnvStack.SetCanvasSize(4000,2000)
	cnvStack.SetWindowSize(4050,2050)
	cnvStack.Divide(4,2)
	cnvStack.cd()
	hsp = ROOT.THStack("hsp", "Jet momentum")
	hsm = ROOT.THStack("hsm", "Jet mass")
	hse = ROOT.THStack("hse", "Jet angle eta")
	hsph = ROOT.THStack("hsph", "Jet angle phi")
	hszt = ROOT.THStack("hszt", "Jet angle to Z theta")
	hszph = ROOT.THStack("hszph", "Jet angle to Z phi")
	hsze = ROOT.THStack("hsze", "Jet angle to Z eta")
	hsr = ROOT.THStack("hsr", "Delta R jet to Z")
	cnvStackTypes = [hsp, hsm, hse, hsph, hszt, hszph, hsze, hsr]
	
	for n in range(len(cnvStackTypes)):
		for i in range(len(types)):
			types_dict[types[i]][params[n]].SetFillColorAlpha(color_palett[i], color_alpha)
			types_dict[types[i]][params[n]].SetMarkerColor(color_palett[i])
			types_dict[types[i]][params[n]].SetLineColor(color_palett[i])
			cnvStackTypes[n].Add(types_dict[types[i]][params[n]])
		cnvStack.cd(n+1)
		cnvStackTypes[n].Draw()
	cnvStack.Update()
	cnvStack.SaveAs("Stack.pdf")

	
	fig = plt.figure(figsize = (20,10), dpi = 250)
	fig.tight_layout()
	fig.suptitle("Jet relatively to Z-muons", fontsize = "xx-large")
	ax1 = fig.add_subplot(241)
	ax2 = fig.add_subplot(242)
	ax3 = fig.add_subplot(243)
	ax4 = fig.add_subplot(244)
	ax5 = fig.add_subplot(245)
	ax6 = fig.add_subplot(246)
	ax7 = fig.add_subplot(247)
	ax8 = fig.add_subplot(248)
	axs = [ax1, ax2, ax3, ax4, ax5, ax6, ax7, ax8]
	ticks = []
	
	for t in range(5):
		ticks.append(nBins/4*t)
	
	
	for i in range(8):
		for h in range(len(types)):
			axs[i].plot(range(nBins), ratio(params[i], types_dict)[h], label = types[h])
		axs[i].set_ylabel("frequency")
		axs[i].set_xticks(ticks)
		axs[i].set_xticklabels(tick_nomenclature(params[i], axs[i]))
		
	
	ax1.set_title("Jet momentum", verticalalignment = "bottom")
	ax2.set_title("Jet mass", verticalalignment = "bottom")
	ax3.set_title("Jet angle Eta", verticalalignment = "bottom")
	ax4.set_title("Jet angle Phi", verticalalignment = "bottom")
	ax5.set_title("Jet angle to Z Theta", verticalalignment = "bottom")
	ax6.set_title("Jet angle to Z Phi", verticalalignment = "bottom")
	ax7.set_title("Jet angle to Z Eta", verticalalignment = "bottom")
	ax8.set_title("Delta R jet to Z", verticalalignment = "bottom")
	
	ax1.set_xlabel("p", loc = "right")
	ax2.set_xlabel("GeV", loc = "right")
	ax3.set_xlabel("Eta", loc = "right")
	ax4.set_xlabel("Phi", loc = "right")
	ax5.set_xlabel("Theta", loc = "right")
	ax6.set_xlabel("Phi", loc = "right")
	ax7.set_xlabel("Eta", loc = "right")
	ax8.set_xlabel("(Eta^2+Phi^2)^(1/2)", loc = "right")
	
	plt.legend()
	plt.savefig("figure.pdf")
	

	tfile.Close()
	input("close")
