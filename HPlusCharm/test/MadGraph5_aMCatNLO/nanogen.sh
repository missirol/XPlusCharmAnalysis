#!/bin/bash

cmsDriver.py step1 --filein file:${1} \
 --conditions auto:mc \
 --fileout file:nanogen.root --mc --eventcontent NANOAODGEN --datatier NANOAODSIM \
 --step NANOGEN --python_filename NANOGEN_cfg.py \
 --no_exec --customise Configuration/DataProcessing/Utils.addMonitoring -n 100
sed -i 's|customizeNanoGENFromMini|customizeNanoGEN|g' NANOGEN_cfg.py
