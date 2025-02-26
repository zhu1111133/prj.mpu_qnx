#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="BtGetFileInfo"
TEST_NAME_LC="btgetfileinfo"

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
# Run the tests

MANIFEST_1_CONFIG_PATH="gen/manifest1/str_${TEST_NAME_LC}__SWCL_1_flatcfg.bin"
MANIFEST_2_CONFIG_PATH="gen/manifest2/str_${TEST_NAME_LC}__SWCL_1_flatcfg.bin"
MANIFEST_3_CONFIG_PATH="gen/manifest3/str_${TEST_NAME_LC}__SWCL_1_flatcfg.bin"

# Run scenario 1
runBinaryTest ${TEST_NAME} ${MANIFEST_1_CONFIG_PATH} "BtGetFileInfo.S1*" "S1"
# Don't clean up so scenario 2 can do the check

# Run scenario 2
runBinaryTest ${TEST_NAME} ${MANIFEST_2_CONFIG_PATH} "BtGetFileInfo.S2*" "S2"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 3
runBinaryTest ${TEST_NAME} ${MANIFEST_2_CONFIG_PATH} "BtGetFileInfo.S3*" "S3"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 4
runBinaryTest ${TEST_NAME} ${MANIFEST_3_CONFIG_PATH} "BtGetFileInfo.S4*" "S4"

# Run scenario 5
runBinaryTest ${TEST_NAME} ${MANIFEST_3_CONFIG_PATH} "BtGetFileInfo.S5*" "S5"

# ====================
# Clean up after running
cleanupBinaryTest ${TEST_NAME}
