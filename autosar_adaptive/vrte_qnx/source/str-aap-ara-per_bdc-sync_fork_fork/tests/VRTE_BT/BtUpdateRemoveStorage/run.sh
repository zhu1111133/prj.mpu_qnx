#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="BtUpdateRemoveStorage"
TEST_NAME_LC="btupdateremovestorage"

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

# ====================
# Test execution

MANIFEST_1_CONFIG_PATH="gen/manifest1/str_${TEST_NAME_LC}__SWCL_1_flatcfg.bin"
MANIFEST_2_CONFIG_PATH="gen/manifest2/str_${TEST_NAME_LC}__SWCL_1_flatcfg.bin"

# Run scenario 1 part 1
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtUpdateRemoveStorage.S1P1_StorageCreated" "S1Part1"
# Don't clean up so part 2 can do the check

# Run scenario 1 part 1
runBinaryTest ${TEST_NAME} ${MANIFEST_2_CONFIG_PATH} "BtUpdateRemoveStorage.S1P2_StorageRemoved" "S1Part2"
# Don't clean up so part 2 can do the check

# Clean up after running
cleanupBinaryTest ${TEST_NAME}
