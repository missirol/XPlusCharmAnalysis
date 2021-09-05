#!/usr/bin/env python
import os
import sys
import glob
import ROOT

from XPlusCharmAnalysis.Core.utils.common import *
from XPlusCharmAnalysis.Core.utils.analysis.plot import *

# convert list of [v,eUp,eDn] objs to TGraphAsymmErrors
def make_graph(name, values):
  g0 = ROOT.TGraphAsymmErrors()
  g0.SetName(name)
  for point_i in values:
    g0_n = g0.GetN()
    g0.SetPoint(g0_n, point_i[0], point_i[1])
    g0.SetPointEXhigh(g0_n, 0.)
    g0.SetPointEXlow(g0_n, 0.)
    g0.SetPointEYhigh(g0_n, point_i[2])
    g0.SetPointEYlow(g0_n, point_i[3])

  return g0

# read xsec,err-up,err-dn from MG5 run-summary file
def getXSecValueAndErrors(filepath):
  hasReadError = True
  with open(filepath, 'r') as inpf:
    for i_line in inpf:
      if 'pb' in i_line:
        try:
          i_line_blocks = i_line.replace('pb', '').split()
          xsecVal = float(i_line_blocks[0])
          xsecErrUp = +xsecVal/100. * float(i_line_blocks[1][:-1])
          xsecErrDn = -xsecVal/100. * float(i_line_blocks[2][:-1])
          hasReadError = False
        except: pass

  if hasReadError:
    raise RuntimeError('read error in file: '+filepath)

  return [xsecVal, xsecErrUp, xsecErrDn]

## main
if __name__ == '__main__':

   if len(sys.argv) != 4:
     raise RuntimeError('3 cmd-line args: [INPDIR FIXED-SCALE] [INPDIR DYN-SCALE] [OUTDIR]')

   ROOT.gROOT.SetBatch()
   ROOT.TGaxis.SetMaxDigits(4)

   INPUT1_DIR = sys.argv[1]
   if not os.path.isdir(INPUT1_DIR):
     raise RuntimeError('invalid directory: '+INPUT1_DIR)

   INPUT2_DIR = sys.argv[2]
   if not os.path.isdir(INPUT2_DIR):
     raise RuntimeError('invalid directory: '+INPUT2_DIR)

   OUT_DIR = sys.argv[3]
   os.makedirs(OUT_DIR)

   EXTS = [
     'root',
     'pdf',
   ]

   ### dict of xsec values for fixed-scale runs
   plots_scaleFixed = {}

   dirs_scaleFixed = glob.glob(INPUT1_DIR+'/*/')
   for i_dir in dirs_scaleFixed:
     i_dirbasename = os.path.basename(os.path.abspath(i_dir))
     i_dirbasename_blocks = i_dirbasename.split('_muRF_')
     if len(i_dirbasename_blocks) != 2: continue

     i_label = i_dirbasename_blocks[0]
     if i_label not in plots_scaleFixed: plots_scaleFixed[i_label] = []

     i_scaleVal = float(i_dirbasename_blocks[1])

     i_xsecFile = i_dir+'/output_muRF_'+i_dirbasename_blocks[1]+'/Events/run_01/summary.txt'
     if os.path.isfile(i_xsecFile):
       i_xsecEntry = [i_scaleVal] + getXSecValueAndErrors(i_xsecFile)
       EXE('cp '+i_xsecFile+' '+OUT_DIR+'/summary_scaleFixed_muRF_'+i_dirbasename_blocks[1]+'.txt', dry_run=False, verbose=False)
     else:
       print 'File not found:', i_xsecFile
       i_xsecEntry = [i_scaleVal] + [-1., 0., 0.]

     plots_scaleFixed[i_label].append(i_xsecEntry)

   for i_sampleKey in plots_scaleFixed:
     plots_scaleFixed[i_sampleKey].sort(key=lambda x: x[0])
