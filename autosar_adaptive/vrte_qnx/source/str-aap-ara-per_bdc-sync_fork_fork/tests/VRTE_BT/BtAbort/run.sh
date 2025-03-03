#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="BtAbort"
TEST_NAME_LC="btabort"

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
CONFIG_PATH="gen/str_${TEST_NAME_LC}__SWCL_1_flatcfg.bin"

# ====================
# Run StandAlone tests
runBinaryTest ${TEST_NAME} ${CONFIG_PATH} "BtAbortStandAlone.*" "StandAlone"

# ======================
# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# ===========================
# Run key value storage tests
runBinaryTest ${TEST_NAME} ${CONFIG_PATH} "BtAbortKVS.*" "KVS"

# ======================
# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# =======================
# Run file storage tests
runBinaryTest ${TEST_NAME} ${CONFIG_PATH} "BtAbortFS.*" "FS"

# ======================
# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# =======================
# Run read accessor tests
runBinaryTest ${TEST_NAME} ${CONFIG_PATH} "BtAbortReadAccessor.*" "ReadAccessor"

# ======================
# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# =======================
# Run read write tests
runBinaryTest ${TEST_NAME} ${CONFIG_PATH} "BtAbortReadWriteAccessor.*" "ReadWriteAccessor"

# ======================
# Clean up after running
cleanupBinaryTest ${TEST_NAME}
