#!/usr/bin/env bash

set -euxo pipefail
set +u

if [ $# -gt 0 ]; then
    python3 ./tests/RTs/scripts/rt_run.py --launcher "$1"
else
    python3 ./tests/RTs/scripts/rt_run.py
fi

set -u