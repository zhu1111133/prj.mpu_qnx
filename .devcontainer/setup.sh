#!/bin/bash

# Copyright (C) 2024 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file
# as well as the communication of its contents to others without
# express authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the
# event of the grant of a patent, utility model or design.

set -Eeuo pipefail

SCRIPTDIR=$(dirname "$0")

echo "Install script for the linux-based environment."
echo "This script will setup docker and conan inside the container."
echo

# Check if environment variables for our docker workflow are set.
if [[ -z "${CONTAINER_USER}" || -z "${CONTAINER_UID}" || -z "${CONTAINER_GID}" ]]; then
    echo "[ERROR] Some environment variables are not set. Please add "
    echo "export CONTAINER_UID=\$(id -u) && export CONTAINER_GID=\$(id -g) && export CONTAINER_USER=\$(whoami)"
    echo "to your .bashrc"
    exit
fi

# Create mount paths to ensure that they are owned by the user and not root
echo "[INFO] Creating folders for persistent container data"
${SCRIPTDIR}/initialize-command.sh

# Docker login
${SCRIPTDIR}/setup_docker_remotes.sh

# Run docker for conan login
echo "[INFO] Starting the container for conan login..."
docker compose build --pull dev-env && docker compose run --rm dev-env ".devcontainer/post-start-command.sh && \$0"

echo "[INFO] Setup is done."
echo "[INFO] Success :)"
