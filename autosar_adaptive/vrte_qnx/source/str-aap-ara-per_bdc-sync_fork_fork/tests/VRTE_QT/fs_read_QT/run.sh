#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="fs_read_QT"
TEST_EXECUTABLE="./fs_read_QT"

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
export PROCESSIDENTIFIER="persistency_demo"
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/apps/${PROCESSIDENTIFIER}/etc/ecu-cfg
export EXECUTABLE_VERSION="1.0.0-0"

# ====================
# Test execution

# copy the ecucfg data file to default path
if copyConfigToDefaultPath gen/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    # cleanup the persistency element
    rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs1
    # DeleteVersionInfo
    rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}/storages.csv"

    # Create the initial FS content
    FS_DIR="/opt/vrte/share/demo/str-aap-ara-per/initFiles"
    mkdir -p ${FS_DIR}
    echo "Installed content for initial content File 1" > "${FS_DIR}/file1"
    echo "Installed content for initial content File 2" > "${FS_DIR}/file2"
    echo "Installed content for initial content File 3" > "${FS_DIR}/file3"

    ## Test execution
    ${TEST_EXECUTABLE} --gtest_output="xml:${JUNIT_REPORT_FILE}" $* > ${LOG_STDOUT_FILE} 2> ${LOG_STDERR_FILE}

    checkExecutionResult ${JUNIT_REPORT_FILE} ${TEST_EXECUTABLE} ${TEST_NAME} ${LOG_STDOUT_FILE} ${LOG_STDERR_FILE}

    ## Test - cleanup after running
    # cleanup the persistency element
    rm -rf "/opt/vrte/share/demo/str-aap-ara-per/update-install/fs1"

    # Delete backup date & storage info
    rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}"
    rm -rf "/opt/vrte/str-aap-ara-per/var/backup/${PROCESSIDENTIFIER}"
fi
