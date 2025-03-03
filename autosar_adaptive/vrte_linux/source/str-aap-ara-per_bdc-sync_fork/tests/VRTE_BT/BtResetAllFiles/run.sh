#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="BtResetAllFiles"
TEST_NAME_LC="btresetallfiles"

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
# Run scenarios 1 to 4
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "-*RunIsolated*" "S1_to_S4"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Install the storage, then run scenario 5
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtResetAllFiles.RunIsolated_InstallFileStorage2" "S5_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtResetAllFiles.S5_*" "S5"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 6
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtResetAllFiles.S6_*" "S6"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Install the storage, then run scenario 7
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtResetAllFiles.RunIsolated_InstallFileStorage2" "S7_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtResetAllFiles.S7_*" "S7"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 8
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtResetAllFiles.S8_*" "S8"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Install the storage, then run scenario 9
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtResetAllFiles.RunIsolated_InstallFileStorage2" "S9_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtResetAllFiles.S9_*" "S9"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 10
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtResetAllFiles.S10_*" "S10"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}