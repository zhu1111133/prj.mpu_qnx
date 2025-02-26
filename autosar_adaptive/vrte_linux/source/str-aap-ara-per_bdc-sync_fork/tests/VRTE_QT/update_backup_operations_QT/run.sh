#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="update_backup_operations_QT"
TEST_EXECUTABLE="./update_backup_operations_QT"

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
export PROCESSIDENTIFIER="update_backup_operations"
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/apps/${PROCESSIDENTIFIER}/etc/ecu-cfg
export EXECUTABLE_VERSION="1.0.0-0"

# ====================
# Test execution

# cleanup the persistency element
rm -rf /opt/vrte/apps/update_backup_operations/per/fs_01
rm -rf /opt/vrte/apps/update_backup_operations/per/kvs_01
rm -rf /opt/vrte/apps/update_backup_operations/per/fs_02
rm -rf /opt/vrte/apps/update_backup_operations/per/kvs_02
rm -rf /opt/vrte/apps/update_backup_operations/var/initial/fs_02
rm -rf /opt/vrte/apps/update_backup_operations/var/initial/fs_01
# DeleteVersionInfo
rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}/storages.csv"
# Create the initial FS content
FS_DIR1="/opt/vrte/apps/update_backup_operations/var/initial/fs_01"
FS_DIR2="/opt/vrte/apps/update_backup_operations/var/initial/fs_02"

mkdir -p ${FS_DIR1}
mkdir -p ${FS_DIR2}

echo "Installed content from initial content fs1 File_01" > "${FS_DIR1}/file_01"
echo "Installed content from initial content fs2 File_01" > "${FS_DIR2}/file_01"
echo "Installed content from initial content fs2 File_03" > "${FS_DIR2}/file_03"

# --- UC1: SoftwareCluster.version = 1.0.0-0 -------
TC_NAME="update_backup_operations_QT.UC1"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

# copy the ecucfg data file to default path
if copyConfigToDefaultPath gen/ecucfg1/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi

# --- UC2: SoftwareCluster.version = 1.0.1-0 -------
TC_NAME="update_backup_operations_QT.UC2"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

# copy the ecucfg data file to default path
if copyConfigToDefaultPath gen/ecucfg2/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi

# --- UC3: SoftwareCluster.version = 1.0.0-0 -------
TC_NAME="update_backup_operations_QT.UC3"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

# copy the ecucfg data file to default path
if copyConfigToDefaultPath gen/ecucfg3/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi

# --- UC4: SoftwareCluster.version = 1.0.0-0 -------
TC_NAME="update_backup_operations_QT.UC4"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

# cleanup the persistency element
rm -rf /opt/vrte/apps/update_backup_operations/per/fs_01
rm -rf /opt/vrte/apps/update_backup_operations/per/kvs_01
rm -rf /opt/vrte/apps/update_backup_operations/per/fs_02
rm -rf /opt/vrte/apps/update_backup_operations/per/kvs_02
rm -rf /opt/vrte/apps/update_backup_operations/var/initial/fs_02
rm -rf /opt/vrte/apps/update_backup_operations/var/initial/fs_01
# DeleteVersionInfo
rm -rf "/opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}/storages.csv"
# Create the initial FS content
FS_DIR1="/opt/vrte/apps/update_backup_operations/var/initial/fs_01"
FS_DIR2="/opt/vrte/apps/update_backup_operations/var/initial/fs_02"

mkdir -p ${FS_DIR1}
mkdir -p ${FS_DIR2}

echo "Installed content from initial content fs1 File_01" > "${FS_DIR1}/file_01"
echo "Installed content from initial content fs2 File_01" > "${FS_DIR2}/file_01"
echo "Installed content from initial content fs2 File_03" > "${FS_DIR2}/file_03"

# Delete BackupData
rm -rf /opt/vrte/str-aap-ara-per/var/${PROCESSIDENTIFIER}
rm -rf /opt/vrte/str-aap-ara-per/var/backup/${PROCESSIDENTIFIER}

# copy the ecucfg data file to default path
if copyConfigToDefaultPath gen/ecucfg1/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi

# --- UC5: SoftwareCluster.version = 1.0.1-0 -------
TC_NAME="update_backup_operations_QT.UC5"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

# copy the ecucfg data file to default path
if copyConfigToDefaultPath gen/ecucfg2/str_${PROCESSIDENTIFIER}__SWCL_1_flatcfg.bin ${PROCESSIDENTIFIER}; then

    ${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

    checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
fi

# --- UC6: SoftwareCluster.version = 1.0.1-0 -------
TC_NAME="update_backup_operations_QT.UC6"
TC_JUNIT="${JUNIT_PATH}${TC_NAME}.xml"
TC_STDERR="${LOG_PATH}${TC_NAME}_stderr.log"
TC_STDOUT="${LOG_PATH}${TC_NAME}_stdout.log"

${TEST_EXECUTABLE} --gtest_filter="${TC_NAME}" --gtest_output="xml:${TC_JUNIT}" $* > ${TC_STDOUT} 2> ${TC_STDERR}

checkExecutionResult ${TC_JUNIT} ${TEST_EXECUTABLE} ${TC_NAME} ${TC_STDOUT} ${TC_STDERR}
