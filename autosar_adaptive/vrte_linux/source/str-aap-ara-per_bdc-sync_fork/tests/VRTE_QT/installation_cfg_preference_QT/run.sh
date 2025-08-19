#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="installation_cfg_preference_QT"
TEST_EXECUTABLE="./installation_cfg_preference_QT"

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
rm -rf /opt/vrte/share/demo/str-aap-ara-per/file-storage
rm -rf /opt/vrte/share/demo/str-aap-ara-per/dbfiles/test
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs1
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs2
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs3
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs4
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs5
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs6
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs7
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs8
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs9
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs10

rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs1
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs2
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs3
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs4
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs5
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs6
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs7
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs8
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs9
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs10

rm -rf /opt/vrte/share/demo/str-aap-ara-per/initFiles

# DeleteVersionInfo
rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}/storages.csv"

# setup the default file content
mkdir -p /opt/vrte/share/demo/str-aap-ara-per/initFiles

echo "Installed content from initial content file1 of I_P1_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1"
echo "Installed content from initial content file2 of I_P1_F2" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file2"
echo "Installed content from initial content file3 of I_P1_F3" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file3"
echo "Installed content from initial content file4 of I_P1_F4" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file4"

echo "Installed content from initial content file5 of I_P2_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file5"
echo "Installed content from initial content file6 of I_P2_F2" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file6"
echo "Installed content from initial content file7 of I_P2_F3" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file7"
echo "Installed content from initial content file8 of I_P2_F4" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file8"

echo "Installed content from initial content file9 of I_P3_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file9"
echo "Installed content from initial content file10 of I_P3_F2" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file10"
echo "Installed content from initial content file11 of I_P3_F3" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file11"
echo "Installed content from initial content file12 of I_P3_F4" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file12"

echo "Installed content from initial content file13 of I_P4_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file13"
echo "Installed content from initial content file14 of I_P4_F2" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file14"
echo "Installed content from initial content file15 of I_P4_F3" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file15"
echo "Installed content from initial content file16 of I_P4_F4" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file16"

echo "Installed content from initial content file17 of I_P5_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file17"
echo "Installed content from initial content file18 of I_P5_F2" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file18"
echo "Installed content from initial content file19 of I_P5_F3" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file19"
echo "Installed content from initial content file20 of I_P5_F4" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file20"

echo "Installed content from initial content file21 of I_P6_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file21"
echo "Installed content from initial content file22 of I_P6_F2" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file22"
echo "Installed content from initial content file23 of I_P6_F3" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file23"
echo "Installed content from initial content file24 of I_P6_F4" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file24"

echo "Installed content from initial content file25 of I_P7_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file25"
echo "Installed content from initial content file26 of I_P8_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file26"
echo "Installed content from initial content file27 of I_P9_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file27"
echo "Installed content from initial content file28 of I_P10_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file28"

echo "Installed content from initial content file101 of T_P1_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file101"
echo "Installed content from initial content file102 of T_P1_F2" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file102"
echo "Installed content from initial content file103 of T_P1_F3" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file103"
echo "Installed content from initial content file104 of T_P1_F4" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file104"

echo "Installed content from initial content file105 of T_P2_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file105"
echo "Installed content from initial content file106 of T_P2_F2" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file106"
echo "Installed content from initial content file107 of T_P2_F3" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file107"
echo "Installed content from initial content file108 of T_P2_F4" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file108"

echo "Installed content from initial content file109 of T_P3_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file109"
echo "Installed content from initial content file110 of T_P3_F2" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file110"
echo "Installed content from initial content file111 of T_P3_F3" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file111"
echo "Installed content from initial content file112 of T_P3_F4" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file112"

echo "Installed content from initial content file1013 of T_P4_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1013"
echo "Installed content from initial content file1014 of T_P4_F2" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1014"
echo "Installed content from initial content file1015 of T_P4_F3" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1015"
echo "Installed content from initial content file1016 of T_P4_F4" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1016"

echo "Installed content from initial content file1017 of T_P5_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1017"
echo "Installed content from initial content file1018 of T_P5_F2" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1018"
echo "Installed content from initial content file1019 of T_P5_F3" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1019"
echo "Installed content from initial content file1020 of T_P5_F4" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1020"

echo "Installed content from initial content file1021 of T_P6_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1021"
echo "Installed content from initial content file1022 of T_P6_F2" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1022"
echo "Installed content from initial content file1023 of T_P6_F3" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1023"
echo "Installed content from initial content file1024 of T_P6_F4" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1024"

echo "Installed content from initial content file1025 of T_P7_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1025"
echo "Installed content from initial content file1026 of T_P8_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1026"
echo "Installed content from initial content file1027 of T_P9_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1027"
echo "Installed content from initial content file1028 of T_P10_F1" > "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1028"


## Test - use case 1 part 1
TC_NAME="Installation_cfg_preference_QT_UC1.Part1"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

export EXECUTABLE_VERSION="1.0.0-0"

if copyConfigToDefaultPath gen/kvs_init/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi

## Test - use case 1 part 2
TC_NAME="Installation_cfg_preference_QT_UC1.Part2"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

# DeleteVersionInfo
rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}/storages.csv"

export EXECUTABLE_VERSION="1.0.1-0"

if copyConfigToDefaultPath gen/kvs_test/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi

## Test - use case 1 part 3
TC_NAME="Installation_cfg_preference_QT_UC1.Part3"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

# DeleteVersionInfo
rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}/storages.csv"

export EXECUTABLE_VERSION="1.0.0-0"

if copyConfigToDefaultPath gen/fs_init/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi

# Test - use case 1 part 3
TC_NAME="Installation_cfg_preference_QT_UC1.Part4"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

# DeleteVersionInfo
rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}/storages.csv"

export EXECUTABLE_VERSION="1.0.1-0"

if copyConfigToDefaultPath gen/fs_test/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi

# cleanup the persistency element
rm -rf /opt/vrte/share/demo/str-aap-ara-per/file-storage
rm -rf /opt/vrte/share/demo/str-aap-ara-per/dbfiles/test
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs1
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs2
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs3
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs4
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs5
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs6
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs7
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs8
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs9
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/fs10

rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs1
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs2
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs3
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs4
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs5
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs6
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs7
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs8
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs9
rm -rf /opt/vrte/share/demo/str-aap-ara-per/update-install/kvs10

rm -rf /opt/vrte/share/demo/str-aap-ara-per/initFiles

# Delete backup date & storage info
rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}"
rm -rf "/opt/vrte/str-aap-ara-per/var/backup/${PROCESSIDENTIFIER}"