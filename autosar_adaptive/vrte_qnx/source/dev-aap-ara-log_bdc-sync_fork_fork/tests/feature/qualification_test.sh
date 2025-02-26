#!/bin/sh
set -eu

################################################################################
# This software has been developed by Advanced Driver Information Technology.
# Copyright(c) 2021 Advanced Driver Information Technology GmbH,
# Advanced Driver Information Technology Corporation, Robert Bosch GmbH,
# Robert Bosch Car Multimedia GmbH and DENSO Corporation.
# All rights reserved.
################################################################################

################################################################################
# File:        qualification_test.sh
#
# Description: Qualification test script to invoke and execute featureTest
#              automatically
################################################################################

################################################################################
# Function:    usage
#
# Description: Print usage of this script
################################################################################
usage() {
    cat <<EOM
Usage: ./qualification_test.sh [OPTION]
  -i iteration  How many iterations the test should have
  -r            Receive log messages via dlt-receive
                This shall be used when kRemote is set to log mode
  -h            Print usage
EOM

    exit 2
}

################################################################################
# Function:    get_pid
#
# Description: Get process ID of argument 1. If not exists, return 1
################################################################################
get_pid() {
    if [ "$(uname)" = "QNX" ]; then
        PID=$(slay -p "$1" || true)
    else
        PID=$(pgrep -f "$1")
    fi

    if [ "x$PID" = "x" ]; then
        echo 1
    else
        echo $PID
    fi
}

################################################################################
# Function:    start_test
#
# Description: Execute featureTest with option argument 1.
#              1. Start dlt-receive commandline tool to receive logs from
#                 featureTest
#              2. Start featureTest binary with given option
#              3. Loop for $ITERATION times to verify if each of them
#                 repeatedly produces the expected result (default: 10)
#              4. Stop dlt-receive
#              The test results can be found in
#              - $TEST_FILE (stdout output from featureTest including
#                iteration count)
#              - $TEST_DLT (dlt-receive output)
################################################################################
start_test () {
    set -eu

    TEST_ARG=$1
    TEST_FILE=$1.txt
    TEST_DLT=$1.dlt
    loopCnt=0

    echo Start $TEST_ARG

    # Remove old files
    rm -f $TEST_FILE $TEST_DLT

    # Start dlt-receive
    if [ "${REMOTE}" = true ]; then
        $DLT_RECEIVE -a -o $TEST_DLT localhost > /dev/null &

        while [ ! -f $TEST_DLT ]; do sleep $SLEEP_TIME; done

        DLT_RECEIVE_PID=$(get_pid dlt-receive)
        if [ "$DLT_RECEIVE_PID" = "1" ]; then
            echo "dlt-receive failed to start!"
            exit 1
        fi
    fi

    while [ $loopCnt -lt $ITERATION ]
    do
        echo >> $TEST_FILE
        echo loop nr: $loopCnt
        echo loop nr: $loopCnt >> $TEST_FILE
        echo >> $TEST_FILE

        loopCnt=$((loopCnt+1))

        sync
        sleep $SLEEP_TIME
        sync
        # Start feature test
        $FEATURETEST --$TEST_ARG >> $TEST_FILE
    done

    # Stop dlt-receive
    sync
    sleep $SLEEP_TIME
    sync
    if [ "${REMOTE}" = true ]; then
        kill $DLT_RECEIVE_PID
    fi
}


################################################################################
# Main
################################################################################

SLEEP_TIME=0.1
ITERATION=10
REMOTE=false
DLT_RECEIVE=${DLT_RECEIVE_PATH:-"./dlt-receive"}
FEATURETEST=${FEATURETEST_PATH:-"./featureTest"}

# Read options
while getopts i:rh OPT
do
    case "${OPT}" in
        i) ITERATION="$OPTARG";;
        r) REMOTE=true;;
        h) usage;;
    esac
done

# Verify if necessary binaries are existing in the same folder and have execute
# permission
if [ "${REMOTE}" = true ]; then
    if [ ! -e "$DLT_RECEIVE" ]; then
        echo "$DLT_RECEIVE is missing!"
        exit 1
    elif [ ! -x "$DLT_RECEIVE" ]; then
        echo "$DLT_RECEIVE does not have execute permission!"
        exit 1
    fi
fi

if [ ! -e "$FEATURETEST" ]; then
    echo "$FEATURETEST is missing!"
    exit 1
elif [ ! -x "$FEATURETEST" ]; then
    echo "$FEATURETEST does not have execute permission!"
    exit 1
fi

# Verify if rb-dltd is running
RB_DLTD_PID=$(get_pid rb-dltd)
if [ "$RB_DLTD_PID" = 1 ]; then
    echo "Start rb-dltd before running this script!"
    exit 1
fi

# Cleanup
rm -f *.dlt

# Start featureTest with options
export PROCESSIDENTIFIER="rb_dm"
export ECUCFG_ENV_VAR_ROOTFOLDER="console/rb_dm/"
start_test testFeature
start_test testLoglevel
start_test testLogger
start_test testPerformance
start_test testPerformanceDLTdirect
#start_test testThroughput    # Commenting out since the function is empty
# start_test testConcurrency  // See Concurrency_BT
export LOGTRACELOGMODE=file #TODO: add ecucfg with file mode
export ECUCFG_ENV_VAR_ROOTFOLDER="file/rb_dm/"
start_test testLoggingFile
