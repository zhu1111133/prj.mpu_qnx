#!/bin/sh
# copyright 2022 Robert Bosch GmbH. All rights reserved.

_basename(){
    echo "${1}" | awk '{n=split ($0,a,/\//); print a[n]}'
}

_dirname(){
    echo "${1}" | awk 'BEGIN{FS=OFS="/"}{gsub("/+","/")}
        {s=$0~/^\//;NF-=$NF?1:2;$0=$0?$0:(s?"/":".")};1'
}


# Create a JUNIT-File that contains only a failed testcase (needed if eg. the setup fails or the binary crashes)
createFailedJUnitReport() {
    LOGFILE=$1
    TEST_NAME=$2
    MESSAGE=$3
    FILE_STDOUT=$4
    FILE_STDERR=$5

    {
    echo "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
    echo "<testsuites>"
    echo "    <testsuite name=\"${TEST_NAME}\" failures=\"1\" tests=\"1\" timestamp=\"$(date '+%Y-%M-%dT%H:%M:%S')\">"
    echo "        <testcase name=\"Test_Execution\" classname=\"${TEST_NAME}\">"
    echo "            <failure message=\"${MESSAGE}\" type=\"failure\">No more information available</failure>"
    if test -f "${FILE_STDOUT}"; then
        echo "            <system-out>"
        echo "                <![CDATA["
        cat "${FILE_STDOUT}"
        echo "                ]]>"
        echo "            </system-out>"
    fi
    if test -f "${FILE_STDERR}"; then
        echo "            <system-err>"
        echo "                <![CDATA["
        cat "${FILE_STDERR}"
        echo "                ]]>"
        echo "            </system-err>"
    fi
    echo "        </testcase>"
    echo "    </testsuite>"
    echo "</testsuites>"
    } > "${LOGFILE}"
}

# Check if a JUNIT-file was created
checkExecutionResult() {
    CHK_JUNIT=$1
    CHK_TEST_EXEC=$2
    CHK_TC_NAME=$3
    CHK_STDOUT=$4
    CHK_STDERR=$5

    # Check if the test crashed (no junit-file created) and handle it
    if test -f "${CHK_JUNIT}"; then
        echo "Execution of the binary '${CHK_TEST_EXEC}' with filter '${CHK_TC_NAME}' was successful"
    else
        echo "No JUNIT-file generated. The test binary '${CHK_TEST_EXEC}' might have crashed during execution with filter '${CHK_TC_NAME}'"

        createFailedJUnitReport "${CHK_JUNIT}" "${CHK_TC_NAME}" "Test did not create a result file during execution" ${CHK_STDOUT} ${CHK_STDERR}
    fi
}

# Execute binary and generate the xml reports named after the binary.
# Arg1: Full path to test binary
# Arg2: [optional] Output directory
UTExecHelper() {
    _NAME=$1
    _DIR=${2:-"./"}

    _JUNIT="${_DIR}/${_NAME}.xml"
    _STDERR="${_DIR}/${_NAME}_stderr.log"
    _STDOUT="${_DIR}/${_NAME}_stdout.log"

    # Remove possibly existing JUNIT and log files
    rm -f "${_JUNIT}" "${_STDERR}" "${_STDOUT}"

    # Test execution
    echo "Executing test ${_NAME}"
    "./${_NAME}" --gtest_output="xml:${_JUNIT}" > "${_STDOUT}" 2> "${_STDERR}"

    checkExecutionResult "${_JUNIT}" "${_NAME}" "*" ${_STDOUT} ${_STDERR}
}

# Linux QEMU image needs it
export LD_LIBRARY_PATH="${LD_LIBRARY_PATH}:/opt/vrte/lib"

TEST_DIRECTORY=/opt/vrte/VRTE_UT
LOG_DIRECTORY=/opt/vrte/_test_reports

ALL_MON_TXT=${LOG_DIRECTORY}/MON.txt
UT_LIST=$(find ${TEST_DIRECTORY} -type f -iname "*_UT")

mkdir -p ${LOG_DIRECTORY}

# iterate over list of unit tests
for ut in ${UT_LIST}; do
    # run unit tests
    (cd "$(_dirname "${ut}")" || exit
        UTExecHelper "$(_basename "${ut}")" "${LOG_DIRECTORY}"

        if test -f "./MON.txt"; then
            cat "./MON.txt" >> "${ALL_MON_TXT}"
        fi
    )
done
