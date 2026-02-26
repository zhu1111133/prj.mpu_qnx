#!/usr/bin/env bash
# Copyright (C) 2025 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file as well
# as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant of
# a patent, utility model or design.

# Copyright (C) 2024 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file
# as well as the communication of its contents to others without
# express authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the
# event of the grant of a patent, utility model or design.

SOURCE_FOLDER=$1
VARIANT=$2
CONFIGURE_PRESET=$3
REPO_NAME=$(basename -s .git `git config --get remote.origin.url`)

if [[ -z "$SOURCE_FOLDER" || -z "$CONFIGURE_PRESET" || -z "$VARIANT" ]] ; then
    echo "Missing one or more required Arguments:\n  'SOURCE_FOLDER' and 'VARIANT' and 'CONFIGURE_PRESET'"
    exit 1
fi

SCRIPTDIR=$(dirname "$0")

pushd $SCRIPTDIR > /dev/null
GIT_ROOT_DIR=$(git rev-parse --show-toplevel)
popd > /dev/null
echo "Found repository root directory '$GIT_ROOT_DIR'"

# Enable errorlevel '$?'' to represent the errorlevel of the actual command (e.g. when using tee)
set -eo pipefail

pushd $GIT_ROOT_DIR/$SOURCE_FOLDER > /dev/null

BUILD_DIR="build/$VARIANT"
if [ ! -d "${BUILD_DIR}" ]; then
    echo "Build directory ${BUILD_DIR} missing, was cmake configure executed?"
    exit 2
fi

LOG_FOLDER="build/$VARIANT/logs"
mkdir -p "${LOG_FOLDER}"

LOGFILE="${LOG_FOLDER}/build.log"
echo "[Info] Running cmake build"

# Determine if this is a unit test variant
if [[ "$CONFIGURE_PRESET" == ut_* || "$CONFIGURE_PRESET" == coco_* ]]; then
    echo "[Info] Detected unit-test-related preset: $CONFIGURE_PRESET"
    echo "[Info] Building target: mpc4_mcu_app_all_unit_tests"
    ( (cmake --build --preset=$CONFIGURE_PRESET --target mpc4_mcu_app_all_unit_tests \
        || { echo "[ERROR] Failed running cmake build for unit tests (errorlevel $?)"; exit 1; } ) \
     | tee "$LOGFILE" ) || exit 1
else
    echo "[Info] Building default target"
    ( (cmake --build --preset=$CONFIGURE_PRESET \
        || { echo "[ERROR] Failed running cmake build (errorlevel $?)"; exit 1; } ) \
     | tee "$LOGFILE" ) || exit 1
fi


BUILD_BIN_DIR="$BUILD_DIR/bin"

if [ -d "${BUILD_BIN_DIR}" ]; then
    # After building CMAKE, some variants do not include map file in /bin folder.
    # Search for .map files in the build/$CONFIGURE_PRESET/bin, and copy them to bin folder if found elsewhere
    map_files=$(find "$BUILD_BIN_DIR" -type f -name "*.map")

    if [ -n "$map_files" ]; then
      echo ".map files found in bin folder:"
      echo "$map_files"
    else
      echo "Searching for .map file outside '$BUILD_BIN_DIR'"
      find "$BUILD_DIR" -name "*.map" -type f -exec cp {} "$BUILD_BIN_DIR" \;
    fi
fi
( echo "[Info] Success :)" | tee -a "$LOGFILE" )

popd > /dev/null
