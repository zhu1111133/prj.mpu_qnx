#!/bin/bash

# Copyright (C) 2023 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file as well
# as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant of
# a patent, utility model or design.

set -Eeuo pipefail

SCRIPTDIR=$(dirname "$0")

USER_ID="${USER_ID:-$(id -u)}"
USER_NAME="${USER_NAME:-user}"
GROUP_ID="${GROUP_ID:-$(id -g)}"
GROUP_NAME="${GROUP_NAME:-${USER_NAME}}"

# Check if ~/.local exists, create if it doesn't
if [ ! -d ~/.local/ ]; then
    mkdir ~/.local/
fi
rm -rf ~/.local/build-python3-env
ln -sf /build-python3-env ~/.local/
ln -sf ~/mnt/ws/chipcode/j6e_sdk_qnx/build_tools/Compiler/qnx800 ~/qnx800


