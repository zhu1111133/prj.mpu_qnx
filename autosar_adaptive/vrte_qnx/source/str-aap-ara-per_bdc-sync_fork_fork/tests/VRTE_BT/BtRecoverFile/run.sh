#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="BtRecoverFile"
TEST_NAME_LC="btrecoverfile"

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
# Run scenarios 1 to 21
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverFile.*" "S1_to_S21"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 22
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverFileIsolated.*S22_*" "S22"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 23
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverFileIsolated.*S23_*" "S23"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 24
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverFileIsolated.*S24_*" "S24"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 25
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverFileIsolated.*S25_*" "S25"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 26
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverFileIsolated.*S26_*" "S26"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 27
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverFileIsolated.*S27_*" "S27"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 28
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverFileIsolated.*S28_*" "S28"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 29
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverFileIsolated.*S29_*" "S29"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# Run scenario 30
runBinaryTest ${TEST_NAME} ${MANIFEST_CONFIG_PATH} "BtRecoverFileIsolated.*S30_*" "S30"

# Clean up after running
cleanupBinaryTest ${TEST_NAME}
