#!/usr/bin/env python
import os
import sys
import argparse
import ROOT
import math

from common.utils import *
from common.th1 import *
from common.efficiency import *
from common.plot import *
from common.plot_style import *

#### main
if __name__ == '__main__':
  ### args ---------------
  parser = argparse.ArgumentParser(description=__doc__)

  parser.add_argument('-i', '--input', dest='inputDir', required=True, action='store', default=None,
                      help='path to input harvesting/ directory')

#  parser.add_argument('-v', '--verbosity', dest='verbosity', nargs='?', const=1, type=int, default=0,
#                      help='verbosity level')
#
#  parser.add_argument('-d', '--dry-run', dest='dry_run', action='store_true', default=False,
#                      help='enable dry-run mode')

  opts, opts_unknown = parser.parse_known_args()
  ### --------------------

  log_prx = os.path.basename(__file__)+' -- '

  ROOT.gROOT.SetBatch() # disable interactive graphics
  ROOT.gErrorIgnoreLevel = ROOT.kError # do not display ROOT warnings

  apply_style(0)

  EXTS = list(set(opts.exts))

  ### args validation ---

  inputDir = opts.inputDir

  steps = [
    'eventsProcessed',
    'hasGoodDiphotonKinOnlyGEN',
    'hasGoodDiphotonKinOnly',
    'hasGoodDiphoton',
    'passesHLT',
    'passesHLT_charmGenJet_pt',
    'passesHLT_charmJet_pt',
    'oneCTaggedJet_deepCSVM',
    'oneCTaggedJet_deepJetM',
  ]

  fileTo = ROOT.TFile.Open(opts.inputDir+'/output_HggPlusCharm.root')
  fileS0 = ROOT.TFile.Open(opts.inputDir+'/output_HggPlusCharm_S0.root')
  fileS1 = ROOT.TFile.Open(opts.inputDir+'/output_HggPlusCharm_S1.root')
  fileS2 = ROOT.TFile.Open(opts.inputDir+'/output_HggPlusCharm_S2.root')

  for _step in steps:
    histTo = fileTo.Get(_step)
    histS0 = fileS0.Get(_step)
    histS1 = fileS1.Get(_step)
    histS2 = fileS2.Get(_step)

    valTo = histTo.Integral(0,-1)/1000.
    valS0 = histS0.Integral(0,-1)/1000.
    valS1 = histS1.Integral(0,-1)/1000.
    valS2 = histS2.Integral(0,-1)/1000.

    print '{:<30} & {:9.2f} & {:9.2f} & {:9.2f} & {:9.2f} \\\\[1mm]'.format(_step, valTo, valS0, valS1, valS2)
