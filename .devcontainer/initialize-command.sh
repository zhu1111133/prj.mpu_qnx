#!/bin/bash

# Copyright (C) 2024 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file
# as well as the communication of its contents to others without
# express authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the
# event of the grant of a patent, utility model or design.

set -Eeuo pipefail

SCRIPTDIR=$(dirname "$0")
REPO_URL=$(git config --get remote.origin.url)
REPO_NAME=$(basename -s .git "$REPO_URL")
REPO_PROJECT=$(echo "$REPO_URL" | awk -F'/' '{print $(NF-1)}')
REPO_PROJECT=$(echo "$REPO_PROJECT" | awk '{print tolower($0)}')

ENV_FILE_PATH="${SCRIPTDIR}/../.env"
touch "$ENV_FILE_PATH"

# make sure folders mounted by docker exist
# when created by docker they will owned by root and not the current user
mkdir -p ~/.ssh
mkdir -p ~/.gnupg
mkdir -p ~/.vscode-server
mkdir -p ~/.$REPO_PROJECT/ccache
mkdir -p ~/.$REPO_PROJECT/commandhistory.d
mkdir -p ~/.$REPO_PROJECT/pre-commit-cache

mkdir -p ~/.$REPO_PROJECT/commandhistory.d/$REPO_NAME
mkdir -p ${CONAN_USER_HOME:-/home/${USER}}/.conan
mkdir -p ${CONAN_HOME:-/home/${USER}/.conan2}
mkdir -p ${CONAN_USER_HOME:-/home/${USER}}/.conan_debugging
touch ~/.$REPO_PROJECT/zsh-history
touch ~/.bashrc
touch ~/.bashrc_aliases
touch ~/.gitconfig
touch ~/.netrc

chmod 600 ~/.netrc
chmod 600 ~/.bashrc
chmod 600 ~/.bashrc_aliases

## Get the docker image version from containers.yml
DOCKER_BASE_IMAGE=$(echo $(cat .pipelines/vars/containers.yml) | grep -oP '(?<=name: buildContainer value: ")[^"]+')

## Update configuration file
cat <<EOT >"$ENV_FILE_PATH"
CONTAINER_USER=$(whoami)
CONTAINER_UID=$(id -u)
CONTAINER_GID=$(id -g)
REPO_NAME=$REPO_NAME
DOCKER_BASE_IMAGE=$DOCKER_BASE_IMAGE
EOT
