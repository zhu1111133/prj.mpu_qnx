#!/bin/sh
# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
#
#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================

set -eux

test_name=$1
runs=${2:-1}

test_exists=false

quit() {
    kill -TERM $pid_qemu
}

help() {
    echo "Use this for each argument:"
    echo "test_name [mandatory] : the name of existing and built UT"
    echo "runs [optional;default=1] : how many times should the test be runned"
}

usage() {
    echo "Usage: $0 <test_name> <runs>"
    help
}

verify_args() {
    if [ "$runs" -lt 1 ]; then
        usage 
        exit 1
    fi
    if [ "$test_exists" = false ]; then
        echo "ERROR: Executable for test_name ${test_name} NOT FOUND! Maybe the test is not built?"
        usage
        exit 1
    fi
}

trap quit EXIT

cd _ut ; python3 ut_run.py --wait 1 --skipbatches 1 &
pid_qemu=$! # most recent pid that is for ut_run

sleep 40 # roughly sleep 40 seconds so give chance for QEMU to start

if [ -f "${HOME}/.ssh/known_hosts" ]; then
    ssh-keygen -f "${HOME}/.ssh/known_hosts" -R "[localhost]:2210" 2>&1 > /dev/null
fi

test_exists=$(sshpass -p 'root' ssh -o StrictHostKeyChecking=no -p 2210 root@localhost "find /opt/vrte/share/test/ut -name \"${test_name}\" | grep -c '^'")

if [ "$test_exists" -gt "0" ]; then
    test_exists=true
else
    test_exists=false
fi

verify_args
sshpass -p 'root' ssh -o StrictHostKeyChecking=no -p 2210 root@localhost "sh /opt/vrte/etc/run_ut_multiple_times.sh ${test_name} ${runs}"
eCode=$?

sshpass -p 'root' scp -q -o StrictHostKeyChecking=no -P 2210 root@localhost:/tmp/UT_reports.txt UTReports

quit
exit $eCode
