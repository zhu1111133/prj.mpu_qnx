#! /bin/bash

# Copyright (C) 2023 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file as well
# as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant of
# a patent, utility model or design.

set -Eeuo pipefail

SCRIPTDIR=$(dirname "$0")
pushd "${SCRIPTDIR}" > /dev/null
GIT_ROOT_DIR=$(git rev-parse --show-toplevel)
popd > /dev/null

# Detect conan version
conan_version=$(conan --version | awk '{print $3}')
conan_major_version=$(echo "$conan_version" | cut -d'.' -f1)

if [ "$conan_major_version" -eq 1 ]; then
    echo "[INFO] Detected conan version 1 ($conan_version)"
elif [ "$conan_major_version" -eq 2 ]; then
    echo "[INFO] Detected conan version 2 ($conan_version)"
else
    echo "[ERROR] Unsupported major version: $conan_major_version"
    exit 1
fi

CONAN_CONF_FILE="${GIT_ROOT_DIR}/conanconf_version.txt"
# project config file containing conan config url of the project
CONAN_CONF_URL_CONFIG=$SCRIPTDIR/config/conan-config-url.txt

CONAN_CONF_URL=$(cat "$CONAN_CONF_URL_CONFIG")

if [[ ! -e "${CONAN_CONF_FILE}" ]]; then
    echo "[WARN] No conanconf_version.txt found, skipping installation if conan configuration"
    exit 0
fi

CONAN_CONF_VERSION=$(cat "${CONAN_CONF_FILE}")
CONAN_CONF_INSTALL_ARGS="-b ${CONAN_CONF_VERSION}"


if [ "$conan_major_version" -eq 1 ]; then
    CURRENT_VERSION_FILE="${CONAN_USER_HOME}/.conan/mpc4_config_version.txt"
elif [ "$conan_major_version" -eq 2 ]; then
    CURRENT_VERSION_FILE="${CONAN_HOME}/mpc4_config_version.txt"
fi

if [[ -e "${CURRENT_VERSION_FILE}" ]]; then
    CURRENT_VERSION=$(cat ${CURRENT_VERSION_FILE})
else
    CURRENT_VERSION=""
fi

if [[ "${CONAN_CONF_VERSION}" == "${CURRENT_VERSION}" ]]; then
    echo "[INFO] Conan configuration is up to date"
    exit 0
fi

echo "[INFO] Installing conan configuration version ${CONAN_CONF_VERSION} from ${CONAN_CONF_URL}"

conan config install "${CONAN_CONF_URL}" --type git --args "${CONAN_CONF_INSTALL_ARGS}"
touch "${CURRENT_VERSION_FILE}"
echo "${CONAN_CONF_VERSION}" > "${CURRENT_VERSION_FILE}"

echo "[INFO] Update of conan configuration done"