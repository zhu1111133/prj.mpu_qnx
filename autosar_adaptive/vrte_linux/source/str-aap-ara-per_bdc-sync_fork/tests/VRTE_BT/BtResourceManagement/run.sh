#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="BtResourceManagement"
TEST_NAME_LC="btresourcemanagement"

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

MANIFEST_1_CONFIG_PATH="gen/str_${TEST_NAME_LC}__SWCL_1_flatcfg.bin"

# ====================
# Tests execution

# Run scenario 1
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtGetSizeOfStorages.S1_*" "GetSizeOfStorages_1"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 2
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtGetSizeOfStorages.S2_*" "GetSizeOfStorages_2"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 3
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtGetSizeOfStorages.S3_*" "GetSizeOfStorages_3"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 4
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtGetSizeOfStorages.S4_*" "GetSizeOfStorages_4"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 5
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtGetSizeOfStorages.S5_*" "GetSizeOfStorages_5"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 6
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtGetSizeOfStorages.S6_*" "GetSizeOfStorages_6"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 7
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtGetSizeOfStorages.S7_*" "GetSizeOfStorages_7"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 8
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtGetSizeOfStorages.S8_*" "GetSizeOfStorages_8"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 9
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtGetSizeOfStorages.S9_*" "GetSizeOfStorages_9"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 10
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtGetSizeOfStorages.S10_*" "GetSizeOfStorages_10"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 11
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtGetSizeOfStorages.S11_*" "GetSizeOfStorages_11"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 12 to 15
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtRecoverKeyValueStorage.*" "RecoverKeyValueStorage_1"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 16
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtResetKey.*" "ResetKey_1"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 17 to 18
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtResetKeyValueStorage.*" "ResetKeyValueStorage1"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 19 to 24
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtRecoverAllFiles.*" "RecoverAllFiles_1"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 25 to 27
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtResetFile.*" "ResetFile_1"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 28 to 29
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtResetAllFiles.*" "ResetAllFiles_1"

# Run scenario 30
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtGetSizeOfStorages.S30_*" "GetSizeOfStorages_12"

# Run scenario 31
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtGetSizeOfStorages.S31_*" "GetSizeOfStorages_13"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}



