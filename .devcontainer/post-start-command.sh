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
ln -sf /root/.local/build-python3-env ~/.local/

# Activate Coco QLS license (this step must be with user permission, not root user)
$Coco_ROOT/license-service/qtlicd --register
$Coco_ROOT/bin/cocolic --set-license-provider=QLS
$Coco_ROOT/license-service/qtlicensetool --accept-terms-and-conditions
$Coco_ROOT/license-service/qtlicensetool --set-server-address $Coco_LICENSE_SERVER_ONPREM
LICENSE_OUTPUT=$($Coco_ROOT/bin/cocolic --check)
echo "$LICENSE_OUTPUT"
if echo "$LICENSE_OUTPUT" | grep -q "License: Full Commercial"; then
    echo "[INFO] Coco license successfully activated: Full Commercial"
else
    echo "[WARNING] Coco license check did not return 'Full Commercial'"
fi

# Setup pre-commit hooks
pre-commit install
pre-commit install --hook-type commit-msg

# Install repository based python packages
uv pip install --no-deps --no-build-isolation --offline \
    --editable "./tools/taco_mpu"

# Activate python environment for build and do conan login
source /root/.local/build-python3-env/bin/activate

# replace '~' by $HOME in CONAN_USER_HOME and CONAN_HOME
CONAN_USER_HOME="${CONAN_USER_HOME/#\~/$HOME}"
CONAN_HOME="${CONAN_HOME/#\~/$HOME}"

${SCRIPTDIR}/setup_conan.sh
