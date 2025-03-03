#!/bin/sh
# @copyright 2021 Robert Bosch GmbH. All rights reserved.

ARGS=$*
if [[ "${VRTE_STR_TEST_FRAMEWORK}" != "1" ]]
then
    SCRIPT_DEPLOY_PATH=${0%/*}
else
    # in test framework this file is sourced and not executed
    # the original deploy path of file is not obtained rather the script which has sourced in this file
    # in test framework the working dir is changed to where this script is present
    SCRIPT_DEPLOY_PATH=$(pwd)
fi
TEST_DEPLOY_PATH=/opt/vrte/dynamic/str-bnchmrk
APP_NAME=persistency_benchmark

# goto the configured path and setup the initial db files
mkdir -p ${TEST_DEPLOY_PATH}
# if the script and test deploy path is different then copy the test binary
if [ "${SCRIPT_DEPLOY_PATH}" != "${TEST_DEPLOY_PATH}" ] ; then
    cp -f ${SCRIPT_DEPLOY_PATH}/${APP_NAME} ${TEST_DEPLOY_PATH}
fi

# setup the process id
export PROCESSIDENTIFIER="proc_StrBenchmark"

# check the special variable to detect if it is running test framework or stand alone
if [ "${VRTE_STR_TEST_FRAMEWORK}" != "1" ]
then
    echo "The special variable VRTE_STR_TEST_FRAMEWORK:${VRTE_STR_TEST_FRAMEWORK}, value is not 1."
    echo "This indicates the helper scripts might not be present. Making the test fails"
fi

# Try sourcing the helper functions
{
    . /test/test_setup_launch-lib.sh
} || {
    # unable to source the helper lib scripts 
    echo "Unable to source the needed helper script \"test_setup_launch-lib.sh\", exiting..."
    exit 1;
}

# copy the ecucfg data file to default path
CopyEcucfgToDefaultPath ${SCRIPT_DEPLOY_PATH}/STR_proc_StrBenchmark__SWCL_1_nodeData.ecucfg ${PROCESSIDENTIFIER}
# delete the version info
DeleteVersionInfo ${PROCESSIDENTIFIER}
# set the executable version
SetExecVersion "1.0.0-0"
