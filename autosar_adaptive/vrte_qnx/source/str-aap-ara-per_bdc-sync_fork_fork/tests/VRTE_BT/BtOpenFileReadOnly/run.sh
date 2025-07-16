#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="BtOpenFileReadOnly"
TEST_NAME_LC="btopenfilereadonly"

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

# =====================
# Run scenarios 1 to 11
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileReadOnly.*" "S1_to_S11"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 12
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileReadOnlyIsolated.*S12_*" "S12"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 13
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileReadOnlyIsolated.*S13_*" "S13"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 14
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileReadOnlyIsolated.*S14_*" "S14"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 15
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileReadOnlyIsolated.*S15_*" "S15"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}
