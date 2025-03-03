#!/usr/bin/env bash
set -euo pipefail

pushd _build
ctest -T Test -R '.*' --verbose -O CTestConsole.log
popd
