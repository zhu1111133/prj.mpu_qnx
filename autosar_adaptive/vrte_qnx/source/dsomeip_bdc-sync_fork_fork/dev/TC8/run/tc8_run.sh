#!/usr/bin/env bash

set -euxo pipefail
set +u

if [ $# -gt 0 ]; then
    python3 ./tests/TC8/scripts/TC8_run.py --launcher "$1"
else
    python3 ./tests/TC8/scripts/TC8_run.py
fi

set -u