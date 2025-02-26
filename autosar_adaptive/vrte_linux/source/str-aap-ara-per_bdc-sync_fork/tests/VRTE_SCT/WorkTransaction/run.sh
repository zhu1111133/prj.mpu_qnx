#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="SCT_WorkTransaction"
TEST_EXECUTABLE="./WorkTransaction"

# ====================
# Helper functions

output_testcase_result() {
    JUNIT_REPORT_FILE=$1
    CLASS_NAME=$2
    CASE_NAME=$3
    RESULT=$4
    LOG_STDOUT_FILE=$5
    LOG_STDERR_FILE=$6

    if [ ${RESULT} -eq 1 ]; then
        echo "        <testcase name=\"${CASE_NAME}\" classname=\"${CLASS_NAME}\" status=\"run\">" >> ${JUNIT_REPORT_FILE}
        echo "            <system-out>" >> ${JUNIT_REPORT_FILE}
        echo "                <![CDATA[" >> ${JUNIT_REPORT_FILE}
        cat ${LOG_STDOUT_FILE} >> ${JUNIT_REPORT_FILE}
        echo "                ]]>" >> ${JUNIT_REPORT_FILE}
        echo "            </system-out>" >> ${JUNIT_REPORT_FILE}
        echo "        </testcase>" >> ${JUNIT_REPORT_FILE}
    else
        echo "        <testcase name=\"${CASE_NAME}\" classname=\"${CLASS_NAME}\">" >> ${JUNIT_REPORT_FILE}
        echo "            <failure message=\"Test failed - please see stdout and stderr\" type=\"failure\"/>" >> ${JUNIT_REPORT_FILE}
        echo "            <system-out>" >> ${JUNIT_REPORT_FILE}
        echo "                <![CDATA[" >> ${JUNIT_REPORT_FILE}
        cat ${LOG_STDOUT_FILE} >> ${JUNIT_REPORT_FILE}
        echo "                ]]>" >> ${JUNIT_REPORT_FILE}
        echo "            </system-out>" >> ${JUNIT_REPORT_FILE}
        echo "            <system-err>" >> ${JUNIT_REPORT_FILE}
        echo "                <![CDATA[" >> ${JUNIT_REPORT_FILE}
        cat ${LOG_STDERR_FILE} >> ${JUNIT_REPORT_FILE}
        echo "                ]]>" >> ${JUNIT_REPORT_FILE}
        echo "            </system-err>" >> ${JUNIT_REPORT_FILE}
        echo "        </testcase>" >> ${JUNIT_REPORT_FILE}
    fi
}

# ====================
# Include the common functions

# THIS IS CURRENTLY ONLY USED FOR THE PATH-VARIABLES...

TEST_COMMON="./test_common.sh.inc"
if test -f ${TEST_COMMON} ; then
    . "${TEST_COMMON}"
else
    echo "The file ${TEST_COMMON} is missing - tests can not be executed"

    echo "<?xml version=\"1.0\" encoding=\"UTF-8\"?>" > ${JUNIT_REPORT_FILE}
    echo "<testsuites>" >> ${JUNIT_REPORT_FILE}
    echo "    <testsuite name=\"${TEST_NAME}\" failures=\"1\" tests=\"1\" timestamp=\"$(date '+%Y-%M-%dT%H:%M:%S')\">" >> ${JUNIT_REPORT_FILE}
    echo "        <testcase name=\"Test_Execution\" classname=\"${TEST_NAME}\">" >> ${JUNIT_REPORT_FILE}
    echo "            <failure message=\"Environment problem: ${TEST_COMMON} is missing\" type=\"failure\"/>" >> ${JUNIT_REPORT_FILE}
    echo "        </testcase>" >> ${JUNIT_REPORT_FILE}
    echo "    </testsuite>" >> ${JUNIT_REPORT_FILE}
    echo "</testsuites>" >> ${JUNIT_REPORT_FILE}

    exit 1
fi

# ====================
# Infrastructure setup

export LD_LIBRARY_PATH="${LD_LIBRARY_PATH}:/opt/vrte/lib"

# Remove possibly existing JUNIT and log files
rm -f ${LOG_PATH}${TEST_NAME}*.log ${JUNIT_PATH}${TEST_NAME}*.xml

# ====================
# Test execution

# As the WorkTransaction SCT is not written using GoogleTest, the JUnit-Generation is done here

# Set TEST_PATH if /workTransactionTest shall not be used, otherwise just comment out
TEST_PATH=./wt_test

