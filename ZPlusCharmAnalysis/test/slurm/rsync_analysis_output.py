import os
import sys
import subprocess

def run_cmd(cmd):
    print(cmd)
    process_Data = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE)
    output, error = process_Data.communicate()
    return output



if __name__ == '__main__':
    args = sys.argv

    out_histo = 'Analysis_out.root'

    cmd = 'rsync -avz {0} {1}' 
    print('Input:', args[1]) # /work/noehte_l/slurm_output/
    print('Output:', args[2]) # /work/noehte_l/analysis_archive/meeting_2021_w32/

    
    if not os.path.isdir(args[1]):
        print("Warnign!", args[1], "does not exists")
    else:
        #file_list = []
        cmd_list = []

        for root, dirs, files in os.walk(args[1], topdown=True):
            for name in files:
                if name == out_histo:
                    #print('add:',os.path.join(root, name))
                    #print('in:', os.path.basename(root))
                    #file_list.append(os.path.join(root, name))
                    cmd_list.append(cmd.format(os.path.join(root,name),os.path.join(args[2],os.path.basename(root)+'.root')))



        for command in cmd_list:
            #print(command)
            run_cmd(command)

        #for ana_file in file_list:
            #cmd = cmd + ' ' + ana_file
            #print(ana_file)

        #run_cmd(cmd)


