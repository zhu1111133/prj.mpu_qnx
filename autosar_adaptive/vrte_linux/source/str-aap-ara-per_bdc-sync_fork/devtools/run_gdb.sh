#!/bin/bash

###############################################################################################################################################
# Builds a file containing GDB commands to give to the --command flag, and then starts gdb with the command file.
#
# The file's contents are expected to look something like this (example for BtGetChar):
###############################################################################################################################################
# target qnx localhost:8010
#
# set nto-inherit-env 0
# set sysroot /home/kya1yok2/.conan/data/qnx-sdk/7.1.0-platform-20210215-v1/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31/target/qnx7/x86_64
# set solib-search-path _bt_fs_extra/lib/:/home/kya1yok2/.conan/data/log-framework-if/1.3.3/vrte-ci/stable/package/e873383e20f1bc1ce2081743525107375f5c0eb2/lib:/home/kya1yok2/.conan/data/vrte_crc_lib/2.0.6/vrte-ci/stable/package/00d3f2f7b29d871dab71113db276510ff516924e/lib/:/home/kya1yok2/.conan/data/core-types/1.3.8/vrte-ci/stable/package/ede295574d063062675e9b722581ba7e5d840a0b/lib/:/home/kya1yok2/.conan/data/exm-executionclient-lib/2.0.16/vrte-ci/stable/package/67109dd2a9ced9eed6b483a693ef0687f114e0fa/lib/:/home/kya1yok2/.conan/data/safe-json-parser-lib/2.2.3/vrte-ci/stable/package/7ca2bb01242d484a6a339bab012b8129ddaf8196/lib/:/home/kya1yok2/.conan/data/log-framework-core/1.3.3/vrte-ci/stable/package/769a45f55aa1e2167d801e6fa636da3af881ac49/lib/:/home/kya1yok2/.conan/data/flatcfg-lib/3.0.5/vrte-ci/stable/package/335f067141e28dea3a83470c004ffa328a4f884c/lib/
# set env PROCESSIDENTIFIER=btgetchar
# set env LD_LIBRARY_PATH=/usr/lib:/lib:/opt/vrte/lib
# file _bt_fs_extra/VRTE_BT/BtGetChar/BtGetChar
# set nto-executable /opt/vrte/VRTE_BT/BtGetChar/BtGetChar
#
# set environment PROCESSIDENTIFIER = btgetchar
# set environment ECUCFG_ENV_VAR_ROOTFOLDER = /opt/vrte/apps/BtGetChar/etc/ecu-cfg
# set environment EXECUTABLE_VERSION = 1.0.0-0
#
# set args /opt/vrte/VRTE_BT/BtGetChar/gen/manifest1/flatc/STR_btgetchar__SWCL_1_flatcfg.bin
###############################################################################################################################################

###############################################################################################################################################
#
#       USAGE
#
#       To start GDB for a specific test with this script, run from the str-aap-ara-per repository:
#           ./devtools/run_gdb.sh [TEST_TYPE] [TEST_NAME] [GTEST_FILTER] [MANIFEST_NAME]
#
#       TEST_TYPE       -   type of the test [bt|ut|ct]
#       TEST_NAME       -   name of the test
#       GTEST_FILTER    -   [optional] gtest filter to use for the test run
#       MANIFEST_NAME   -   [optional] name of the manifest folder to use, usually "manifest1", "manifest2", ...
#
#       e.g.
#           ./devtools/run_gdb.sh bt BtGetChar
#       or
#           ./devtools/run_gdb.sh bt BtGetCurrentKeyValueStorageSize "-*S8P*" manifest1
#       or
#           ./devtools/run_gdb.sh ut AraPerApi_UT
#
#       Most BTs only have one manifest, so MANIFEST_NAME does not need to be passed as a parameter. At the moment of writing this script,
#       there are no BTs that have multiple manifests, but don't require a gtest filter to run.
#
#       NOTE:
#           In order for gdb to be able to run for the QNX target, the correct test image must be running
###############################################################################################################################################

RED_COLOUR='\033[0;31m' # Red colour for echo
YELLOW_COLOUR='\033[1;33m' # Yellow colour for echo
NO_COLOUR='\033[0m' # Colour reset for echo

# Initial checks
###############################################################################################################################################

# Check that we're executing the script from the str-aap-ara-per repository's directory
if [ $(basename "$PWD") != "str-aap-ara-per" ]; then
    echo -e "${RED_COLOUR}[ERROR] Please run from str-aap-ara-per directory${NO_COLOUR}"
    exit 1
fi

