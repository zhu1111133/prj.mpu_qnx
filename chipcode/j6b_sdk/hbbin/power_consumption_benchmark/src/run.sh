#!/bin/bash

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
PATH=$PATH:$SCRIPT_DIR/bin
export LD_LIBRARY_PATH="${SCRIPT_DIR}"/lib/:${LD_LIBRARY_PATH}
export BPU_BUF_GROUP=true

OUTPUT_DIR=$SCRIPT_DIR/output
mkdir -p $OUTPUT_DIR

run_time=28800

echo "$1" | [ -n "`sed -n '/^[0-9][0-9]*$/p'`" ]
if [ $? -eq 0 ] && [ $1 -gt 0 ]; then
	run_time=$1
fi

# $SCRIPT_DIR/monitor/monitor.sh -s

cd ${SCRIPT_DIR}/bpu && bash run.sh -r 80 &
cd ${SCRIPT_DIR}/codec && bash run.sh 10000000 10000000
cd ${SCRIPT_DIR}/cpu && bash run.sh 6 70 28800
cd ${SCRIPT_DIR}/gpu && bash run.sh
cd ${SCRIPT_DIR}/vdsp && bash run.sh 28800 60

sleep $run_time

# $SCRIPT_DIR/monitor/monitor.sh -e
