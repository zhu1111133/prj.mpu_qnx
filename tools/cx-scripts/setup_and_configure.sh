#!/usr/bin/env bash
# Copyright (C) 2024 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file
# as well as the communication of its contents to others without
# express authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the
# event of the grant of a patent, utility model or design.

SOURCE_FOLDER=$1
VARIANT=$2
CONFIGURE_PRESET=$3

if [[ -z "$SOURCE_FOLDER" || -z VARIANT || -z "$CONFIGURE_PRESET" ]] ; then
    echo "Missing one or more required Arguments:\n  'SOURCE_FOLDER' and 'VARIANT' and 'CONFIGURE_PRESET'"
    exit 1
fi

SCRIPTDIR=$(dirname "$0")


pushd $SCRIPTDIR > /dev/null
GIT_ROOT_DIR=$(git rev-parse --show-toplevel)
popd > /dev/null
echo "Found repository root directory '$GIT_ROOT_DIR'"

# Enable errorlevel '$?' to represent the errorlevel of the actual command (e.g. when using tee)
set -eo pipefail

pushd $GIT_ROOT_DIR/$SOURCE_FOLDER > /dev/null

LOG_FOLDER="build/$VARIANT/logs"
mkdir -p "${LOG_FOLDER}"

LOGFILE="${LOG_FOLDER}/configure.log"
echo "[Info] running cmake configure"
( (cmake --preset=$CONFIGURE_PRESET -DVARIANT=$VARIANT --profiling-format=google-trace --profiling-output=build/$VARIANT/cmake_config_trace.json || { echo "[ERROR] Failed running cmake configure (errorlevel $?)"; exit 1; } ) | tee "$LOGFILE" ) || exit 1

( echo "[Info] Setup Environment Successful :)" | tee -a "$LOGFILE" )

popd > /dev/null