# Check that we've got some arguments
if [[ $# -eq 0 ]] ; then
    echo -e "${RED_COLOUR}[ERROR] Missing mandatory arguments${NO_COLOUR}"
    exit 1
fi

# Check that the test type is correct and the test exists
if  [[ "${1}" =~ ^(bt|Bt|BT)$ ]]; then
    TEST_TYPE="bt"
    TEST_DIR_PATH="VRTE_BT"
elif  [[ "${1}" =~ ^(ut|Ut|UT)$ ]]; then
    TEST_TYPE="ut"
    TEST_DIR_PATH="VRTE_UT"
elif  [[ "${1}" =~ ^(ct|sct|Ct|Sct|CT|SCT)$ ]]; then
    TEST_DIR_PATH="VRTE_SCT"
    TEST_TYPE="ct"
else
    echo -e "${RED_COLOUR}[ERROR] Invalid test type '${1}', expected bt|ut|sct${NO_COLOUR}"
fi

# Check that the given test exists
if [ ! -d "./_${TEST_TYPE}_fs_extra/${TEST_DIR_PATH}/${2}" ]; then
    echo -e "${RED_COLOUR}[ERROR] Could not find test directory _${TEST_TYPE}_fs_extra/${TEST_DIR_PATH}/${2}${NO_COLOUR}"
    exit 1
fi

# Check that the file ./_tools/target_test_image/conaninfo.txt exists
if [ ! -f "./_tools/target_test_image/conaninfo.txt" ]; then
    echo -e "${RED_COLOUR}[ERROR] Could not find ./_tools/target_test_image/conaninfo.txt${NO_COLOUR}"
    echo -e "${RED_COLOUR}       Is the test image set up and running?${NO_COLOUR}"
    exit 1
fi

# Constant variables
###############################################################################################################################################
COMMANDS_FILE="./.gdb-commands" # Relative path to the gdb commands file

# Prefix to run commands on target via SSH
SSH_COMMAND_PREFIX="sshpass -p root ssh -o StrictHostKeyChecking=no -p 2210 root@localhost"

# Parameters passed when script is executed
TEST_NAME=${2} # test name given as the first argument
TEST_NAME_LOWERCASE="${TEST_NAME,,}"
GTEST_FILTER=${3} # gtest filter to use for test execution
MANIFEST_NAME=${4} # manifest name to use for finding the correct manifest directory (BT only)

# Path to conan's data file
CONAN_DATA_PATH="${HOME}/.conan/data"


# Setup
###############################################################################################################################################
# Remove existing commands file in case it was left behind
rm ${COMMANDS_FILE} 2> /dev/null

if [[ "${TEST_TYPE}" = "bt" ]]; then
    # Flatcfg config file source and destination paths on the target
    CFG_FILE_SOURCE_PATH="/opt/vrte/VRTE_BT/${TEST_NAME}/gen"
    CFG_FILE_NAME="str_${TEST_NAME_LOWERCASE}__SWCL_1_flatcfg.bin"
    CFG_FILE_DESTINATION_PATH="/opt/vrte/apps/${TEST_NAME}/etc/ecu-cfg/"

    # The flatcfg binary files are automatically deleted after BT runs from their temporary storage location.
    # We need to copy them from the BT directory to the ecucfg root folder, if the test has manifest files
    HOST_GEN_DIR="./_bt_fs_extra/VRTE_BT/${TEST_NAME}/gen" # flatcfg binary "gen" dir on host for the BT being executed
    if [ -d "${HOST_GEN_DIR}" ]; then
        # Make sure destination path exists
        ${SSH_COMMAND_PREFIX} "mkdir -p ${CFG_FILE_DESTINATION_PATH}"

        # The "gen" directory exists, check for manifests in it
        if [ -f "${HOST_GEN_DIR}/${CFG_FILE_NAME}" ]; then
            #The config file is directly under "gen", so we only have one manifest and we can copy it to the target image
            ${SSH_COMMAND_PREFIX} "cp ${CFG_FILE_SOURCE_PATH}/${CFG_FILE_NAME} ${CFG_FILE_DESTINATION_PATH}"

            # Print a warning if the user passed a MANIFEST_NAME argument, but there's only one manifest option
            if [ "${MANIFEST_NAME}" != "" ]; then
                echo -e "${YELLOW_COLOUR}[WARNING] MANIFEST_NAME=${MANIFEST_NAME} passed as argument, but BT ${TEST_NAME} only has one manifest. Ignoring MANIFEST_NAME...${NO_COLOUR}"
            fi
        else
            # Check that user gave a MANIFEST_NAME argument to choose the correct manifest
            if [ "${MANIFEST_NAME}" = "" ]; then
                echo -e "${RED_COLOUR}[ERROR] Multiple manifests found, but no MANIFEST_NAME arg passed${NO_COLOUR}"
                exit 1
            fi

            # Check that the given manifest exists
            if [ ! -d "${HOST_GEN_DIR}/${MANIFEST_NAME}" ]; then
                echo -e "${RED_COLOUR}[ERROR] No manifest with name '${MANIFEST_NAME}' found in path '${HOST_GEN_DIR}/'${NO_COLOUR}"
                exit 1
            fi

            # Copy the manifest file to the target image
            ${SSH_COMMAND_PREFIX} "cp ${CFG_FILE_SOURCE_PATH}/${MANIFEST_NAME}/${CFG_FILE_NAME} ${CFG_FILE_DESTINATION_PATH}"
        fi
    fi
fi

# Activate the QNX environment
source activate.sh

# Build the commands file
###############################################################################################################################################
echo "target qnx localhost:8010" >> ${COMMANDS_FILE}
echo "" >> ${COMMANDS_FILE}
echo "set nto-inherit-env 0" >> ${COMMANDS_FILE}
echo "set sysroot ${QNX_TARGET}/x86_64" >> ${COMMANDS_FILE}

# Shared library search path to append libdirs of dependencies to. Used for the solib-search-path command
SOLIB_SEARCH_PATH="_${TEST_TYPE}_fs_extra/lib/"

# Dependent libraries whose libdirs need to be given to solib-search-path
libraries=(
    "log-framework-if"
    "vrte_crc_lib"
    "core-types"
    "exm-executionclient-lib"
    "safe-json-parser-lib"
    "log-framework-core"
    "flatcfg-lib"
    "googletest-vrte"
)
for LIB_NAME in ${libraries[@]}; do
    # For each library, find the "full requires" value where we can get the version and git hash from
    # Example string: "core-types/1.3.8@vrte-ci/stable:ede295574d063062675e9b722581ba7e5d840a0b"
    LIB_STRING=$(awk "/${LIB_NAME}/&&/stable/{print}" ./_tools/target_test_image/conaninfo.txt | xargs)

    # Parse library version number from the above string
    # For example, from the above example string, we'd get: "1.3.8"
    LIB_VERSION=${LIB_STRING#*/}    # remove prefix up to first "/" (included)
    LIB_VERSION=${LIB_VERSION%@*}   # remove suffix after "@" (included)

    # Parse library git hash from the above string
    # For example, from the above example string, we'd get: "ede295574d063062675e9b722581ba7e5d840a0b"
    LIB_GIT_HASH=${LIB_STRING#*:}   # remove prefix up to first ":" (included)

    # Build the libdir path for the library and append it to SOLIB_SEARCH_PATH
    SOLIB_SEARCH_PATH+=":${CONAN_DATA_PATH}/${LIB_NAME}/${LIB_VERSION}/vrte-ci/stable/package/${LIB_GIT_HASH}/lib/"
done

echo "set solib-search-path ${SOLIB_SEARCH_PATH}" >> ${COMMANDS_FILE}

echo "set env LD_LIBRARY_PATH=/usr/lib:/lib:/opt/vrte/lib" >> ${COMMANDS_FILE}

echo "file _${TEST_TYPE}_fs_extra/${TEST_DIR_PATH}/${TEST_NAME}/${TEST_NAME}" >> ${COMMANDS_FILE}
echo "set nto-executable /opt/vrte/${TEST_DIR_PATH}/${TEST_NAME}/${TEST_NAME}" >> ${COMMANDS_FILE}

# BT specific section
if [[ "${TEST_TYPE}" = "bt" ]]; then
    echo "set env PROCESSIDENTIFIER=${TEST_NAME}" >> ${COMMANDS_FILE}
    echo "set env ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/apps/${TEST_NAME}/etc/ecu-cfg" >> ${COMMANDS_FILE}
    echo "" >> ${COMMANDS_FILE}
    echo "set environment PROCESSIDENTIFIER = ${TEST_NAME}" >> ${COMMANDS_FILE}
    echo "set environment ECUCFG_ENV_VAR_ROOTFOLDER = /opt/vrte/apps/${TEST_NAME}/etc/ecu-cfg" >> ${COMMANDS_FILE}
    echo "set environment EXECUTABLE_VERSION = 1.0.0-0" >> ${COMMANDS_FILE}
fi

echo "" >> ${COMMANDS_FILE}

# If GTEST_FILTER has been given, add the filter in the arguments
if [ "${GTEST_FILTER}" != "" ]; then
    echo "set args --gtest_filter=${GTEST_FILTER}" >> ${COMMANDS_FILE}
    echo "" >> ${COMMANDS_FILE}
fi

# Run GDB
###############################################################################################################################################

# Run GDB with the commands
${QNX_HOST}/usr/bin/ntox86_64-gdb --command=${COMMANDS_FILE}


# Cleanup
###############################################################################################################################################

# Cleanup the commands file
rm ${COMMANDS_FILE}

# Cleanup the copied files on target
${SSH_COMMAND_PREFIX} "rm -rf /opt/vrte/apps/${TEST_NAME}"