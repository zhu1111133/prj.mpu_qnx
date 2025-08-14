#!/bin/bash

# Copyright (C) 2024 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file
# as well as the communication of its contents to others without
# express authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the
# event of the grant of a patent, utility model or design.

set -Eeuo pipefail

SCRIPTDIR=$(dirname "$0")
# Update the conan configuration (if necessary)

echo "[INFO] Updating conan configs..."
${SCRIPTDIR}/update_conan_config.sh
echo "[INFO] Setting up conan remotes..."
${SCRIPTDIR}/setup_conan_remotes.py

echo "[INFO] Conan setup done"
echo "[INFO] Success :)"