#     print i_sampleKey, plots_scaleFixed[i_sampleKey]
     plots_scaleFixed[i_sampleKey] = make_graph(i_sampleKey+'_scaleFixed', plots_scaleFixed[i_sampleKey])

   ### dict of xsec values for fixed-scale runs
   plots_scaleDynam = {}

   dirs_scaleDynam = glob.glob(INPUT2_DIR+'/*/')
   for i_dir in dirs_scaleDynam:
     i_dirbasename = os.path.basename(os.path.abspath(i_dir))
     i_dirbasename_blocks = i_dirbasename.split('_')
     if len(i_dirbasename_blocks) != 3: continue

     i_label = i_dirbasename_blocks[0]+'_'+i_dirbasename_blocks[1]
     if i_label not in plots_scaleDynam: plots_scaleDynam[i_label] = []

     i_dynScaleLabel = i_dirbasename_blocks[1][3:]
     i_xfacVal = float(i_dirbasename_blocks[2][3:])

     i_xsecFile = i_dir+'/output_'+i_dirbasename_blocks[1]+'_'+i_dirbasename_blocks[2]+'/Events/run_01/summary.txt'
     if os.path.isfile(i_xsecFile):
       i_xsecEntry = [i_xfacVal] + getXSecValueAndErrors(i_xsecFile)
       EXE('cp '+i_xsecFile+' '+OUT_DIR+'/summary_scaleDynam_'+i_dirbasename_blocks[1]+'_'+i_dirbasename_blocks[2]+'.txt', dry_run=False, verbose=False)
     else:
       print 'File not found:', i_xsecFile
       i_xsecEntry = [i_xfacVal] + [-1., 0., 0.]

     plots_scaleDynam[i_label].append(i_xsecEntry)

   for i_sampleKey in plots_scaleDynam:
     plots_scaleDynam[i_sampleKey].sort(key=lambda x: x[0])
#     print i_sampleKey, plots_scaleDynam[i_sampleKey]
     plots_scaleDynam[i_sampleKey] = make_graph(i_sampleKey+'_scaleDynam', plots_scaleDynam[i_sampleKey])

   ## --------------------------------------------------
   ## Plot: Higgs+Charm, 3FS vs 4FS, Fixed muR=muF scale
   ## --------------------------------------------------
   g3FS = plots_scaleFixed['yc3FS']
   g3FS_color1 = ROOT.kOrange+1
   g3FS_color2 = ROOT.kOrange-9
   g3FS.SetLineColor(g3FS_color1)
   g3FS.SetMarkerColor(g3FS_color1)
   g3FS.SetMarkerSize(1)
   g3FS.SetLineWidth(2)
   g3FS.SetFillColor(g3FS_color2)
   g3FS.SetFillStyle(3002)

   g4FS = plots_scaleFixed['yc4FS']
   g4FS_color1 = ROOT.kBlue+1
   g4FS_color2 = ROOT.kAzure-8
   g4FS.SetLineColor(g4FS_color1)
   g4FS.SetMarkerColor(g4FS_color1)
   g4FS.SetMarkerSize(1)
   g4FS.SetLineWidth(2)
   g4FS.SetFillColor(g4FS_color2)
   g4FS.SetFillStyle(3004)

   canvas = ROOT.TCanvas('canvas', 'canvas', 750, 750)
   canvas.cd()
   canvas.SetGrid(1,1)

   canvas.SetTopMargin(0.10)
   canvas.SetBottomMargin(0.15)
   canvas.SetRightMargin(0.05)
   canvas.SetLeftMargin(0.15)

   h0 = canvas.DrawFrame(0., 0., 165., 0.105)
   g3FS.Draw('3')
   g3FS.Draw('lx')
   g4FS.Draw('3')
   g4FS.Draw('lx')
   h0.Draw('axis,same')

   h0.SetTitle(';#mu_{R}^{fixed} = #mu_{F}^{fixed} [GeV];#sigma [pb]')
