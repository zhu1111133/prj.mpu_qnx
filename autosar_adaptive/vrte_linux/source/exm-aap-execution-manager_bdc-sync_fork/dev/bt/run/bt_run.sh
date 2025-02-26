#!/usr/bin/env bash
set -euxo pipefail

#python3 -u bt_run.py
pytest -c pytest_bt.ini tests/VRTE_QT/pytest_with_fixtures/
