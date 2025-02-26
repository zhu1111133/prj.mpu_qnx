#!/usr/bin/env bash
set -euxo pipefail

python3 _bt/bt_run.py -s _bt/variant-store.tar.gz
