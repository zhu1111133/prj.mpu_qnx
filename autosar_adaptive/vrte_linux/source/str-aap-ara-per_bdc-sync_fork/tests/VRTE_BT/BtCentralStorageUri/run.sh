#!/bin/sh
# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# ====================
# Global definitions
TEST_NAME="BtCentralStorageUri"
TEST_NAME_LC="btcentralstorageuri"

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
# Test config paths
CONFIG_PATH_S1="gen/S1_InstalledFileStorages/str_${TEST_NAME_LC}__SWCL_1_flatcfg.bin"
CONFIG_PATH_S2="gen/S2_InstalledKeyValueStorages/str_${TEST_NAME_LC}__SWCL_1_flatcfg.bin"

# ====================
# Run the FS test
runBinaryTest ${TEST_NAME} ${CONFIG_PATH_S1} "*S1_InstalledFileStorages*" "S1_InstalledFileStorages"

# ====================
# Clean up after running
cleanupBinaryTest ${TEST_NAME}

# ====================
# Run the KVS test
runBinaryTest ${TEST_NAME} ${CONFIG_PATH_S2} "*S2_InstalledKeyValueStorages*" "S2_InstalledKeyValueStorages"

# ====================
# Clean up after running
cleanupBinaryTest ${TEST_NAME}
