import os
import sys
#import numpy as np

arguments = sys.argv
how_to_execute = "python3 " + __file__ + " <path_to_folder>"

pwd = os.getcwd()
#VO_CMS_SW_path = "~/mysandbox/VO_CMS_SW/"
VO_CMS_SW_path = "./../VO_CMS_SW/"

try:
  #mypath = os.path.join(pwd, arguments[1])
  mypath = arguments[1]
except: 
  print("Error: please give a path\n", how_to_execute)
finally:
  print("Path ", mypath, "was given as input")

try:
    dryrun = arguments[2]
    print("Dryrun mode")
except:
    dryrun = "none"

if dryrun == "dryrun":
    is_dryrun = True
else:
    is_dryrun = False


pwd = os.getcwd()

path = os.path.join(pwd, mypath)

run_list = []

for root, dirs, files in os.walk(path):
    for name in files:
        if name[-5:] == ".conf":
            print("Found:", name)
            run_list.append(name[:-5])

for run_name in run_list:
    if run_name[:2] == "MC":
        cmd = VO_CMS_SW_path + "CMSSW_10_2_22/src/XPlusCharmAnalysis/TestAnalysis/test/run.py -i nanoAOD_MC_testFile.root -t Events -o " + mypath + run_name + ".root -p AnalysisDriverTest01 -v 100"
        print("Executing:\n", cmd)
        if not is_dryrun:
            os.system(cmd)
    elif run_name[:4] == "DATA":
        cmd = VO_CMS_SW_path + "CMSSW_10_2_22/src/XPlusCharmAnalysis/TestAnalysis/test/run.py -i nanoAOD_testFile.root -t Events -o " + mypath + run_name + ".root -p AnalysisDriverTest01 -v 100"
        print("Executing:\n", cmd)
        if not is_dryrun:
            os.system(cmd)
    else:
        print("Error: Start your config file with either MC or DATA")


