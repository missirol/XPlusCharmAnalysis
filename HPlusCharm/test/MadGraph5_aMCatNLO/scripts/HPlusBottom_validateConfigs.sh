#!/bin/bash -e

### check validity of configs:
### a series of ad-hoc checks to spot mistakes in certain MC configuration files

BASE_DIR="${CMSSW_BASE}"/src/XPlusCharmAnalysis/HPlusCharm/test/MadGraph5_aMCatNLO/prod

checkConfig_grep(){
  for file_i in "${@:3}"; do
    if [ $(grep -i "${1}" "${file_i}" | wc -l) -ne "${2}" ]; then
      printf "%s\n" "-------------------------------"
      printf "%s\n%s\n%s\n" "CHECK FAILED:" "${file_i}" "${1}"
      printf "%s\n" "-------------------------------"
      exit 1
    fi
  done
  unset file_i
}

###
### checks on MG5 run-cards
###
checkConfig_grep     "     = shower_scale_factor" 1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*/*_run_card.dat
checkConfig_grep      " = dynamical_scale_choice" 1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*/*_run_card.dat
checkConfig_grep             " = fixed_ren_scale" 1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*/*_run_card.dat
checkConfig_grep             " = fixed_fac_scale" 1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*/*_run_card.dat
checkConfig_grep               " = mur_ref_fixed" 1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*/*_run_card.dat
checkConfig_grep           "33.7 = mur_ref_fixed" 1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*/*_run_card.dat
checkConfig_grep               " = muf_ref_fixed" 1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*/*_run_card.dat
checkConfig_grep           "33.7 = muf_ref_fixed" 1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*/*_run_card.dat
checkConfig_grep                " = mur_over_ref" 1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*/*_run_card.dat
checkConfig_grep                " = muf_over_ref" 1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*/*_run_card.dat

checkConfig_grep   "\-1 = dynamical_scale_choice" 1 "${BASE_DIR}"/cards/HPlusBottom*_MuRFScaleDyn*HTo*/*_run_card.dat
checkConfig_grep "0.5      = shower_scale_factor" 1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*/*_run_card.dat

checkConfig_grep  "0.5 = mur_over_ref" 1 "${BASE_DIR}"/cards/HPlusBottom_*_MuRFScaleDynX0p50_*/*_run_card.dat
checkConfig_grep  "0.5 = muf_over_ref" 1 "${BASE_DIR}"/cards/HPlusBottom_*_MuRFScaleDynX0p50_*/*_run_card.dat

checkConfig_grep  "3 = ickkw"          1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*amcatnloFXFX_*/*_run_card.dat
checkConfig_grep  "0 = ickkw"          1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*amcatnlo_*/*_run_card.dat

checkConfig_grep  "1.0 = jetradius"    1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*amcatnloFXFX_*/*_run_card.dat
checkConfig_grep  "0.7 = jetradius"    1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*amcatnlo_*/*_run_card.dat

checkConfig_grep  "10.0 = ptj"         1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*amcatnloFXFX_*/*_run_card.dat
checkConfig_grep  "\-1.0 = ptj"        1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*amcatnlo_*/*_run_card.dat

checkConfig_grep  "generate p p > h \[QCD\] @0"       1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*amcatnloFXFX_*/*_proc_card.dat
checkConfig_grep  "add process p p > h j \[QCD\] @1"  1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*amcatnloFXFX_*/*_proc_card.dat
checkConfig_grep  "define p = g u u~ d d~ s s~ c c~"       1 "${BASE_DIR}"/cards/HPlusBottom_4FS*HTo*amcatnlo*/*_proc_card.dat
checkConfig_grep  "define j = g u u~ d d~ s s~ c c~"       1 "${BASE_DIR}"/cards/HPlusBottom_4FS*HTo*amcatnlo*/*_proc_card.dat
checkConfig_grep  "define p = g u u~ d d~ s s~ c c~ b b~"       0 "${BASE_DIR}"/cards/HPlusBottom_4FS*HTo*amcatnlo*/*_proc_card.dat
checkConfig_grep  "define j = g u u~ d d~ s s~ c c~ b b~"       0 "${BASE_DIR}"/cards/HPlusBottom_4FS*HTo*amcatnlo*/*_proc_card.dat
checkConfig_grep  "define p = g u u~ d d~ s s~ c c~ b b~"       1 "${BASE_DIR}"/cards/HPlusBottom_5FS*HTo*amcatnlo*/*_proc_card.dat
checkConfig_grep  "define j = g u u~ d d~ s s~ c c~ b b~"       1 "${BASE_DIR}"/cards/HPlusBottom_5FS*HTo*amcatnlo*/*_proc_card.dat

