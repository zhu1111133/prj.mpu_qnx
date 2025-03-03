#!/usr/bin/env bash
set -euxo pipefail

rm -rf _sca

ara-dev setup --variant prp_class1_qnx_qemu_x86
ara-dev build-software-binaries --install
echo '' >>activate.sh
echo 'export PATH=/cov-analysis-linux64-2023.3.0/bin:"$PATH"' >> activate.sh

if [ $# -eq 0 ]; then
  ara-dev sca run
else
  VAR=$1
  if [ "${VAR}" = "astree" ]; then
    ara-dev sca run --skip-coverity
  elif [ "${VAR}" = "coverity" ]; then
    ara-dev sca run --skip-astree
  else
    echo "Unsupported analysis type: $VAR"
  fi # VAR
fi # $# -eq 0
