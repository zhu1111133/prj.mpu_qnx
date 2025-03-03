#!/usr/bin/env bash
set -euxo pipefail

python3 _ct/ct_run.py -s _ct/variant-store.tar.gz
