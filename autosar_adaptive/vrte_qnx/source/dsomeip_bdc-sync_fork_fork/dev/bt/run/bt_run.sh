#!/usr/bin/env bash

source activate.sh

set -euxo pipefail

set +u

if [ $# -gt 0 ]; then
    python3 ./tests/COMMON_BT/scripts/bt_run.py --launcher "$1"
else
    python3 ./tests/COMMON_BT/scripts/bt_run.py
fi

set -u
