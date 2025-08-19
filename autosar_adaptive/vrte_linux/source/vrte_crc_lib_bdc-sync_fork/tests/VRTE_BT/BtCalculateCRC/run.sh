#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="BtCalculateCRC"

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
# Run the test
runBinaryTest ${TEST_NAME} "*CalculateCRC8" "CRC8"
runBinaryTest ${TEST_NAME} "*CalculateCRC8H2F" "CRC8H2F"
runBinaryTest ${TEST_NAME} "*CalculateCRC16" "CRC16"
runBinaryTest ${TEST_NAME} "*CalculateCRC32" "CRC32"
runBinaryTest ${TEST_NAME} "*CalculateCRC32P4" "CRC32P4"
runBinaryTest ${TEST_NAME} "*CalculateCRC64" "CRC64"

# ====================
# Clean up after running
cleanupBinaryTest ${TEST_NAME}
