#!/bin/bash

# Copyright (C) 2024 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file
# as well as the communication of its contents to others without
# express authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the
# event of the grant of a patent, utility model or design.

# Script to automatically setup all needed docker remotes

set -Eeo pipefail

echo "[INFO] This script will setup docker logins."

SCRIPTDIR=$(dirname "$0")
pushd "${SCRIPTDIR}" > /dev/null
GIT_ROOT_DIR=$(git rev-parse --show-toplevel)
popd > /dev/null


if [ -z $LOGIN_USER ]; then
    LOGIN_USER=$(whoami)
    # sometimes whoami will also deliver domain extension like de\user...we need it without
    LOGIN_USER="${LOGIN_USER#*\\}"
    # sometimes whoami will also deliver "@bosch.com" extension like user@bosch.com...we need it without
    LOGIN_USER="${LOGIN_USER%@*}"
    # For people working outside Germany, some has username: EMEA+<user_name>
    # TODO: to_lower might be further needed
    LOGIN_USER="${LOGIN_USER#*\+}"
fi

# project config file containing docker remotes of the project (one remote per line)
DOCKER_REMOTES_CONFIG=$SCRIPTDIR/config/docker-remotes.txt

# Declare an array to hold the remotes
docker_remotes=()
# Read lines from the file and populate the array
while IFS= read -r line; do
    docker_remotes+=("$line")
done < $DOCKER_REMOTES_CONFIG

regex_bcn='rb-artifactory.bosch.com'
regex_bdc='artifactory.boschdevcloud.com'
regex_bdc2='artifactory-02.boschdevcloud.com'
regex2_bcr='registry.bosch.cloud'
regex_other='.*'
bcn_remotes=()
bdc_remotes=()
bdc2_remotes=()
other_remotes=()

for remote in "${docker_remotes[@]}"; do
    if [[ $remote =~ $regex_bcn ]]; then
        bcn_remotes+=("$remote")
    elif [[ $remote =~ $regex_bdc ]]; then
        bdc_remotes+=("$remote")
    elif [[ $remote =~ $regex_bdc2 ]]; then
        bdc2_remotes+=("$remote")
    elif [[ $remote =~ $regex2_bcr ]]; then
        dtr_remotes+=("$remote")
    elif [[ $remote =~ $regex_other ]]; then
        other_remotes+=("$remote")
    else
        echo "[ERROR] failed to get remote name from conan remote list output: '$remote'"
        exit 1
    fi
done

function docker_login(){
    remotes=("$@")
    for remote in "${remotes[@]}";  do
        echo "[INFO] Docker login for '$remote'"
        if [ -z "$LOGIN_TOKEN" ]; then
            docker login -u "$LOGIN_USER" "$remote"
        else
            echo "[INFO] Login with '$LOGIN_USER' for '$remote'."
            set +e
            echo "$LOGIN_TOKEN" | docker login -u "$LOGIN_USER" --password-stdin "$remote"
            if [ $? -ne 0 ]; then
                echo "[WARNING] Login failed for '$LOGIN_USER'. Retrying with '$LOGIN_USER@bosch.com' for '$remote'"
                echo "$LOGIN_TOKEN" | docker login -u "$LOGIN_USER@bosch.com" --password-stdin "$remote"
                if [ $? -ne 0 ]; then
                    echo "[ERROR] Login failed with '$LOGIN_USER@bosch.com' for '$remote'."
                    exit 1
                else
                    echo "[INFO] Login successful with '$LOGIN_USER@bosch.com' for '$remote'."
                fi
                set -e
            else
                echo "[INFO] Login successful with '$LOGIN_USER' for '$remote'."
            fi
        fi
    done
}