#   h0.GetXaxis().SetRangeUser(0., 155.)
#   h0.GetYaxis().SetRangeUser(0., 0.105)
   h0.GetXaxis().SetTitleSize(0.05)
   h0.GetXaxis().SetTitleOffset(1.2)
   h0.GetYaxis().SetTitleSize(0.05)
   h0.GetYaxis().SetTitleOffset(1.4)

   leg = ROOT.TLegend(0.17, 0.18, 0.60, 0.30)
   leg.SetBorderSize(0)
   leg.SetFillColor(0)
   leg.AddEntry(g3FS, '3FS (NLO): gg #rightarrow hc#bar{c}', 'lf')
   leg.AddEntry(g4FS, '4FS (NLO): c#bar{c} #rightarrow h', 'lf')
   leg.Draw('same')

   label1 = get_pavetext(0.17, 0.30, 0.60, 0.40, 0.0375, 'y^{#bar{MS}}_{c} = m_{c}(m_{c}) = 1.27 GeV')
   label1.SetFillColor(0)
   label1.SetTextAlign(12)
   label1.Draw('same')

   label2 = get_pavetext(0.6, 0.91, 0.95, 0.99, 0.05, '(13 TeV)')
   label2.SetFillColor(0)
   label2.SetTextAlign(32)
   label2.Draw('same')

   canvas.SetLogx(0)
   canvas.SetLogy(0)

   for _tmpext in EXTS:
     canvas.SaveAs(OUT_DIR+'/hc_inclXSecs_3FSvs4FS_scaleFixed.'+_tmpext)
   canvas.Close()

   ## ---------------------------------------------------
   ## Plot: Higgs+Bottom, 4FS vs 5FS, Fixed muR=muF scale
   ## ---------------------------------------------------
   g4FS = plots_scaleFixed['yb4FS']
   g4FS_color1 = ROOT.kMagenta+3
   g4FS_color2 = ROOT.kMagenta-10
   g4FS.SetLineColor(g4FS_color1)
   g4FS.SetMarkerColor(g4FS_color1)
   g4FS.SetMarkerSize(1)
   g4FS.SetLineWidth(2)
   g4FS.SetFillColor(g4FS_color2)
   g4FS.SetFillStyle(3002)

   g5FS = plots_scaleFixed['yb5FS']
   g5FS_color1 = ROOT.kGreen+2
   g5FS_color2 = ROOT.kGreen-8
   g5FS.SetLineColor(g5FS_color1)
   g5FS.SetMarkerColor(g5FS_color1)
   g5FS.SetMarkerSize(1)
   g5FS.SetLineWidth(2)
   g5FS.SetFillColor(g5FS_color2)
   g5FS.SetFillStyle(3004)

   canvas = ROOT.TCanvas('canvas', 'canvas', 750, 750)
   canvas.cd()
   canvas.SetGrid(1,1)

   canvas.SetTopMargin(0.10)
   canvas.SetBottomMargin(0.15)
   canvas.SetRightMargin(0.05)
   canvas.SetLeftMargin(0.15)

   h0 = canvas.DrawFrame(0., 0., 165., 0.800)
   g4FS.Draw('3')
   g4FS.Draw('lx')
   g5FS.Draw('3')
   g5FS.Draw('lx')
   h0.Draw('axis,same')

   h0.SetTitle(';#mu_{R}^{fixed} = #mu_{F}^{fixed} [GeV];#sigma [pb]')
