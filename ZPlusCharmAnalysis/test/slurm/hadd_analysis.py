import os
import sys
import subprocess

def run_cmd(cmd):
    #print(cmd)
    process_Data = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE)
    output, error = process_Data.communicate()
    return output



if __name__ == '__main__':
    args = sys.argv

    out_histo = 'Analysis_out.root'

    print('Input:', args[1])


    if os.path.isfile(os.path.join(args[1], out_histo)):
        print("Warnign!", os.path.join(args[1], out_histo), "exists already")
    else:
        file_list = []

        for root, dirs, files in os.walk(args[1], topdown=True):
            for name in files:
                if name[-8:] == 'out.root':
                    #print('add:',os.path.join(root, name))
                    file_list.append(os.path.join(root, name))
        if len(file_list) == 0:
            print("Warning! No output ROOT file found.")

        cmd = 'hadd ' + os.path.join(args[1], out_histo)

        for ana_file in file_list:
            cmd = cmd + ' ' + ana_file

        run_cmd(cmd)


