#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="installation_update_QT"
TEST_EXECUTABLE="./installation_update_QT"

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
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs1
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs1
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs2
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs2
rm -rf /opt/vrte/share/demo/str-aap-ara-per/initFiles

# DeleteVersionInfo
rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}/storages.csv"

# setup the default file content
mkdir -p "/opt/vrte/share/demo/str-aap-ara-per/initFiles"

echo "Installed content from initial content File 1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1"
echo "Installed content from initial content File 2" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file2"
echo "Installed content from initial content File 3" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file3"
echo "Installed content from initial content File 4" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file4"
echo "Installed content from initial content File 5" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file5"

export EXECUTABLE_VERSION="1.0.0-0"

if copyConfigToDefaultPath gen/collection_init/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    TC_NAME="Installation_update_QT.C_M_Init_OpenKvs_KVS_R_Port1__Success"
    TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
    TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
    TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi

TC_NAME="Installation_update_QT.C_M_Init_OpenFs_FS_R_Port1__Success"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}

# DeleteVersionInfo
rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}/storages.csv"

export EXECUTABLE_VERSION="1.0.1-0"

if copyConfigToDefaultPath gen/collection_test/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    TC_NAME="Installation_update_QT.C_M_Test_OpenKvs_KVS_R_Port1__Fail"
    TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
    TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
    TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi

TC_NAME="Installation_update_QT.C_M_Test_OpenKvs_KVS_R_Port2_Success"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}

TC_NAME="Installation_update_QT.C_M_Test_OpenFS_FS_R_Port1__Fail"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}

TC_NAME="Installation_update_QT.C_M_Test_OpenFS_FS_R_Port2__Success"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}

# cleanup the persistency element
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs1
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs1
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs2
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs2
rm -rf /opt/vrte/share/demo/str-aap-ara-per/initFiles

# DeleteVersionInfo
rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}/storages.csv"

# setup the default file content
mkdir -p "/opt/vrte/share/demo/str-aap-ara-per/initFiles"

echo "Installed content from initial content File 1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1"
echo "Installed content from initial content File 2" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file2"
echo "Installed content from initial content File 3" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file3"
echo "Installed content from initial content File 4" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file4"
echo "Installed content from initial content File 5" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file5"

export EXECUTABLE_VERSION="1.0.0-0"

if copyConfigToDefaultPath gen/element_init/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    TC_NAME="Installation_update_QT.E_M_Init_OpenKvs_KVS_R_Port1_Success"
    TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
    TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
    TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi

TC_NAME="Installation_update_QT.E_M_Init_OpenFS_FS_R_Port1_Success"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}

# DeleteVersionInfo
rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}/storages.csv"

export EXECUTABLE_VERSION="1.0.1-0"

if copyConfigToDefaultPath gen/element_test/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    TC_NAME="Installation_update_QT.E_M_Test_OpenKvs_KVS_R_Port1_Success"
    TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
    TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
    TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi

TC_NAME="Installation_update_QT.E_M_Test_OpenFS_FS_R_Port1_Success"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}

# cleanup the persistency element
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs1
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs1
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs2
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs2
rm -rf /opt/vrte/share/demo/str-aap-ara-per/initFiles

# Delete backup date & storage info
rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}"
rm -rf "/opt/vrte/str-aap-ara-per/var/backup/${PROCESSIDENTIFIER}"