#   h0.GetXaxis().SetRangeUser(0., 155.)
#   h0.GetYaxis().SetRangeUser(0., 0.105)
   h0.GetXaxis().SetTitleSize(0.05)
   h0.GetXaxis().SetTitleOffset(1.2)
   h0.GetYaxis().SetTitleSize(0.05)
   h0.GetYaxis().SetTitleOffset(1.4)

   leg = ROOT.TLegend(0.17, 0.18, 0.60, 0.30)
   leg.SetBorderSize(0)
   leg.SetFillColor(0)
   leg.AddEntry(g4FS, '4FS (NLO): gg #rightarrow hb#bar{b}', 'lf')
   leg.AddEntry(g5FS, '5FS (NLO): b#bar{b} #rightarrow h', 'lf')
   leg.Draw('same')

   label1 = get_pavetext(0.17, 0.30, 0.60, 0.40, 0.0375, 'y^{#bar{MS}}_{b} = m_{b}(m_{b}) = 4.18 GeV')
   label1.SetFillColor(0)
   label1.SetTextAlign(12)
   label1.Draw('same')

   label2 = get_pavetext(0.6, 0.91, 0.95, 0.99, 0.05, '(13 TeV)')
   label2.SetFillColor(0)
   label2.SetTextAlign(32)
   label2.Draw('same')

   canvas.SetLogx(0)
   canvas.SetLogy(0)

   for _tmpext in EXTS:
     canvas.SaveAs(OUT_DIR+'/hb_inclXSecs_4FSvs5FS_scaleFixed.'+_tmpext)
   canvas.Close()

   ## --------------------------------------------------
   ## Plot: Higgs+Charm, 3FS vs 4FS, Dynamic scales
   ## --------------------------------------------------
   for dynScaleChoice in [-1, 1, 2, 3]:

     g3FS = plots_scaleDynam['yc3FS_dyn'+str(dynScaleChoice)]
     g3FS_color1 = ROOT.kOrange+1
     g3FS_color2 = ROOT.kOrange-9
     g3FS.SetLineColor(g3FS_color1)
     g3FS.SetMarkerColor(g3FS_color1)
     g3FS.SetMarkerSize(1)
     g3FS.SetLineWidth(2)
     g3FS.SetFillColor(g3FS_color2)
     g3FS.SetFillStyle(3002)

     g4FS = plots_scaleDynam['yc4FS_dyn'+str(dynScaleChoice)]
     g4FS_color1 = ROOT.kBlue+1
     g4FS_color2 = ROOT.kAzure-8
     g4FS.SetLineColor(g4FS_color1)
     g4FS.SetMarkerColor(g4FS_color1)
     g4FS.SetMarkerSize(1)
     g4FS.SetLineWidth(2)
     g4FS.SetFillColor(g4FS_color2)
     g4FS.SetFillStyle(3004)

     canvas = ROOT.TCanvas('canvas', 'canvas', 750, 750)
     canvas.cd()
     canvas.SetGrid(1,1)

     canvas.SetTopMargin(0.10)
     canvas.SetBottomMargin(0.15)
     canvas.SetRightMargin(0.05)
     canvas.SetLeftMargin(0.15)

     h0 = canvas.DrawFrame(0., 0., 2., 0.105)
     g3FS.Draw('3')
     g3FS.Draw('lx')
     g4FS.Draw('3')
     g4FS.Draw('lx')
     h0.Draw('axis,same')

     h0.SetTitle(';#mu_{R/F} / #mu_{0};#sigma [pb]')
