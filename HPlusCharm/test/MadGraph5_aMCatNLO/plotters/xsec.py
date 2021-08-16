#!/usr/bin/env python
import os
import ROOT

from common.plot import *

def make_graph(name, values):
  g0 = ROOT.TGraphAsymmErrors()
  g0.SetName(name)
  for point_i in values:
    g0_n = g0.GetN()
    g0.SetPoint(g0_n, point_i[0], point_i[1])
    g0.SetPointEXhigh(g0_n, 0.)
    g0.SetPointEXlow(g0_n, 0.)
    g0.SetPointEYhigh(g0_n, abs(point_i[1] * point_i[2]/100.))
    g0.SetPointEYlow(g0_n, abs(point_i[1] * point_i[3]/100.))

  return g0

if __name__ == '__main__':

   ROOT.gROOT.SetBatch()
   ROOT.TGaxis.SetMaxDigits(4)

   OUT_DIR = 'tmptmptmp2'
   os.makedirs(OUT_DIR)

   # XSec: Charm, 3FS
   plots_yc3FS = [
     [ 10., 7.929e-02, +19.9, -24.5],
     [ 20., 6.569e-02, +20.6, -25.0],
     [ 30., 5.895e-02, +27.3, -24.8],
     [ 40., 5.420e-02, +29.1, -24.2],
     [ 50., 5.101e-02, +29.9, -23.9],
     [ 60., 4.801e-02, +29.8, -23.4],
     [ 70., 4.587e-02, +29.8, -23.1],
     [ 80., 4.450e-02, +29.7, -22.8],
     [ 90., 4.250e-02, +29.4, -22.4],
     [100., 4.139e-02, +29.4, -22.3],
     [110., 4.015e-02, +29.1, -22.0],
     [120., 3.898e-02, +28.9, -21.8],
     [130., 3.867e-02, +29.1, -21.8],
     [140., 3.784e-02, +28.7, -21.6],
     [150., 3.731e-02, +28.8, -21.5],
     [160., 3.605e-02, +28.3, -21.3],
   ]

   # XSec: Charm, 4FS
   plots_yc4FS = [
     [ 10., 8.299e-02, +20.1, -39.2],
     [ 20., 8.142e-02,  +8.7, -23.7],
     [ 30., 8.200e-02,  +5.3, -18.6],
     [ 40., 8.174e-02,  +3.6, -15.8],
     [ 50., 8.249e-02,  +3.8, -14.2],
     [ 60., 8.331e-02,  +3.7, -13.0],
     [ 70., 8.349e-02,  +3.9, -12.2],
     [ 80., 8.395e-02,  +4.0, -11.7],
     [ 90., 8.472e-02,  +4.0, -11.2],
     [100., 8.473e-02,  +3.9, -10.6],
     [110., 8.581e-02,  +4.2, -10.5],
     [120., 8.565e-02,  +4.1, -10.1],
     [130., 8.625e-02,  +4.2, -10.0],
     [140., 8.615e-02,  +4.1,  -9.7],
     [150., 8.679e-02,  +4.2,  -9.6],
     [160., 8.704e-02,  +4.2,  -9.4],
   ]

   # XSec: Bottom, 4FS
   plots_yb4FS = [
     [ 10., 5.886e-01, +22.2, -36.6],
     [ 20., 5.005e-01, +19.6, -21.1],
     [ 30., 4.446e-01, +21.1, -21.7],
     [ 40., 4.061e-01, +24.5, -21.8],
     [ 50., 3.795e-01, +25.5, -21.5],
     [ 60., 3.620e-01, +26.8, -21.6],
     [ 70., 3.439e-01, +26.9, -21.4],
     [ 80., 3.303e-01, +27.1, -21.2],
     [ 90., 3.171e-01, +27.0, -21.0],
     [100., 3.113e-01, +27.2, -20.9],
     [110., 3.037e-01, +27.2, -20.8],
     [120., 2.933e-01, +27.2, -20.7],
     [130., 2.874e-01, +27.0, -20.5],
     [140., 2.802e-01, +26.9, -20.4],
     [150., 2.733e-01, +26.7, -20.2],
     [160., 2.705e-01, +27.0, -20.3],
   ]

   # XSec: Bottom, 5FS
   plots_yb5FS = [
     [ 10., 4.029e-01, +60.8, -97.9],
     [ 20., 4.935e-01, +13.5, -46.8],
     [ 30., 5.162e-01,  +8.0, -32.5],
     [ 40., 5.397e-01,  +9.1, -25.9],
     [ 50., 5.526e-01, +10.2, -22.0],
     [ 60., 5.676e-01, +10.6, -19.4],
     [ 70., 5.806e-01, +11.1, -17.7],
     [ 80., 5.950e-01, +11.6, -16.6],
     [ 90., 6.048e-01, +11.7, -15.5],
     [100., 6.137e-01, +11.7, -14.6],
     [110., 6.226e-01, +11.8, -13.9],
     [120., 6.329e-01, +11.8, -13.5],
     [130., 6.438e-01, +11.9, -13.2],
     [140., 6.479e-01, +11.7, -12.5],
     [150., 6.565e-01, +11.7, -12.3],
     [160., 6.634e-01, +11.7, -12.0],
   ]

   ## --------------------------
   ## Plot: Charm - 3FS vs 4FS
   ## --------------------------
   g3FS = make_graph('3FS', plots_yc3FS)
   g3FS_color1 = ROOT.kOrange+1
   g3FS_color2 = ROOT.kOrange-9
   g3FS.SetLineColor(g3FS_color1)
   g3FS.SetMarkerColor(g3FS_color1)
   g3FS.SetMarkerSize(1)
   g3FS.SetLineWidth(2)
   g3FS.SetFillColor(g3FS_color2)
   g3FS.SetFillStyle(3002)

   g4FS = make_graph('4FS', plots_yc4FS)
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

   canvas.SaveAs(OUT_DIR+'/hc_inclXSecs_3FSvs4FS.pdf')
   canvas.Close()

   ## --------------------------
   ## Plot: Bottom - 4FS vs 5FS
   ## --------------------------
   g4FS = make_graph('4FS', plots_yb4FS)
   g4FS_color1 = ROOT.kMagenta+3
   g4FS_color2 = ROOT.kMagenta-10
   g4FS.SetLineColor(g4FS_color1)
   g4FS.SetMarkerColor(g4FS_color1)
   g4FS.SetMarkerSize(1)
   g4FS.SetLineWidth(2)
   g4FS.SetFillColor(g4FS_color2)
   g4FS.SetFillStyle(3002)

   g5FS = make_graph('5FS', plots_yb5FS)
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

   canvas.SaveAs(OUT_DIR+'/hb_inclXSecs_4FSvs5FS.pdf')
   canvas.Close()
