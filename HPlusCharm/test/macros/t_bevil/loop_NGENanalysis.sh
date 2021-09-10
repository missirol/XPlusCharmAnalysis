#!/bin/bash

cond1=10
cond2=100
cond3=1000
FS=output_HPlusCharm_4FS_NoGenCuts_HToGG_M125_TuneCP5_13TeV_amcatnlo_pythia8

mkdir txt

i=1 
JOB=job_000$i

echo $JOB
./NGENanalysis -p 0 -r 0 -i /pnfs/psi.ch/cms/trivcat/store/user/bevila_t/test2/phys/xpluscharm/prod/210903/$FS/$JOB/NANOGEN.root

i=2
while [ $i -le 500 ]
do
	if   [ $i -lt $cond1 ] ;   then 	
		JOB=job_000$i
    	elif [ $i -lt $cond2 ] ;  then
		JOB=job_00$i
	elif [ $i -lt $cond3 ]; then
		JOB=job_0$i
	else
		JOB=job_1000
	fi
	
	echo $JOB

	./NGENanalysis -p 0 -r 1 -i /pnfs/psi.ch/cms/trivcat/store/user/bevila_t/test2/phys/xpluscharm/prod/210903/$FS/$JOB/NANOGEN.root
	i=$[$i+1]
done

