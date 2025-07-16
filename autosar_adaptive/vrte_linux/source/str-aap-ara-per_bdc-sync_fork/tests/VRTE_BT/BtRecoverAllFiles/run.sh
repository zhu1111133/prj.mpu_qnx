#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="BtRecoverAllFiles"
TEST_NAME_LC="btrecoverallfiles"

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
# Set the test up
setupBinaryTest ${TEST_NAME}

MANIFEST_CONFIG_PATH="gen/str_${TEST_NAME_LC}__SWCL_1_flatcfg.bin"

# ====================
# Run scenarios 1 to 5
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "-*RunIsolated*" "S1_to_S5"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Install the storage, then run scenario 6
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFiles.RunIsolated_InstallFileStorageCrcOnly" "S6_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFiles.S6_*" "S6"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 7
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFiles.S7_*" "S7"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Install the storage, then run scenario 8
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFiles.RunIsolated_InstallFileStorageCrcOnly" "S8_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFiles.S8_*" "S8"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 9
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFiles.S9_*" "S9"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Install the storage, then run scenario 10
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFiles.RunIsolated_InstallFileStorageCrcOnly" "S10_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFiles.S10_*" "S10"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 11
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFiles.S11_*" "S11"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Install the storage, then run scenario 12
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFiles.RunIsolated_InstallFileStorageCrcAndMoon" "S12_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFiles.S12_*" "S12"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 13
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFiles.S13_*" "S13"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Install the storage, then run scenario 14
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFiles.RunIsolated_InstallFileStorageCrcAndMoon" "S14_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFiles.S14_*" "S14"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 15
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFiles.S15_*" "S15"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Install the storage, then run scenario 16
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFiles.RunIsolated_InstallFileStorageCrcAndMoon" "S16_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFiles.S16_*" "S16"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 17
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFiles.S17_*" "S17"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}