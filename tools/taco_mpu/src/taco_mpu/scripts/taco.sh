#!/bin/bash
# Copyright (C) 2025 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file as well
# as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant of
# a patent, utility model or design.

## ----------------------------------------------------------------------------
## Wrapper script for taco CLI including installation in a Python virtual environment
##
## Usage: taco.sh $CLI_ARGS
## ----------------------------------------------------------------------------
set -euo pipefail

REPO_ROOT="$(git rev-parse --show-toplevel)"

function install_cli() {
    echo "Installing taco..."
    uv pip install --no-deps --no-build-isolation --offline \
        --editable "$REPO_ROOT/tools/taco_mpu"
}

install_cli
taco "$@"