#     h0.GetXaxis().SetRangeUser(0., 155.)
#     h0.GetYaxis().SetRangeUser(0., 0.105)
     h0.GetXaxis().SetTitleSize(0.05)
     h0.GetXaxis().SetTitleOffset(1.2)
     h0.GetYaxis().SetTitleSize(0.05)
     h0.GetYaxis().SetTitleOffset(1.4)

     leg = ROOT.TLegend(0.17, 0.18, 0.60, 0.30)
     leg.SetBorderSize(0)
     leg.SetFillColor(0)
     leg.AddEntry(g3FS, '3FS (NLO): gg #rightarrow hc#bar{c}', 'lf')
     leg.AddEntry(g4FS, '4FS (NLO): c#bar{c} #rightarrow h', 'lf')
     leg.Draw('same')

     label0 = get_pavetext(0.17, 0.91, 0.60, 0.99, 0.0375, 'Dynamic scale = '+str(dynScaleChoice))
     label0.SetFillColor(0)
     label0.SetTextAlign(12)
     label0.Draw('same')

     label1 = get_pavetext(0.17, 0.30, 0.60, 0.40, 0.0375, 'y^{#bar{MS}}_{c} = m_{c}(m_{c}) = 1.27 GeV')
     label1.SetFillColor(0)
     label1.SetTextAlign(12)
     label1.Draw('same')

     label2 = get_pavetext(0.6, 0.91, 0.95, 0.99, 0.05, '(13 TeV)')
     label2.SetFillColor(0)
     label2.SetTextAlign(32)
     label2.Draw('same')

     canvas.SetLogx(0)
     canvas.SetLogy(0)

     for _tmpext in EXTS:
       canvas.SaveAs(OUT_DIR+'/hc_inclXSecs_3FSvs4FS_scaleDynam_'+str(dynScaleChoice)+'.'+_tmpext)
     canvas.Close()

   ## ---------------------------------------------------
   ## Plot: Higgs+Bottom, 4FS vs 5FS, Dynamic scales
   ## ---------------------------------------------------
   for dynScaleChoice in [-1, 1, 2, 3]:

     g4FS = plots_scaleDynam['yb4FS_dyn'+str(dynScaleChoice)]
     g4FS_color1 = ROOT.kMagenta+3
     g4FS_color2 = ROOT.kMagenta-10
     g4FS.SetLineColor(g4FS_color1)
     g4FS.SetMarkerColor(g4FS_color1)
     g4FS.SetMarkerSize(1)
     g4FS.SetLineWidth(2)
     g4FS.SetFillColor(g4FS_color2)
     g4FS.SetFillStyle(3002)

     g5FS = plots_scaleDynam['yb5FS_dyn'+str(dynScaleChoice)]
     g5FS_color1 = ROOT.kGreen+2
     g5FS_color2 = ROOT.kGreen-8
     g5FS.SetLineColor(g5FS_color1)
     g5FS.SetMarkerColor(g5FS_color1)
     g5FS.SetMarkerSize(1)
     g5FS.SetLineWidth(2)
     g5FS.SetFillColor(g5FS_color2)
     g5FS.SetFillStyle(3004)

     canvas = ROOT.TCanvas('canvas', 'canvas', 750, 750)
     canvas.cd()
     canvas.SetGrid(1,1)

     canvas.SetTopMargin(0.10)
     canvas.SetBottomMargin(0.15)
     canvas.SetRightMargin(0.05)
     canvas.SetLeftMargin(0.15)

     h0 = canvas.DrawFrame(0., 0., 2., 0.800)
     g4FS.Draw('3')
     g4FS.Draw('lx')
     g5FS.Draw('3')
     g5FS.Draw('lx')
     h0.Draw('axis,same')

     h0.SetTitle(';#mu_{R/F} / #mu_{0};#sigma [pb]')
  #   h0.GetXaxis().SetRangeUser(0., 155.)
  #   h0.GetYaxis().SetRangeUser(0., 0.105)
     h0.GetXaxis().SetTitleSize(0.05)
     h0.GetXaxis().SetTitleOffset(1.2)
     h0.GetYaxis().SetTitleSize(0.05)
     h0.GetYaxis().SetTitleOffset(1.4)

     leg = ROOT.TLegend(0.17, 0.18, 0.60, 0.30)
     leg.SetBorderSize(0)
     leg.SetFillColor(0)
     leg.AddEntry(g4FS, '4FS (NLO): gg #rightarrow hb#bar{b}', 'lf')
     leg.AddEntry(g5FS, '5FS (NLO): b#bar{b} #rightarrow h', 'lf')
     leg.Draw('same')

     label0 = get_pavetext(0.17, 0.91, 0.60, 0.99, 0.0375, 'Dynamic scale = '+str(dynScaleChoice))
     label0.SetFillColor(0)
     label0.SetTextAlign(12)
     label0.Draw('same')

     label1 = get_pavetext(0.17, 0.30, 0.60, 0.40, 0.0375, 'y^{#bar{MS}}_{b} = m_{b}(m_{b}) = 4.18 GeV')
     label1.SetFillColor(0)
     label1.SetTextAlign(12)
     label1.Draw('same')

     label2 = get_pavetext(0.6, 0.91, 0.95, 0.99, 0.05, '(13 TeV)')
     label2.SetFillColor(0)
     label2.SetTextAlign(32)
     label2.Draw('same')

     canvas.SetLogx(0)
     canvas.SetLogy(0)

     for _tmpext in EXTS:
       canvas.SaveAs(OUT_DIR+'/hb_inclXSecs_4FSvs5FS_scaleDynam_'+str(dynScaleChoice)+'.'+_tmpext)
     canvas.Close()
