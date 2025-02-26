#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="persistency_multiple_open_CT"
TEST_EXECUTABLE="./persistency_multiple_open_CT"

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

JUNIT_REPORT_FILE="${JUNIT_PATH}${TEST_NAME}.xml"
LOG_STDERR_FILE="${LOG_PATH}${TEST_NAME}_stderr.log"
LOG_STDOUT_FILE="${LOG_PATH}${TEST_NAME}_stdout.log"

# Remove possibly existing JUNIT and log files
rm -f ${JUNIT_REPORT_FILE} ${LOG_STDERR_FILE} ${LOG_STDOUT_FILE}

# ====================
# Test setup
export LD_LIBRARY_PATH="${LD_LIBRARY_PATH}:/opt/vrte/lib"

export PROCESSIDENTIFIER="persistency_multiple_open"
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/apps/${PROCESSIDENTIFIER}/etc/ecu-cfg
export EXECUTABLE_VERSION="1.0.0-0"

# ====================
# Test execution

# copy the ecucfg data file to default path
if copyConfigToDefaultPath gen/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin; then

    # DeleteVersionInfo
    rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}/storages.csv"

    # Create the initial FS content
    FS_DIR="/opt/vrte/apps/speed_measurement/var/initial"
    mkdir -p ${FS_DIR}
    echo "default content of initial file" > "${FS_DIR}/file_01"


    ${TEST_EXECUTABLE} --gtest_output="xml:${JUNIT_REPORT_FILE}" $* > ${LOG_STDOUT_FILE} 2> ${LOG_STDERR_FILE}

    checkExecutionResult ${JUNIT_REPORT_FILE} ${TEST_EXECUTABLE} ${TEST_NAME} ${LOG_STDOUT_FILE} ${LOG_STDERR_FILE}


    ## Test - cleanup after running
    # DeleteVersionInfo
    rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}/storages.csv"
fi
