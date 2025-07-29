#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="BtRecoverKeyValueStorage"
TEST_NAME_LC="btrecoverkeyvaluestorage"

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
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "-*RunIsolated*" "S1_to_S6"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Install KeyValueStorage2, then run scenario 7
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverKeyValueStorage.RunIsolated_InstallKeyValueStorage2" "S7_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverKeyValueStorage.S7_*" "S7"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 8
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverKeyValueStorage.S8_*" "S8"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Install KeyValueStorage2, then run scenario 9
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverKeyValueStorage.RunIsolated_InstallKeyValueStorage2" "S9_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverKeyValueStorage.S9_*" "S9"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 10
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverKeyValueStorage.S10_*" "S10"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Install KeyValueStorage3, then run scenario 11
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverKeyValueStorage.RunIsolated_InstallKeyValueStorage3" "S11_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverKeyValueStorage.S11_*" "S11"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 12
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverKeyValueStorage.S12_*" "S12"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Install KeyValueStorage3, then run scenario 13
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverKeyValueStorage.RunIsolated_InstallKeyValueStorage3" "S13_Install"
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverKeyValueStorage.S13_*" "S13"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 14
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverKeyValueStorage.S14_*" "S14"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}