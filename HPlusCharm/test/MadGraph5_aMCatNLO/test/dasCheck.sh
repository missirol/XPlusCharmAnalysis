for aaa in $(dasgoclient -query "file dataset=/MinBias_TuneCP5_13TeV-pythia8/RunIISummer19UL18SIM-106X_upgrade2018_realistic_v4-v1/SIM"); do
  if [ $(dasgoclient -query "site file=$aaa" | grep T2 | wc -l) -gt 0 ]; then
    echo $aaa
  fi
done
unset aaa
