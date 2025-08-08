#!/bin/bash

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
PATH=$PATH:$SCRIPT_DIR/bin

OUTPUT_DIR=$SCRIPT_DIR/output
mkdir -p $OUTPUT_DIR

run_core=$1
run_payload=$2
run_time=$3

if [ x"$run_core" != x"" ]; then
	echo "$run_core" | [ -n "`sed -n '/^[0-9][0-9]*$/p'`" ]
	if ! [ $? -eq 0 ] || [ $run_core -lt 1 ] || [ $run_core -gt 6 ]; then
		echo "Invalid run_core: $run_core, which should in [1, 6]"
		exit 1
	fi
fi

if [ x"$run_payload" != x"" ]; then
	echo "$run_payload" | [ -n "`sed -n '/^[0-9][0-9]*$/p'`" ]
	if ! [ $? -eq 0 ] || [ $run_payload -lt 50 ] || [ $run_payload -gt 100 ]; then
		echo "Invalid run_payload: $run_payload, which should in [50, 100]"
		exit 1
	fi
fi

if [ x"$run_time" != x"" ]; then
	echo "$run_time" | [ -n "`sed -n '/^[0-9][0-9]*$/p'`" ]
	if ! [ $? -eq 0 ] || [ $run_time -lt 1 ]; then
		echo "Invalid run_time: $run_time, which should be > 0"
		exit 1
	fi
fi

# bash $SCRIPT_DIR/../monitor/monitor_cpu.sh -s &

on -p1 cpuloadgen $* >> $OUTPUT_DIR/data &
