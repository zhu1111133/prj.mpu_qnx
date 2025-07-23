#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="BtOpenFileReadWrite"
TEST_NAME_LC="btopenfilereadwrite"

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
# Run scenarios 1 to 20
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileReadWrite.*" "S1_to_S20"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 21
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileReadWriteIsolated.*S21_*" "S21"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 22
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileReadWriteIsolated.*S22_*" "S22"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 23
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileReadWriteIsolated.*S23_*" "S23"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 24
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileReadWriteIsolated.*S24_*" "S24"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 25
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileReadWriteIsolated.*S25_*" "S25"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 26
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileReadWriteIsolated.*S26_*" "S26"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 27
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileReadWriteIsolated.*S27_*" "S27"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 28
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileReadWriteIsolated.*S28_*" "S28"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 29
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileReadWriteIsolated.*S29_*" "S29"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 30
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileReadWriteIsolated.*S30_*" "S30"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 31
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileReadWriteIsolated.*S31_*" "S31"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 32
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtOpenFileReadWriteIsolated.*S32_*" "S32"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}
