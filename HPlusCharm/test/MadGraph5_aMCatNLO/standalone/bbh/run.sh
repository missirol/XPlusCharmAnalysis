#!/bin/bash -ex

# script to execute the recipe described in (see https://arxiv.org/pdf/1409.5301.pdf)
# https://twiki.cern.ch/twiki/bin/view/LHCPhysics/LHCHWGBBH#Available_bbH_NLO_MC_generators

if [ ! -d CMSSW_10_6_12 ]; then
  export SCRAM_ARCH=slc7_amd64_gcc700
  scram p CMSSW CMSSW_10_6_12
fi

cd CMSSW_10_6_12/src
eval `scram runtime -sh`
cd ../..

## MG5
if [ ! -d MG5_aMC_v2_6_1 ]; then
  wget https://cms-project-generators.web.cern.ch/cms-project-generators/MG5_aMC_v2.6.1.tar.gz
  tar xvzf MG5_aMC_v2.6.1.tar.gz
  rm -f MG5_aMC_v2.6.1.tar.gz

  # launch a process in order to compile MG5
  cd MG5_aMC_v2_6_1
  cat <<EOF > tmp.txt
generate p p > h b b~ [QCD]
output tmp_out
EOF
  ./bin/mg5 tmp.txt
  rm -rf tmp.txt tmp_out
  cd ..
fi

## bbH-4FS: pre-made MG5 output-folder
if [ ! -d bbH_4FS_yb2 ]; then
  wget https://cp3.irmp.ucl.ac.be/projects/madgraph/raw-attachment/wiki/bbH/bbH_4FS_yb2_v2.6.1.tar.gz
  tar xvzf bbH_4FS_yb2_v2.6.1.tar.gz 
  rm -f bbH_4FS_yb2_v2.6.1.tar.gz

  # edit bbH_4FS_yb2/Cards/amcatnlo_configuration.txt
  # - add paths to MG5 installation, and LHAPDF config
  # - disable fastjet
  cat <<EOF >> bbH_4FS_yb2/Cards/amcatnlo_configuration.txt
mg5_path = ${PWD}/MG5_aMC_v2_6_1
lhapdf = /cvmfs/cms.cern.ch/slc7_amd64_gcc700/external/lhapdf/6.2.3-a2a84f5990d32c24c7240b02577bf55e/bin/lhapdf-config
EOF
  sed -i '/fastjet/d;/SET_TO_YOUR_MG5_AMC_PATH/d' bbH_4FS_yb2/Cards/amcatnlo_configuration.txt
fi

# compute xsec
cat <<EOF > tmp.txt
shower=OFF
fixed_order=ON
done
set  mb 4.75
set ymb 4.34
set ptj -1
set pdlabel lhapdf
set lhaid 23300
done
EOF
cat tmp.txt | ./bbH_4FS_yb2/bin/generate_events
rm -f tmp.txt
