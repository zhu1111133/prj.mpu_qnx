# @copyright 2021 Robert Bosch GmbH. All rights reserved.
#
# This script contains the common functions needed to run the test cases.
# During installation it will be copied to all test-folders where it is included in the run-scripts.


# Global variables for all test scripts
JUNIT_PATH="../_test_reports/"
LOG_PATH="${JUNIT_PATH}"

# Create the required folders
mkdir -p ${JUNIT_PATH}
mkdir -p ${LOG_PATH}

# Create a JUNIT-File that contains only a failed testcase (needed if eg. the setup fails or the binary crashes)
createFailedJUnitReport() {
    local LOGFILE="$1"
    local TEST_NAME="$2"
    local MESSAGE="$3"
    local FILE_STDOUT="$4"
    local FILE_STDERR="$5"

    {
    echo "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
    echo "<testsuites>"
    echo "    <testsuite name=\"${TEST_NAME}\" failures=\"1\" tests=\"1\" timestamp=\"$(date '+%Y-%M-%dT%H:%M:%S')\">"
    echo "        <testcase name=\"Test_Execution\" classname=\"${TEST_NAME}\">"
    echo "            <failure message=\"${MESSAGE}\" type=\"failure\">No more information available</failure>"
    if test -f ${FILE_STDOUT}; then
        echo "            <system-out>"
        echo "                <![CDATA["
        cat ${FILE_STDOUT}
        echo "                ]]>"
        echo "            </system-out>"
    fi
    if test -f ${FILE_STDERR}; then
        echo "            <system-err>"
        echo "                <![CDATA["
        cat ${FILE_STDERR}
        echo "                ]]>"
        echo "            </system-err>"
    fi
    echo "        </testcase>"
    echo "    </testsuite>"
    echo "</testsuites>"
    } > ${LOGFILE}
}

# Helper function to create a failed JUnit-Report with only the message needed
reportFailure() {
    local MESSAGE=$1

    echo "${MESSAGE}"
    createFailedJUnitReport "${JUNIT_PATH}/${TEST_NAME}.xml" ${TEST_NAME} "${MESSAGE}" "/does/not/exist" "/does/not/exist"
}

# Check if a JUNIT-file was created
checkExecutionResult() {
    CHK_JUNIT="$1"
    CHK_TEST_EXEC="$2"
    CHK_TC_NAME="$3"
    CHK_STDOUT="$4"
    CHK_STDERR="$5"
   
    # Check if the test crashed (no junit-file created) and handle it
    if test -f ${CHK_JUNIT}; then
        echo "Execution of the binary '${CHK_TEST_EXEC}' with filter '${CHK_TC_NAME}' was successful"
    else
        echo "No JUNIT-file generated. The test binary '${CHK_TEST_EXEC}' might have crashed during execution with filter '${CHK_TC_NAME}'"

        createFailedJUnitReport ${CHK_JUNIT} ${CHK_TEST_EXEC} "Test did not create a result file during execution.\nThe test binary '${CHK_TEST_EXEC}' might have crashed during execution with filter '${CHK_TC_NAME}'" ${CHK_STDOUT} ${CHK_STDERR}
    fi
}

# Sets variables and environment variables, enabling the execution of a binary test
#
# Input parameters
# ----------------------------------------------------------------------------------------
#   TEST_NAME       name of the binary test
# ----------------------------------------------------------------------------------------
setupBinaryTest() {
    TEST_NAME=$1

    # ====================
    # Infrastructure setup

    # Remove possibly existing JUNIT and log files
    rm -f "${JUNIT_PATH}/${TEST_NAME}*.xml" "${LOG_PATH}/${TEST_NAME}*stderr.log" "${LOG_PATH}/${TEST_NAME}*stdout.log"
}

# Cleans up a binary test after running it by removing generated directories
#
# Input parameters
# ----------------------------------------------------------------------------------------
#   TEST_NAME       name of the binary test
# ----------------------------------------------------------------------------------------
cleanupBinaryTest() {
    TEST_NAME=$1
}

# Runs a binary test
#
# This function does the following:
# - Runs a test in this folder named after $TEST_NAME, with optional gtest filters applied
# - Checks the execution results with checkExecutionResult
#
# This function should only be used if the test requires ecucfg. Tests that can run without
# the config being installed and used should be custom implemented.
#
# Input parameters
# ----------------------------------------------------------------------------------------
#   TEST_NAME       name of the binary test
#   GTEST_FILTER    gtest filter to apply on the execution (optional)
#   SUITE_NAME      name of the test suite, only needed if running with filter (optional)
# ----------------------------------------------------------------------------------------
runBinaryTest() {
    TEST_NAME=$1
    GTEST_FILTER=${2:-""} # default to no filter if none was provided
    SUITE_NAME=${3:-""} # default to no suite name if none was provided
    TEST_CASE_NAME=${SUITE_NAME:-"*"} # check results with wildcard by default if no $SUITE_NAME was given
    
    # Run the test

    if [ ! -z "${SUITE_NAME}" ]; then
        SUITE_NAME="_${SUITE_NAME}"
    fi

    if [ ! -z "${GTEST_FILTER}" ]; then
        GTEST_FILTER="--gtest_filter=${GTEST_FILTER}"
    fi

    TC_JUNIT="${JUNIT_PATH}${TEST_NAME}${SUITE_NAME}.xml"
    TC_STDERR="${LOG_PATH}${TEST_NAME}${SUITE_NAME}_stderr.log"
    TC_STDOUT="${LOG_PATH}${TEST_NAME}${SUITE_NAME}_stdout.log"

    # Run the test
    ./${TEST_NAME} ${GTEST_FILTER} --gtest_output="xml:${TC_JUNIT}" > ${TC_STDOUT} 2> ${TC_STDERR}

    # Check the results
    checkExecutionResult ${TC_JUNIT} ${TEST_NAME} "${TEST_CASE_NAME}" ${TC_STDOUT} ${TC_STDERR}
}
