import subprocess
import time

def run_cmd(cmd):
    print(cmd)
    process_Data = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE)
    output, error = process_Data.communicate()
    return output

def byte_to_list(byte_string):
    return str(byte_string)[2:-3].split('\\n')

def print_list(input_list):
    for line in input_list:
        print(line)
    print(len(input_list))


if(__name__ == '__main__'):
    import os
    import sys

    args = sys.argv

    ## define directories
    cwd = os.getcwd()
    file_dir = os.path.dirname(__file__)
    out_dir = args[1] #'/work/noehte_l/tests/job_test/test2/'
    if not os.path.exists(out_dir):
        os.makedirs(out_dir)
    
    nanoAOD_file_idx = int(eval(args[3])) - 1

    ## necessary files in the directory from where you run the script
    pileup_histo = os.path.join(file_dir, 'pileup_hist_2016.root')
    golden_json = os.path.join(cwd, 'Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt') # '/afs/cern.ch/cms/CAF/CMSCOMM/COMM_DQM/certification/Collisions16/13TeV/Legacy_2016/Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt'
    #pileup_txt_2016_ultralegacy = os.path.join(cwd, 'pileup_latest.txt') # "/afs/cern.ch/cms/CAF/CMSCOMM/COMM_DQM/certification/Collisions16/13TeV/PileUp/UltraLegacy/pileup_latest.txt"


    ## input files
    url = 'root://cms-xrd-global.cern.ch/'
    file_list_cmd = {'RUN2016B' : 'dasgoclient --query="file dataset=/SingleMuon/Run2016B_ver2-Nano25Oct2019_ver2-v1/NANOAOD"',
                     'RUN2016C' : 'dasgoclient --query="file dataset=/SingleMuon/Run2016C-Nano25Oct2019-v1/NANOAOD"',
                     'RUN2016D' : 'dasgoclient --query="file dataset=/SingleMuon/Run2016D-Nano25Oct2019-v1/NANOAOD"',
                     'RUN2016E' : 'dasgoclient --query="file dataset=/SingleMuon/Run2016E-Nano25Oct2019-v1/NANOAOD"',
                     'RUN2016F' : 'dasgoclient --query="file dataset=/SingleMuon/Run2016F-Nano25Oct2019-v1/NANOAOD"',
                     'RUN2016G' : 'dasgoclient --query="file dataset=/SingleMuon/Run2016G-Nano25Oct2019-v1/NANOAOD"',
                     'RUN2016H' : 'dasgoclient --query="file dataset=/SingleMuon/Run2016H-Nano25Oct2019-v1/NANOAOD"',
                     'DYToLL_0J_13TeV-amcatnloFXFX-pythia8' : 'dasgoclient --query="file dataset=/DYToLL_0J_13TeV-amcatnloFXFX-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8_ext1-v1/NANOAODSIM"',
                     'DYToLL_1J_13TeV-amcatnloFXFX-pythia8' : 'dasgoclient --query="file dataset=/DYToLL_1J_13TeV-amcatnloFXFX-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8_ext1-v1/NANOAODSIM"',
                     'DYToLL_2J_13TeV-amcatnloFXFX-pythia8' : 'dasgoclient --query="file dataset=/DYToLL_2J_13TeV-amcatnloFXFX-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM"',
                     'DYJetsToLL_M-50_TuneCUETP8M1_13TeV-madgraphMLM-pythia8' : 'dasgoclient --query="file dataset=/DYJetsToLL_M-50_TuneCUETP8M1_13TeV-madgraphMLM-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8_ext1-v1/NANOAODSIM"',
                     'DY01234jets_13TeV-sherpa' : 'dasgoclient --query="file dataset=/DY01234jets_13TeV-sherpa/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM"',
                     'TTJets_Dilept_TuneCUETP8M2T4_13TeV-amcatnloFXFX-pythia8' : 'dasgoclient --query="file dataset=/TTJets_Dilept_TuneCUETP8M2T4_13TeV-amcatnloFXFX-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM"',
                     'TTJets_TuneCUETP8M2T4_13TeV-amcatnloFXFX-pythia8' : 'dasgoclient --query="file dataset=/TTJets_TuneCUETP8M2T4_13TeV-amcatnloFXFX-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM"',
                     'TTJets_TuneCP5_PSweights_13TeV-amcatnloFXFX-pythia8' : 'dasgoclient --query="file dataset=/TTJets_TuneCP5_PSweights_13TeV-amcatnloFXFX-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM"',
                     'WW_TuneCUETP8M1_13TeV-pythia8' : 'dasgoclient --query="file dataset=/WW_TuneCUETP8M1_13TeV-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM"',
                     'WZ_TuneCUETP8M1_13TeV-pythia8' : 'dasgoclient --query="file dataset=/WZ_TuneCUETP8M1_13TeV-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM"',
                     'ZZ_TuneCUETP8M1_13TeV-pythia8' : 'dasgoclient --query="file dataset=/ZZ_TuneCUETP8M1_13TeV-pythia8/RunIISummer16NanoAODv7-PUMoriond17_Nano02Apr2020_102X_mcRun2_asymptotic_v8-v1/NANOAODSIM"' }
    
    dataset = args[2]

    file_list_bstring = run_cmd(file_list_cmd[dataset])
    input_file_list = byte_to_list(file_list_bstring)

    
    #print(file_list_bstring)

    #print('file list')
    #print_list(input_file_list)

    
    ## number of true interactions
    input_file = '\\"'+url+input_file_list[nanoAOD_file_idx]+'\\"'
    output_file ='\\"'+out_dir+input_file_list[nanoAOD_file_idx][-41:-5]+'_nTrueInt.root'+'\\"'
    n_true_int_cmd = 'root -b -q -l GetNTrueInt_plot.C+"({0},{1})"'.format(input_file, output_file)
    #print(n_true_int_cmd)
    n_true_int_output = run_cmd(n_true_int_cmd)
    #print(n_true_int_output)

    ## pileup
    ## JSON files https://twiki.cern.ch/twiki/bin/viewauth/CMS/PileupJSONFileforData
    run_cmd('cp {0} {1}'.format(pileup_histo, out_dir))
    
    run_cmd('cp {0} {1}'.format(golden_json, os.path.join(out_dir,input_file_list[nanoAOD_file_idx][-41:-5]+"_Golden.json")))

    ## run the analysis
    ### copy comfig
    if dataset[:3] == 'RUN':
        config_template = os.path.join(file_dir, '{}_template.conf'.format('data'))
    else:
        config_template = os.path.join(file_dir, '{}_template.conf'.format('MC'))
    config_destination = out_dir+input_file_list[nanoAOD_file_idx][-41:-5]+'_out.conf'

    run_cmd('cp {0} {1}'.format(config_template, config_destination))

    run_script = '/t3home/noehte_l/mysandbox/VO_CMS_SW_2/CMSSW_10_2_22/src/XPlusCharmAnalysis/ZPlusCharmAnalysis/test/run.py'
    tree = 'Events'
    plugin = 'AnalysisDriverTaggingEfficiency01'

    analysis_input = url+input_file_list[nanoAOD_file_idx]
    analysis_output = config_destination[:-4]+'root'

    if os.path.exists(config_destination):
        cmd_analysis = run_script + ' -i ' + analysis_input + ' -t ' + tree + ' -o ' + analysis_output + ' -p ' + plugin + ' -v 100'
        analysis_stdout = run_cmd(cmd_analysis)
        print(80*'#')
        print(analysis_stdout)
        print(80*'#')

    else:
        print("### No config file ###")





