#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="redundancy_recovery_QT"
TEST_NAME_LC="redundancy_recovery_qt"
TEST_EXECUTABLE="./redundancy_recovery_QT"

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
export PROCESSIDENTIFIER="${TEST_NAME}"
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/apps/${PROCESSIDENTIFIER}/etc/ecu-cfg
export EXECUTABLE_VERSION="1.0.0-0"

# ====================
# Test execution

# copy the ecucfg data file to default path
if copyConfigToDefaultPath gen/str_${TEST_NAME_LC}__SWCL_1_flatcfg.bin; then

    # goto the configured path and setup the initial db files
    TEST_DEPLOY_PATH="/opt/vrte/dynamic/${TEST_NAME}"
    rm -rf ${TEST_DEPLOY_PATH}
    mkdir -p ${TEST_DEPLOY_PATH}

    # DeleteVersionInfo
    rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}/storages.csv"


    # run the tests
    # Attention, the test binary is calling itself after preparatory steps have been done,
    # there it also sets the xml-output, so this is not to be done here!
    ${TEST_EXECUTABLE} -i 1
    ${TEST_EXECUTABLE} -i 2
    ${TEST_EXECUTABLE} -i 3.1
    ${TEST_EXECUTABLE} -i 3.2
    ${TEST_EXECUTABLE} -i 3.3
    ${TEST_EXECUTABLE} -i 3.4
    ${TEST_EXECUTABLE} -i 4.1
    ${TEST_EXECUTABLE} -i 4.2
    ${TEST_EXECUTABLE} -i 4.3
    ${TEST_EXECUTABLE} -i 4.4
    ${TEST_EXECUTABLE} -i 5.1
    ${TEST_EXECUTABLE} -i 5.2
    ${TEST_EXECUTABLE} -i 5.3
    ${TEST_EXECUTABLE} -i 5.4
    ${TEST_EXECUTABLE} -i 5.5
    ${TEST_EXECUTABLE} -i 5.6


    ## Test - cleanup after running
    # DeleteBackupData 
    rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}"
    rm -rf "/opt/vrte/str-aap-ara-per/var/backup/${PROCESSIDENTIFIER}"

    # Check if the test crashed (no junit-file created) and handle it
    # !!! No check as this is not easily possible with the given test-structure for this test!
    #checkExecutionResult ${JUNIT_REPORT_FILE} ${TEST_EXECUTABLE} ${TEST_NAME} ${LOG_STDOUT_FILE} ${LOG_STDERR_FILE}
    checkExecutionResult "/opt/vrte/_test_reports/RedundancyRecovery_QT_Iteration1_report.xml" ${TEST_EXECUTABLE} ${TEST_NAME} ${LOG_PATH}${TEST_NAME}1_stdout.log ${LOG_PATH}${TEST_NAME}1_stderr.log
    checkExecutionResult "/opt/vrte/_test_reports/RedundancyRecovery_QT_Iteration2_report.xml" ${TEST_EXECUTABLE} ${TEST_NAME} ${LOG_PATH}${TEST_NAME}2_stdout.log ${LOG_PATH}${TEST_NAME}2_stderr.log
    checkExecutionResult "/opt/vrte/_test_reports/RedundancyRecovery_QT_Iteration3.1_report.xml" ${TEST_EXECUTABLE} ${TEST_NAME} ${LOG_PATH}${TEST_NAME}3.1_stdout.log ${LOG_PATH}${TEST_NAME}3.1_stderr.log
    checkExecutionResult "/opt/vrte/_test_reports/RedundancyRecovery_QT_Iteration3.2_report.xml" ${TEST_EXECUTABLE} ${TEST_NAME} ${LOG_PATH}${TEST_NAME}3.2_stdout.log ${LOG_PATH}${TEST_NAME}3.2_stderr.log
    checkExecutionResult "/opt/vrte/_test_reports/RedundancyRecovery_QT_Iteration3.3_report.xml" ${TEST_EXECUTABLE} ${TEST_NAME} ${LOG_PATH}${TEST_NAME}3.3_stdout.log ${LOG_PATH}${TEST_NAME}3.3_stderr.log
    checkExecutionResult "/opt/vrte/_test_reports/RedundancyRecovery_QT_Iteration3.4_report.xml" ${TEST_EXECUTABLE} ${TEST_NAME} ${LOG_PATH}${TEST_NAME}3.4_stdout.log ${LOG_PATH}${TEST_NAME}3.4_stderr.log
    checkExecutionResult "/opt/vrte/_test_reports/RedundancyRecovery_QT_Iteration4.1_report.xml" ${TEST_EXECUTABLE} ${TEST_NAME} ${LOG_PATH}${TEST_NAME}4.1_stdout.log ${LOG_PATH}${TEST_NAME}4.1_stderr.log
    checkExecutionResult "/opt/vrte/_test_reports/RedundancyRecovery_QT_Iteration4.2_report.xml" ${TEST_EXECUTABLE} ${TEST_NAME} ${LOG_PATH}${TEST_NAME}4.2_stdout.log ${LOG_PATH}${TEST_NAME}4.2_stderr.log
    checkExecutionResult "/opt/vrte/_test_reports/RedundancyRecovery_QT_Iteration4.3_report.xml" ${TEST_EXECUTABLE} ${TEST_NAME} ${LOG_PATH}${TEST_NAME}4.3_stdout.log ${LOG_PATH}${TEST_NAME}4.3_stderr.log
    checkExecutionResult "/opt/vrte/_test_reports/RedundancyRecovery_QT_Iteration4.4_report.xml" ${TEST_EXECUTABLE} ${TEST_NAME} ${LOG_PATH}${TEST_NAME}4.4_stdout.log ${LOG_PATH}${TEST_NAME}4.4_stderr.log
    checkExecutionResult "/opt/vrte/_test_reports/RedundancyRecovery_QT_Iteration5.1_report.xml" ${TEST_EXECUTABLE} ${TEST_NAME} ${LOG_PATH}${TEST_NAME}5.1_stdout.log ${LOG_PATH}${TEST_NAME}5.1_stderr.log
    checkExecutionResult "/opt/vrte/_test_reports/RedundancyRecovery_QT_Iteration5.2_report.xml" ${TEST_EXECUTABLE} ${TEST_NAME} ${LOG_PATH}${TEST_NAME}5.2_stdout.log ${LOG_PATH}${TEST_NAME}5.2_stderr.log
    checkExecutionResult "/opt/vrte/_test_reports/RedundancyRecovery_QT_Iteration5.3_report.xml" ${TEST_EXECUTABLE} ${TEST_NAME} ${LOG_PATH}${TEST_NAME}5.3_stdout.log ${LOG_PATH}${TEST_NAME}5.3_stderr.log
    checkExecutionResult "/opt/vrte/_test_reports/RedundancyRecovery_QT_Iteration5.4_report.xml" ${TEST_EXECUTABLE} ${TEST_NAME} ${LOG_PATH}${TEST_NAME}5.4_stdout.log ${LOG_PATH}${TEST_NAME}5.4_stderr.log
    checkExecutionResult "/opt/vrte/_test_reports/RedundancyRecovery_QT_Iteration5.5_report.xml" ${TEST_EXECUTABLE} ${TEST_NAME} ${LOG_PATH}${TEST_NAME}5.5_stdout.log ${LOG_PATH}${TEST_NAME}5.5_stderr.log
    checkExecutionResult "/opt/vrte/_test_reports/RedundancyRecovery_QT_Iteration5.6_report.xml" ${TEST_EXECUTABLE} ${TEST_NAME} ${LOG_PATH}${TEST_NAME}5.6_stdout.log ${LOG_PATH}${TEST_NAME}5.6_stderr.log
fi
