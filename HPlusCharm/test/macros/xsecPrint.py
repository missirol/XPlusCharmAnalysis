#!/usr/bin/env python2
from __future__ import print_function
import argparse
import os
import glob
import math
import ROOT

from XPlusCharmAnalysis.Core.utils.common import *
from XPlusCharmAnalysis.Core.utils.analysis.th1 import *
from XPlusCharmAnalysis.Core.utils.analysis.plot import *

# function to get histos from tree file and calculate pdf and scale unc, 
def getXSecValues(tfilepath):
   tfile = ROOT.TFile.Open(tfilepath)

   h0 = get_histo_from_rootfile(tfile, 'eventsProcessedWeighted')
   nominalValue, statUNC = h0.GetBinContent(1), h0.GetBinError(1)
   nominalNumEntries = h0.GetEntries()/h0.GetNbinsX()

   scaleMin, scaleMax = None, None
   for LHEScaleIdx in range(9):
     if LHEScaleIdx in [2, 6]: continue # skip (0.5,2) variations
     tmpVal = h0.GetBinContent(LHEScaleIdx+1)
     scaleMin = min(scaleMin, tmpVal) if scaleMin is not None else tmpVal
     scaleMax = max(scaleMax, tmpVal) if scaleMax is not None else tmpVal

   pdfUNC = 0.
   nreplicas = 100
   for LHEPdfIdx in range(nreplicas+1):
     if LHEPdfIdx+10 > h0.GetNbinsX():
       WARNING('getXSecValues -- index for PDF variation is out-of-bounds (will be ignored): '+str(LHEPdfIdx+10))
       continue
     tmpVal = h0.GetBinContent(LHEPdfIdx+10)
     pdfUNC += math.pow(tmpVal-nominalValue, 2)
#   nreplicas = 2
   pdfUNC = math.sqrt(pdfUNC/(nreplicas-1.)) if pdfUNC >= 0. else pdfUNC

   # close input file
   tfile.Close()

   return nominalValue, scaleMax-nominalValue, nominalValue-scaleMin, pdfUNC, statUNC, nominalNumEntries

##
## main
##
if __name__ == '__main__':
   ### args
   parser = argparse.ArgumentParser(
    prog='./'+os.path.basename(__file__),
    formatter_class=argparse.RawDescriptionHelpFormatter,
    description=__doc__)

   parser.add_argument('-i', '--input-dirs', dest='input_dirs', nargs='+', default=[], required=True,
                       help='list of paths to input directories')

   parser.add_argument('-d', '--dry-run', dest='dry_run', action='store_true', default=False,
                       help='enable dry-run mode')

   parser.add_argument('-v', '--verbosity', dest='verbosity', nargs='?', type=int, default=0, const=1,
                       help='level of verbosity (default: 0)')

   opts, opts_unknown = parser.parse_known_args()
   ### ----

   log_prx = os.path.basename(__file__)+' -- '

   if len(opts_unknown) > 0:
     KILL(log_prx+'unsupported command-line arguments: '+str(opts_unknown))

   # input directories
   INPUT_DIRS = []
   for i_opt in opts.input_dirs:
     if not os.path.isdir(i_opt):
       if opts.verbosity > 0:
         WARNING(log+'input argument is not a valid directory (will be ignored): '+i_opt)
       continue
     INPUT_DIRS += [os.path.abspath(i_opt)]
   INPUT_DIRS = list(set(INPUT_DIRS))

   if len(INPUT_DIRS) == 0:
     KILL(log_prx+'found no valid input directories [-i]: '+str(INPUT_DIRS))
   elif len(INPUT_DIRS) != 1:
     KILL(log_prx+'found more than 1 valid input directory (not supported) [-i]: '+str(INPUT_DIRS))

   INPUT_DIR = INPUT_DIRS[0]

#   mcLabels = sorted([os.path.basename(_tmp) for _tmp in glob.glob(INPUT_DIR+'/*') if os.path.isdir(_tmp)])
   mcLabels = sorted([os.path.basename(_tmp)[:os.path.basename(_tmp).rfind('_')] for _tmp in glob.glob(INPUT_DIR+'/*.root') if os.path.isfile(_tmp)])

   # retrieve XSec from txt file
   for mcLabel in mcLabels:
     mcXSec = None
     xsecLogFilePath = os.path.join(INPUT_DIR, mcLabel+'_genXSecAn.txt')
     with open(xsecLogFilePath, 'r') as xsecLogFile:
       for logFileLine in xsecLogFile.readlines():
         if 'After matching: total cross section =' in logFileLine:
           mcXSec = float(logFileLine[len('After matching: total cross section ='):].split()[0])
           break

     if mcXSec == None:
       KILL(log_prx+'failed to find cross-section value in .txt file: '+xsecLogFilePath)

     totWgt, totWgt_scaleUP, totWgt_scaleDN, totWgt_pdfUNC, totWgt_statUNC, numEntries = getXSecValues(os.path.join(INPUT_DIR, mcLabel+'_hggPlusCharmGENLevelV2.root'))

     mcXSec_scaleUP = totWgt_scaleUP * mcXSec/totWgt
     mcXSec_scaleDN = totWgt_scaleDN * mcXSec/totWgt
     mcXSec_pdfUNC = totWgt_pdfUNC * mcXSec/totWgt
     mcXSec_statUNC = totWgt_statUNC * mcXSec/totWgt

     print(' {:45} | {:17} | {:17} {:17} (sc) | {:17} (pdf) | {:17} (stat)'.format(mcLabel, mcXSec, mcXSec_scaleUP, mcXSec_scaleDN, mcXSec_pdfUNC, mcXSec_statUNC))

   print('-'*150)
