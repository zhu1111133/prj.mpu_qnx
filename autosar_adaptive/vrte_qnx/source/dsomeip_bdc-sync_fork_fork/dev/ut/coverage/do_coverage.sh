#!/usr/bin/env bash
set -euxo pipefail

cp _ut/UTReports/MON.txt .
rm -rf _quality
mkdir _quality
set +u
. activate.sh
set -u
python3  ${CODECOVERAGE_PATH}/do_ctc_coverage.py -l "*/utests/*;*/ut/*"
python3  ${CODECOVERAGE_PATH}/list_uncovered_data.py
