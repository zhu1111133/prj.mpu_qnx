#!/usr/bin/env bash
source activate.sh

set -euxo pipefail

cd _ut
set +u
if [ $# -gt 0 ]; then
    python3 ut_run.py --wait 1
else
    python3 ut_run.py
fi
set -u
