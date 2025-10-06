#!/bin/bash
# Copyright (C) 2023 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file as well
# as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant of
# a patent, utility model or design.

set -Eeuo pipefail

SCRIPTDIR=$(dirname "$0")

echo "[INFO] Setup Credentials"

cat <<EOL > "${HOME}/.netrc"
machine github.boschdevcloud.com
login ${LOGIN_USER}
password ${GITHUB_TOKEN}
machine artifactory-02.boschdevcloud.com
login ${LOGIN_USER}@bosch.com
password ${ARTIFACTORY02_BDC_TOKEN}
EOL

# Some tools complain about too open permissions
chmod 600 "${HOME}/.netrc"

echo "[INFO] Success :)"
