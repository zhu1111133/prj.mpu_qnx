#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="BtGetCurrentFileStorageSize"
TEST_NAME_LC="btgetcurrentfilestoragesize"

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

MANIFEST_1_CONFIG_PATH="gen/manifest1/str_${TEST_NAME_LC}__SWCL_1_flatcfg.bin"
MANIFEST_2_CONFIG_PATH="gen/manifest2/str_${TEST_NAME_LC}__SWCL_1_flatcfg.bin"

# ====================
# Run the tests

# Exclude the parameterized tests and Scenario8 (split test)
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "-*S8P*" "S1_to_S7"

# Clean up after running non-parametrized tests
cleanupBinaryTest ${TEST_NAME}

# Run Scenario 8 which needs a restart of the app
# Part 1 using Manifest1
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtGetCurrentFileStorageSize.S8P1_FilledFsWBackup_Prepare" "S8Part1"
# Don't clean up so part 2 can create the backup

# Part 2 using Manifest2
runBinaryTest ${TEST_NAME} ${MANIFEST_2_CONFIG_PATH} "BtGetCurrentFileStorageSize.S8P2_FilledFsWBackup_CheckBackupCreated" "S8Part2"
# Don't clean up so part 3 can remove the backup

# Part 3 using Manifest2
runBinaryTest ${TEST_NAME} ${MANIFEST_2_CONFIG_PATH} "BtGetCurrentFileStorageSize.S8P3_FilledFsWBackup_CheckBackupRemoved" "S8Part3"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}
