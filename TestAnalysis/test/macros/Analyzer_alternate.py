import ROOT
import numpy as np
import time
from numba import jit, njit, prange

#########################################
#############     MAIN     ##############
#########################################
if __name__ == '__main__':
    import os
    import sys
    args = sys.argv
    pwd = os.getcwd()

    tfile = ROOT.TFile(os.path.join(pwd, args[1]), "READ")
    ttree = tfile.Get('Events')

    nEvent = 0
    nMuonEvent = 0
    maxEvents = 100000


    ################
    ## event loop ##
    ################
    time_event_loop_start = time.time()
    for evt in ttree:
        if nEvent == maxEvents: break
        nEvent += 1
        if nEvent%1000 == 0:
            print(nEvent, end="\r")


        muon_30 = []
        for muon_idx in range(evt.nMuon):
            if evt.Muon_pt[muon_idx] > 30:
               muon_30.append(muon_idx)
        if len(muon_30) > 1:
            nMuonEvent += 1
            #print(nEvent, ":", len(muon_30))
        
    print("nMuonEvent:", nMuonEvent)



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


    tfile.Close()
    input("close")
