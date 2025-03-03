#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="BtOpenFileStorage"
TEST_NAME_LC="btopenfilestorage"

# ====================
# Include the common functions
TEST_COMMON="./test_common.sh.inc"
if test -f ${TEST_COMMON} ; then
    . "${TEST_COMMON}"
else
    echo "The file ${TEST_COMMON} is missing - tests can not be executed"

    {
        echo "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
        echo "<testsuites>"
        echo "    <testsuite name=\"${TEST_NAME}\" failures=\"1\" tests=\"1\" timestamp=\"$(date '+%Y-%M-%dT%H:%M:%S')\">"
        echo "        <testcase name=\"Test_Execution\" classname=\"${TEST_NAME}\">"
        echo "            <failure message=\"Environment problem: ${TEST_COMMON} is missing\" type=\"failure\"/>"
        echo "        </testcase>"
        echo "    </testsuite>"
        echo "</testsuites>"
    } > "./${TEST_NAME}.xml"

    exit 1
fi

# ====================
# Infrastructure setup

JUNIT_REPORT_FILE="${JUNIT_PATH}/${TEST_NAME}.xml"
LOG_STDERR_FILE="${LOG_PATH}/${TEST_NAME}_stderr.log"
LOG_STDOUT_FILE="${LOG_PATH}/${TEST_NAME}_stdout.log"

# Remove possibly existing JUNIT and log files
rm -f ${JUNIT_REPORT_FILE} ${LOG_STDERR_FILE} ${LOG_STDOUT_FILE}

# ====================
# Test setup
export LD_LIBRARY_PATH="${LD_LIBRARY_PATH}:/opt/vrte/lib"
export PROCESSIDENTIFIER="${TEST_NAME}"
export ECUCFG_ENV_VAR_ROOTFOLDER="/opt/vrte/apps/${TEST_NAME}/etc/ecu-cfg"
export EXECUTABLE_VERSION="1.0.0-0"

# ====================
# Test execution

MANIFEST_CONFIG_PATH="gen/str_${TEST_NAME_LC}__SWCL_1_flatcfg.bin"

# =====================
# Run scenarios 1 to 3
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileStorage.*" "S1_to_S3"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 4
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileStorageIsolated.InstallFileStorage1" "S4_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileStorageIsolated.*S4_*" "S4"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 5
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileStorageIsolated.InstallFileStorage1" "S5_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileStorageIsolated.*S5_*" "S5"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}
