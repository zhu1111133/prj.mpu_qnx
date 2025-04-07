#!/bin/bash

# Copyright (C) 2023 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file as well
# as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant of
# a patent, utility model or design.

set -Eeuo pipefail

SCRIPTDIR=$(dirname "$0")

echo "[INFO] Display variables:"
echo "DISPLAY $DISPLAY"
echo "WSL_IF_IP $WSL_IF_IP"
# WORKAROUND for DISPLAY=1 start: in the docker even if host has different settings
# https://github.com/microsoft/vscode-remote-release/issues/7565
if [ $DISPLAY = "1" ] && [ ! -z $WSL_IF_IP ]; then
    export DISPLAY=$WSL_IF_IP:0
    echo "[INFO] Exporting new DISPLAY $DISPLAY to .bashrc";
    echo "export DISPLAY=$WSL_IF_IP:0" >> ~/.bashrc;
fi
if [ $DISPLAY = "1" ]; then
    echo "[INFO] DISPLAY was 1, exporting DISPLAY=:102 to .bashrc";
    echo "export DISPLAY=:102" >> ~/.bashrc;
fi
# WORKAROUND for DISPLAY=1 end

# echo "[INFO] Starting a new xpra server"
# xpra start :102

# Setup pre-commit hooks
pre-commit install
pre-commit install --hook-type commit-msg

${SCRIPTDIR}/setup_conan.sh
