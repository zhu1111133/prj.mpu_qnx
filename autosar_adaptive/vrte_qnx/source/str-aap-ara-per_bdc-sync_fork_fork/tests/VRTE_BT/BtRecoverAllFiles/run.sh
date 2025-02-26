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
# Run scenarios 1 to 6
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFiles.*" "S1_to_S6"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Install the storage, then run scenario 7
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.InstallFileStorageCrcOnly" "S7_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.*S7_*" "S7"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 8
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.*S8_*" "S8"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Install the storage, then run scenario 9
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.InstallFileStorageCrcOnly" "S9_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.*S9_*" "S9"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 10
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.*S10_*" "S10"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Install the storage, then run scenario 11
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.InstallFileStorageCrcOnly" "S11_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.*S11_*" "S11"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 12
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.*S12_*" "S12"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Install the storage, then run scenario 13
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.InstallFileStorageCrcAndMoon" "S13_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.*S13_*" "S13"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 14
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.*S14_*" "S14"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Install the storage, then run scenario 15
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.InstallFileStorageCrcAndMoon" "S15_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.*S15_*" "S15"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 16
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.*S16_*" "S16"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Install the storage, then run scenario 17
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.InstallFileStorageCrcAndMoon" "S17_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.*S17_*" "S17"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 18
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.*S18_*" "S18"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 19
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.*S19_*" "S19"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 20
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.*S20_*" "S20"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 21
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.*S21_*" "S21"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 22
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.*S22_*" "S22"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 23
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.*S23_*" "S23"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 24
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverAllFilesIsolated.*S24_*" "S24"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

