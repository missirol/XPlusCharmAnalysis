#!/bin/bash -e

### check validity of configs:
### a series of ad-hoc checks to spot mistakes in certain MC configuration files

BASE_DIR="${CMSSW_BASE}"/src/XPlusCharmAnalysis/HPlusCharm/test/MadGraph5_aMCatNLO/prod

checkConfig_grep(){
  for file_i in "${@:3}"; do
    if [ $(grep -i "${1}" "${file_i}" | wc -l) -ne "${2}" ]; then
      printf "%s\n" "-------------------------------"
      printf "%s\n%s\n" "CHECK FAILED:" "${file_i}" "${1}" $(grep -i "${1}" "${file_i}")
      printf "%s\n" "-------------------------------"
      exit 1
    fi
  done
  unset file_i
}

###
### checks on MG5 run-cards
###
checkConfig_grep      "    = shower_scale_factor" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*/*_run_card.dat
checkConfig_grep      " = dynamical_scale_choice" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*/*_run_card.dat
checkConfig_grep             " = fixed_ren_scale" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*/*_run_card.dat
checkConfig_grep             " = fixed_fac_scale" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*/*_run_card.dat
checkConfig_grep               " = mur_ref_fixed" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*/*_run_card.dat
checkConfig_grep           "32.0 = mur_ref_fixed" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*/*_run_card.dat
checkConfig_grep               " = muf_ref_fixed" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*/*_run_card.dat
checkConfig_grep           "32.0 = muf_ref_fixed" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*/*_run_card.dat
checkConfig_grep                " = mur_over_ref" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*/*_run_card.dat
checkConfig_grep                " = muf_over_ref" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*/*_run_card.dat

checkConfig_grep   "\-1 = dynamical_scale_choice" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleDyn*/*_run_card.dat
checkConfig_grep     "0 = dynamical_scale_choice" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleFixed*/*_run_card.dat

checkConfig_grep "0.125    = shower_scale_factor" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_PSScaleDynX0p12_*/*_run_card.dat
checkConfig_grep "0.25     = shower_scale_factor" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_PSScaleDynX0p25_*/*_run_card.dat
checkConfig_grep "0.5      = shower_scale_factor" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_PSScaleDynX0p50_*/*_run_card.dat
checkConfig_grep "1.0      = shower_scale_factor" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_PSScaleDynX1p00_*/*_run_card.dat
checkConfig_grep "1.5      = shower_scale_factor" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_PSScaleDynX1p50_*/*_run_card.dat
checkConfig_grep "2.0      = shower_scale_factor" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_PSScaleDynX2p00_*/*_run_card.dat

checkConfig_grep "0.125 = mur_over_ref" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleDynX0p12_*/*_run_card.dat
checkConfig_grep "0.125 = muf_over_ref" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleDynX0p12_*/*_run_card.dat

checkConfig_grep "0.25 = mur_over_ref" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleDynX0p25_*/*_run_card.dat
checkConfig_grep "0.25 = muf_over_ref" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleDynX0p25_*/*_run_card.dat

checkConfig_grep  "0.5 = mur_over_ref" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleDynX0p50_*/*_run_card.dat
checkConfig_grep  "0.5 = muf_over_ref" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleDynX0p50_*/*_run_card.dat

checkConfig_grep  "1.0 = mur_over_ref" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleDynX1p00_*/*_run_card.dat
checkConfig_grep  "1.0 = muf_over_ref" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleDynX1p00_*/*_run_card.dat

checkConfig_grep  "1.5 = mur_over_ref" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleDynX1p50_*/*_run_card.dat
checkConfig_grep  "1.5 = muf_over_ref" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleDynX1p50_*/*_run_card.dat

checkConfig_grep  "2.0 = mur_over_ref" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleDynX2p00_*/*_run_card.dat
checkConfig_grep  "2.0 = muf_over_ref" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleDynX2p00_*/*_run_card.dat

checkConfig_grep "False = fixed_ren_scale" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleDyn*/*_run_card.dat
checkConfig_grep "False = fixed_fac_scale" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleDyn*/*_run_card.dat

checkConfig_grep "True = fixed_ren_scale" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleFixed*/*_run_card.dat
checkConfig_grep "True = fixed_fac_scale" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleFixed*/*_run_card.dat

checkConfig_grep "1.0 = mur_over_ref" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleFixed*/*_run_card.dat
checkConfig_grep "1.0 = muf_over_ref" 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*_MuRFScaleFixed*/*_run_card.dat

checkConfig_grep '5 4.920000e+00 # MB'  1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*/*_param_card.dat
checkConfig_grep '4 1.510000e+00 # MC'  1 "${BASE_DIR}"/cards/HPlusCharmGENVal_3FS_*/*_param_card.dat
checkConfig_grep '4 0.000000e+00 # MC'  1 "${BASE_DIR}"/cards/HPlusCharmGENVal_4FS_*/*_param_card.dat
checkConfig_grep '4 0.986000e+00 # ymc' 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*/*_param_card.dat

checkConfig_grep 'runalpha(apimZ,MDL_MZ,mbmb,4d0,4,0,apimb)' 2 "${BASE_DIR}"/cards/HPlusCharmGENVal_3FS_*/*_mg5amc.patch
checkConfig_grep 'runalpha(apimZ,MDL_MZ,3d0,3d0,4,0,apimb)'  2 "${BASE_DIR}"/cards/HPlusCharmGENVal_3FS_*/*_mg5amc.patch
checkConfig_grep 'runalpha(apimZ,MDL_MZ,mbmb,4d0,4,0,apimb)' 2 "${BASE_DIR}"/cards/HPlusCharmGENVal_4FS_*/*_mg5amc.patch
checkConfig_grep 'runalpha(apimZ,MDL_MZ,3d0,4d0,4,0,apimb)'  2 "${BASE_DIR}"/cards/HPlusCharmGENVal_4FS_*/*_mg5amc.patch
checkConfig_grep 'MDL_YB' 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*/*_mg5amc.patch

checkConfig_grep 'loop_sm_MSbar_yb_yc.tar.gz' 1 "${BASE_DIR}"/cards/HPlusCharmGENVal_*/*_extramodels.dat

unset BASE_DIR checkConfig_grep
