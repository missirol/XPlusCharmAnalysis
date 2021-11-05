#!/bin/bash -ex

baseDir="${CMSSW_BASE}"/src/XPlusCharmAnalysis/HPlusCharm/test/MadGraph5_aMCatNLO
[ -d "${baseDir}" ] || exit 1

cardsOldTag=HPlusCharm_4FS_M125_13TeV_amcatnloFXFX_pythia8
cardsNewTag=HPlusCharm_4FS_DynScaleEtOver4_M125_13TeV_amcatnloFXFX_pythia8

cardsLabel=M125
fragsLabel=HToGG_M125

# cards/
mkdir -p "${baseDir}"/prod/cards/"${cardsNewTag}"
for oldFile_i in "${baseDir}"/prod/cards/"${cardsOldTag}"/"${cardsOldTag}"_*.*; do
  oldPrefix="${baseDir}"/prod/cards/"${cardsOldTag}"/"${cardsOldTag}"
  newPrefix="${baseDir}"/prod/cards/"${cardsNewTag}"/"${cardsNewTag}"
  newFile_i=${oldFile_i/${oldPrefix}_/${newPrefix}_}

  cp "${oldFile_i}" "${newFile_i}"
  if [[ "${newFile_i}" == "${newPrefix}"_proc_card*.* ]]; then
    sed -i "s|${cardsOldTag}|${cardsNewTag}|g" "${newFile_i}"
  fi
done
unset oldFile_i

# fragments/
fragsOldTag="${cardsOldTag/${cardsLabel}/${fragsLabel}}"
fragsNewTag="${cardsNewTag/${cardsLabel}/${fragsLabel}}"

cp "${baseDir}"/prod/fragments/"${fragsOldTag}".py \
   "${baseDir}"/prod/fragments/"${fragsNewTag}".py

## wfs/
#for oldFile_i in "${baseDir}"/prod/wfs/"${fragsOldTag}"_*.json; do
#  oldPrefix=${baseDir}/prod/wfs/${fragsOldTag}
#  newPrefix=${baseDir}/prod/wfs/${fragsNewTag}
#  echo cp "${oldFile_i}" "${oldFile_i/${oldPrefix}/${newPrefix}}"
#done
#unset file_i
