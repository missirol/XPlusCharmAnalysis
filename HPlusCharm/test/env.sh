#!/bin/bash

if [ ! -z ${HPCA_BASE} ]; then
  echo "environment already set: HPCA_BASE=${HPCA_BASE}"
  return
fi

export HPCA_BASE="${PWD}"

export PATH=${PATH}:${HPCA_BASE}

export PYTHONPATH="${PYTHONPATH}":"${PWD}"
export PYTHONPATH="${PYTHONPATH}":"${PWD}"/common
export PYTHONDONTWRITEBYTECODE=1
