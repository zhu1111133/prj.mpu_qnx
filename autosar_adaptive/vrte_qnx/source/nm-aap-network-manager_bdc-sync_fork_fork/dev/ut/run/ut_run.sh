#!/usr/bin/env bash
set -euxo pipefail

python3 _ut/ut_run.py -s _ut/variant-store.tar.gz