#checkConfig_grep "0.25     = shower_scale_factor" 1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*_PSScaleDynX0p25_*/*_run_card.dat
#checkConfig_grep "0.5      = shower_scale_factor" 1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*_PSScaleDynX0p50_*/*_run_card.dat
#checkConfig_grep "1.0      = shower_scale_factor" 1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*_PSScaleDynX1p00_*/*_run_card.dat
#checkConfig_grep "1.5      = shower_scale_factor" 1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*_PSScaleDynX1p50_*/*_run_card.dat
#checkConfig_grep "2.0      = shower_scale_factor" 1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*_PSScaleDynX2p00_*/*_run_card.dat

checkConfig_grep '4 0.000000e+00 # MC'  1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*/*_param_card.dat
checkConfig_grep '5 4.920000e+00 # MB'  1 "${BASE_DIR}"/cards/HPlusBottom_4FS_*HTo*/*_param_card.dat
checkConfig_grep '5 0.000000e+00 # MB'  1 "${BASE_DIR}"/cards/HPlusBottom_5FS_*HTo*/*_param_card.dat
checkConfig_grep '4 0.000000e+00 # ymc' 1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*/*_param_card.dat
checkConfig_grep '5 4.180000e+00 # ymb' 1 "${BASE_DIR}"/cards/HPlusBottom_*HTo*/*_param_card.dat

checkConfig_grep 'runalpha(apimZ,MDL_MZ,mbmb,4d0,4,0,apimb)' 4 "${BASE_DIR}"/cards/HPlusBottom_4FS_*HTo*/*_mg5amc.patch
checkConfig_grep 'runalpha(apimZ,MDL_MZ,mbmb,4d0,4,0,apimb)' 2 "${BASE_DIR}"/cards/HPlusBottom_5FS_*HTo*/*_mg5amc.patch
checkConfig_grep 'runalpha(apimZ,MDL_MZ,mbmb,5d0,4,0,apimb)' 2 "${BASE_DIR}"/cards/HPlusBottom_5FS_*HTo*/*_mg5amc.patch
checkConfig_grep 'MDL_MZ,3d0' 0 "${BASE_DIR}"/cards/HPlusBottom_*HTo*/*_mg5amc.patch
checkConfig_grep 'MDL_YC'     0 "${BASE_DIR}"/cards/HPlusBottom_*HTo*/*_mg5amc.patch

checkConfig_grep 'lhaid = cms.uint32(325500))' 2 "${BASE_DIR}"/wfs/HPlusBottom_4FS_MuRFScaleDyn*HTo*amcatnlo_*.json
checkConfig_grep 'lhaid = cms.uint32(325500))' 0 "${BASE_DIR}"/wfs/HPlusBottom_5FS_MuRFScaleDyn*HTo*amcatnlo_*.json
checkConfig_grep 'lhaid = cms.uint32(325300))' 2 "${BASE_DIR}"/wfs/HPlusBottom_5FS_MuRFScaleDyn*HTo*amcatnlo*.json

checkConfig_grep 'loop_sm_MSbar_yb_yc.tar.gz' 1 "${BASE_DIR}"/cards/HPlusBottom_*/*_extramodels.dat

# compare HToGG and HToZZTo4L cards
set +e
for prodType1 in HPlusBottom_4FS_MuRFScaleDynX0p50 HPlusBottom_5FS_MuRFScaleDynX0p50; do
  for mcGenType in amcatnlo amcatnloFXFX; do
    if [ ! -d "${BASE_DIR}"/cards/"${prodType1}"_HToGG_M125_TuneCP5_13TeV_"${mcGenType}"_pythia8 ]; then
      continue
    fi
    for filePosx in _extramodels.dat _mg5amc.patch _param_card.dat _proc_card.dat _run_card.dat ; do
      diff -r "${BASE_DIR}"/cards/"${prodType1}"_HToGG_M125_TuneCP5_13TeV_"${mcGenType}"_pythia8/*"${filePosx}" \
              "${BASE_DIR}"/cards/"${prodType1}"_HToZZTo4L_M125_TuneCP5_13TeV_"${mcGenType}"_JHUGenV7011_pythia8/*"${filePosx}"
    done
    unset filePosx
  done
  unset mcGenType
done
unset prodType1

unset BASE_DIR checkConfig_grep