for SCENARIO in file folder
do
    echo "Running tests for scenario ${SCENARIO}"

    TC_NAME="${TEST_NAME}_${SCENARIO}"
    RESULT_UC1=0
    RESULT_UC2=0
    RESULT_UC3=0
    RESULT_UC4=0
    RESULT_UC5=0
    RESULT_UC6=0
    RESULT_UC7=0

    ${TEST_EXECUTABLE} ${SCENARIO} usecase1 ${TEST_PATH} > ${LOG_PATH}${TC_NAME}_uc1_stdout.log 2> ${LOG_PATH}${TC_NAME}_uc1_stderr.log
    if [ $? -eq 0 ]; then
        RESULT_UC1=1
    fi

    ${TEST_EXECUTABLE} ${SCENARIO} usecase2 ${TEST_PATH} > ${LOG_PATH}${TC_NAME}_uc2_stdout.log 2> ${LOG_PATH}${TC_NAME}_uc2_stderr.log
    if [ $? -eq 0 ]; then
        RESULT_UC2=1
    fi

    ${TEST_EXECUTABLE} ${SCENARIO} usecase3 ${TEST_PATH} > ${LOG_PATH}${TC_NAME}_uc3_stdout.log 2> ${LOG_PATH}${TC_NAME}_uc3_stderr.log
    if [ $? -eq 0 ]; then
        RESULT_UC3=1
    fi

    ${TEST_EXECUTABLE} ${SCENARIO} usecase4 ${TEST_PATH} > ${LOG_PATH}${TC_NAME}_uc4_stdout.log 2> ${LOG_PATH}${TC_NAME}_uc4_stderr.log
    if [ $? -eq 0 ]; then
        RESULT_UC4=1
    fi

    ${TEST_EXECUTABLE} ${SCENARIO} usecase5a ${TEST_PATH} > ${LOG_PATH}${TC_NAME}_uc5_stdout.log 2> ${LOG_PATH}${TC_NAME}_uc5_stderr.log
    echo "" >> ${LOG_PATH}${TC_NAME}_uc5_stdout.log # needed as otherwise a linebreak is missing
    ${TEST_EXECUTABLE} ${SCENARIO} usecase5b ${TEST_PATH} >> ${LOG_PATH}${TC_NAME}_uc5_stdout.log 2>> ${LOG_PATH}${TC_NAME}_uc5_stderr.log
    if [ $? -eq 0 ]; then
        RESULT_UC5=1
    fi

    ${TEST_EXECUTABLE} ${SCENARIO} usecase6a ${TEST_PATH} > ${LOG_PATH}${TC_NAME}_uc6_stdout.log 2> ${LOG_PATH}${TC_NAME}_uc6_stderr.log
    echo "" >> ${LOG_PATH}${TC_NAME}_uc6_stdout.log # needed as otherwise a linebreak is missing
    ${TEST_EXECUTABLE} ${SCENARIO} usecase6b ${TEST_PATH} >> ${LOG_PATH}${TC_NAME}_uc6_stdout.log 2>> ${LOG_PATH}${TC_NAME}_uc6_stderr.log
    if [ $? -eq 0 ]; then
        RESULT_UC6=1
    fi

    ${TEST_EXECUTABLE} ${SCENARIO} usecase7a ${TEST_PATH} > ${LOG_PATH}${TC_NAME}_uc7_stdout.log 2> ${LOG_PATH}${TC_NAME}_uc7_stderr.log
    echo "" >> ${LOG_PATH}${TC_NAME}_uc7_stdout.log # needed as otherwise a linebreak is missing
    ${TEST_EXECUTABLE} ${SCENARIO} usecase7b ${TEST_PATH} >> ${LOG_PATH}${TC_NAME}_uc7_stdout.log 2>> ${LOG_PATH}${TC_NAME}_uc7_stderr.log
    if [ $? -eq 0 ]; then
        RESULT_UC7=1
    fi

    # Create JUNIT file
    JUNIT_REPORT_FILE="${JUNIT_PATH}${TC_NAME}.xml"

    TOTAL=7
    SUCCESS=$((RESULT_UC1+RESULT_UC2+RESULT_UC3+RESULT_UC4+RESULT_UC5+RESULT_UC6+RESULT_UC7))
    FAIL=$((TOTAL-SUCCESS))

    echo "<?xml version=\"1.0\" encoding=\"UTF-8\"?>" > ${JUNIT_REPORT_FILE}
    echo "<testsuites>" >> ${JUNIT_REPORT_FILE}
    echo "    <testsuite name=\"${TC_NAME}\" tests=\"${TOTAL}\" failures=\"${FAIL}\" timestamp=\"$(date '+%Y-%M-%dT%H:%M:%S')\">" >> ${JUNIT_REPORT_FILE}

    output_testcase_result ${JUNIT_REPORT_FILE} ${TC_NAME} "UC1" ${RESULT_UC1} ${LOG_PATH}${TC_NAME}_uc1_stdout.log ${LOG_PATH}${TC_NAME}_uc1_stderr.log
    output_testcase_result ${JUNIT_REPORT_FILE} ${TC_NAME} "UC2" ${RESULT_UC2} ${LOG_PATH}${TC_NAME}_uc2_stdout.log ${LOG_PATH}${TC_NAME}_uc2_stderr.log
    output_testcase_result ${JUNIT_REPORT_FILE} ${TC_NAME} "UC3" ${RESULT_UC3} ${LOG_PATH}${TC_NAME}_uc3_stdout.log ${LOG_PATH}${TC_NAME}_uc3_stderr.log
    output_testcase_result ${JUNIT_REPORT_FILE} ${TC_NAME} "UC4" ${RESULT_UC4} ${LOG_PATH}${TC_NAME}_uc4_stdout.log ${LOG_PATH}${TC_NAME}_uc4_stderr.log
    output_testcase_result ${JUNIT_REPORT_FILE} ${TC_NAME} "UC5" ${RESULT_UC5} ${LOG_PATH}${TC_NAME}_uc5_stdout.log ${LOG_PATH}${TC_NAME}_uc5_stderr.log
    output_testcase_result ${JUNIT_REPORT_FILE} ${TC_NAME} "UC6" ${RESULT_UC6} ${LOG_PATH}${TC_NAME}_uc6_stdout.log ${LOG_PATH}${TC_NAME}_uc6_stderr.log
    output_testcase_result ${JUNIT_REPORT_FILE} ${TC_NAME} "UC7" ${RESULT_UC7} ${LOG_PATH}${TC_NAME}_uc7_stdout.log ${LOG_PATH}${TC_NAME}_uc7_stderr.log

    echo "    </testsuite>" >> ${JUNIT_REPORT_FILE}
    echo "</testsuites>" >> ${JUNIT_REPORT_FILE}
done

echo "Execution of the binary '${TEST_EXECUTABLE}' was successful"
