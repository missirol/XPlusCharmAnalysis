#!/bin/bash

if [ ! -z ${XCANA_BASE} ]; then
  echo "environment already set: XCANA_BASE=${XCANA_BASE}"
  return
fi

export XCANA_BASE="${PWD}"

export PATH=${PATH}:${XCANA_BASE}

export PYTHONPATH="${PYTHONPATH}":"${PWD}"
export PYTHONPATH="${PYTHONPATH}":"${PWD}"/common
export PYTHONDONTWRITEBYTECODE=1
