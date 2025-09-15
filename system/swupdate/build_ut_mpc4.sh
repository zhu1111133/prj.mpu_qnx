#!/bin/bash

# build.sh - set / build / run UT for OTA related Function Manager
# Ver: 0.1
# XBE3SZH

# ------------------ get current path
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# ------------------ set OTA UT dummy path
OTA_UT_DATA_DIR="$SCRIPT_DIR/test_mpc4/SWUP_UT/dummy"
# path check
if [ ! -d "$OTA_UT_DATA_DIR" ]; then
    echo "Err: Path not exist: $OTA_UT_DATA_DIR"
    exit 1
fi

# ------------------ set lib path
PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/../../" && pwd)"
OTA_UT_LIB_DIR="$PROJECT_DIR/autosar_adaptive/vrte_linux/prebuilds/x86_64/sdk/lib"

# ------------------ set UT package path
echo "Prepare UT package and db data Start"
OTA_UT_SOURCE_FILE="$OTA_UT_DATA_DIR/update.zip"
OTA_UT_DEST_FILE="$OTA_UT_DATA_DIR/images/update.zip"

if [ -f "$OTA_UT_SOURCE_FILE" ]; then
    cp "$OTA_UT_SOURCE_FILE" "$OTA_UT_DEST_FILE"
    echo "Copy Done: $OTA_UT_SOURCE_FILE → $OTA_UT_DEST_FILE"
else
    echo "Copy Error Not Exist: $OTA_UT_SOURCE_FILE"
    exit 1
fi

# ------------------ set UT virtual db file to stroe flags
SOURCE_DB_FILE="$OTA_UT_DATA_DIR/ota.db.bak"
DEST_DB_FILE="$OTA_UT_DATA_DIR/ota.db"

if [ -f "$SOURCE_DB_FILE" ]; then
    cp "$SOURCE_DB_FILE" "$DEST_DB_FILE"
    echo "Copy Done: $SOURCE_DB_FILE → $DEST_DB_FILE"
else
    echo "Copy Error Not Exist: $SOURCE_DB_FILE"
    exit 1
fi
echo "Prepare UT package and db data End"

# ------------------ export environment
export OTA_UT_DATA_DIR
export DEST_DB_FILE ## export ota.db
export OTA_UT_DEST_FILE ## export update.zip
export LD_LIBRARY_PATH="$OTA_UT_LIB_DIR:$LD_LIBRARY_PATH" ##export .so


# set build path
BUILD_DIR="$SCRIPT_DIR/build"
#/home/xbe3szh/Desktop/test_mpc4/UT_SWupdate/build/SWUP_UT/otaclient/FunctionManager_UT
# set exe path
TEST_BINARY="$BUILD_DIR/test_mpc4/SWUP_UT/otaclient/FunctionManager_UT"

# create build folder
mkdir -p "$BUILD_DIR"

cd "$BUILD_DIR" || exit 1


# configue MARCO 
echo "-- Set ENABLE_NO_UPDATE_MODE"
#cmake -DENABLE_NO_UPDATE_MODE=ON "$SCRIPT_DIR" || {
cmake -DENABLE_NO_UPDATE_MODE=OFF "$SCRIPT_DIR" || {
    echo "Config MARCO CMAKE failed "
    exit 1
}

# check cmake file
#if [ ! -f "CMakeCache.txt" ]; then
echo "Config CMake to UT Mode..."
cmake -DMODE=UT .. || { echo "CMake configuration Err"; exit 1; }
#fi


# compile
echo "Compiling..."
make -j$(nproc) || { echo "Compile Error"; exit 1; }

# check UT exe
if [ ! -f "$TEST_BINARY" ]; then
    echo "Err, UT bin not exist: $TEST_BINARY"
    exit 1
fi

# run UT
echo "UT Running..."
"$TEST_BINARY"

