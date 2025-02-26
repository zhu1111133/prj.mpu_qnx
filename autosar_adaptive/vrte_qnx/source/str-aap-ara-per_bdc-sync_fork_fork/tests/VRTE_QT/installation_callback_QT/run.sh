#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="installation_callback_QT"
TEST_EXECUTABLE="./installation_callback_QT"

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

# ====================
# Test execution

# cleanup the persistency element
rm -rf /opt/vrte/share/demo/str-aap-ara-per/file-storage/
rm -rf /opt/vrte/share/demo/str-aap-ara-per/dbfiles/test/
# DeleteVersionInfo
rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}/storages.csv"

## Test - use case 1 part 1
TC_NAME="Installation_callback_QT_UC1.Part1"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

export EXECUTABLE_VERSION="1.0.0-0"

if copyConfigToDefaultPath gen/test1/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi


## Test - use case 1 part 2
TC_NAME="Installation_callback_QT_UC1.Part2"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

export EXECUTABLE_VERSION="1.5.0-0"

if copyConfigToDefaultPath gen/test2/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi


## Test - use case 1 part 3
TC_NAME="Installation_callback_QT_UC1.Part3"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

export EXECUTABLE_VERSION="1.7.0-0"

if copyConfigToDefaultPath gen/test3/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi


## Test - use case 1 part 4
TC_NAME="Installation_callback_QT_UC1.Part4"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

export EXECUTABLE_VERSION="2.0.0-0"

if copyConfigToDefaultPath gen/test4/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi


## Test - use case 2 part 1
TC_NAME="Installation_callback_QT_UC2.Part1"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

# cleanup the persistency element
rm -rf /opt/vrte/share/demo/str-aap-ara-per/file-storage/
rm -rf /opt/vrte/share/demo/str-aap-ara-per/dbfiles/test/

# DeleteVersionInfo
rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}/storages.csv"

export EXECUTABLE_VERSION="1.0.0-0"

if copyConfigToDefaultPath gen/test5/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi


## Test - use case 2 part 2
TC_NAME="Installation_callback_QT_UC2.Part2"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

if copyConfigToDefaultPath gen/test5/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi


## Test - use case 2 part 3
TC_NAME="Installation_callback_QT_UC2.Part3"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

if copyConfigToDefaultPath gen/test5/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi


## Test - use case 2 part 4
TC_NAME="Installation_callback_QT_UC2.Part4"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

if copyConfigToDefaultPath gen/test5/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi


## Test - use case 3 part 1
TC_NAME="Installation_callback_QT_UC3.Part1"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

export EXECUTABLE_VERSION="5.0.0-0"
if copyConfigToDefaultPath gen/test6/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi


## Test - use case 3 part 2
TC_NAME="Installation_callback_QT_UC3.Part2"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

export EXECUTABLE_VERSION="4.0.0-0"
if copyConfigToDefaultPath gen/test7/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi


## Test - use case 3 part 3
TC_NAME="Installation_callback_QT_UC3.Part3"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}


## Test - use case 3 part 4
TC_NAME="Installation_callback_QT_UC3.Part4"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}


## Test - use case 4 part 1
TC_NAME="Installation_callback_QT_UC4.Part1"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

# cleanup the persistency element
rm -rf /opt/vrte/share/demo/str-aap-ara-per/file-storage/
rm -rf /opt/vrte/share/demo/str-aap-ara-per/dbfiles/test/

# DeleteVersionInfo
rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}/storages.csv"

export EXECUTABLE_VERSION="1.0.0-0"

if copyConfigToDefaultPath gen/test1/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi


## Test - use case 4 part 2
TC_NAME="Installation_callback_QT_UC4.Part2"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

export EXECUTABLE_VERSION="1.5.0-0"

if copyConfigToDefaultPath gen/test2/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi


## Test - use case 4 part 3
TC_NAME="Installation_callback_QT_UC4.Part3"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

export EXECUTABLE_VERSION="1.7.0-0"

if copyConfigToDefaultPath gen/test3/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi


## Test - use case 4 part 4
TC_NAME="Installation_callback_QT_UC4.Part4"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

export EXECUTABLE_VERSION="2.0.0-0"

if copyConfigToDefaultPath gen/test4/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi

# cleanup the persistency element
rm -rf /opt/vrte/share/demo/str-aap-ara-per/file-storage/
rm -rf /opt/vrte/share/demo/str-aap-ara-per/dbfiles/test/

# Delete backup date & storage info
rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}"
rm -rf "/opt/vrte/str-aap-ara-per/var/backup/${PROCESSIDENTIFIER}"