### BCN remotes Login ###
if [ ${#bcn_remotes[@]} -ne 0 ]; then
    echo
    echo "[INFO] processing BCN remotes"
    LOGIN_TOKEN=""
    if [ ! -z "${ARTIFACTORY_BCN_TOKEN}" ]; then
        LOGIN_TOKEN="${ARTIFACTORY_BCN_TOKEN}"
    elif [ ! -z "${ARTIFACTORY_TOKEN}" ]; then
        LOGIN_TOKEN="${ARTIFACTORY_TOKEN}"
    elif [ ! -z "${DOCKER_TOKEN}" ]; then
        LOGIN_TOKEN="$DOCKER_TOKEN"
    else
        echo "[INFO] Hint: Provide the Artifactory token as environment Variable 'ARTIFACTORY_BCN_TOKEN' to avoid the input on stdin"
        echo "Please enter the token for rb-artifactory.bosch.com"
        read LOGIN_TOKEN
    fi
    docker_login "${bcn_remotes[@]}"
fi

### BDC remotes Login ###
if [ ${#bdc_remotes[@]} -ne 0 ]; then
    echo
    echo "[INFO] processing BDC remotes"
    LOGIN_TOKEN=""
    if [ ! -z "${ARTIFACTORY_BDC_TOKEN}" ]; then
        LOGIN_TOKEN="${ARTIFACTORY_BDC_TOKEN}"
    elif [ ! -z "${ARTIFACTORY_TOKEN}" ]; then
        LOGIN_TOKEN="${ARTIFACTORY_TOKEN}"
    elif [ ! -z "${DOCKER_TOKEN}" ]; then
        LOGIN_TOKEN="$DOCKER_TOKEN"
    else
        echo "[INFO] Hint: Provide the Artifactory token as environment Variable 'ARTIFACTORY_BDC_TOKEN' to avoid the input on stdin"
        echo "Please enter the token for artifactory.boschdevcloud.com"
        read LOGIN_TOKEN
    fi
    docker_login "${bdc_remotes[@]}"
fi

### BDC-02 remotes Login ###
if [ ${#bdc2_remotes[@]} -ne 0 ]; then
    echo
    echo "[INFO] processing BDC-02 remotes"
    LOGIN_TOKEN=""
    if [ ! -z "${ARTIFACTORY02_BDC_TOKEN}" ]; then
        LOGIN_TOKEN="${ARTIFACTORY02_BDC_TOKEN}"
    elif [ ! -z "${ARTIFACTORY_BDC_TOKEN}" ]; then
        LOGIN_TOKEN="${ARTIFACTORY_BDC_TOKEN}"
    elif [ ! -z "${ARTIFACTORY_TOKEN}" ]; then
        LOGIN_TOKEN="${ARTIFACTORY_TOKEN}"
    elif [ ! -z "${DOCKER_TOKEN}" ]; then
        LOGIN_TOKEN="$DOCKER_TOKEN"
    else
        echo "[INFO] Hint: Provide the Artifactory token as environment Variable 'ARTIFACTORY02_BDC_TOKEN' to avoid the input on stdin"
        echo "Please enter the token for artifactory-02.boschdevcloud.com"
        read LOGIN_TOKEN
    fi
    docker_login "${bdc2_remotes[@]}"
fi

### BCR remotes Login ###
if [ ${#dtr_remotes[@]} -ne 0 ]; then
    echo
    echo "[INFO] processing BCR remotes"
    LOGIN_TOKEN=""
    if [ ! -z "${BCR_TOKEN}" ]; then
        LOGIN_TOKEN="${BCR_TOKEN}"
    elif [ ! -z "${DOCKER_TOKEN}" ]; then
        LOGIN_TOKEN="$DOCKER_TOKEN"
    else
        echo "[INFO] Hint: Provide the BCR token as environment Variable 'BCR_TOKEN' to avoid the input on stdin"
        echo "Please enter the token for registry.bosch.cloud"
        read LOGIN_TOKEN
    fi
    docker_login "${dtr_remotes[@]}"
fi

### Other remotes Login ###
if [ ${#other_remotes[@]} -ne 0 ]; then
    echo
    echo "[INFO] processing remotes: ${other_remotes[@]}"
    LOGIN_TOKEN=""
    if [ ! -z "${DOCKER_TOKEN}" ]; then
        LOGIN_TOKEN="$DOCKER_TOKEN"
    else
        echo "[INFO] Hint: Provide the docker login token as environment Variable 'DOCKER_TOKEN' to avoid the input on stdin"
    fi
    docker_login "${{other_remotes[@]}"
fi

# Finished with docker login
echo "[INFO] Docker Login done successfully"
