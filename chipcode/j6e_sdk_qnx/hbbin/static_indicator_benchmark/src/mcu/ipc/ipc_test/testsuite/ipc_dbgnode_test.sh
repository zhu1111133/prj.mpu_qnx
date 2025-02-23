#!/bin/bash

bputest='bpuipc'
bputime='time(200us)'
bpulen=${#bputime}

function test_result() {
	if [[ $1 != 0 ]]; then
		echo "IPC debug node test FAIL"
		exit 0
	fi
}

if [ "$1" == "$bputest" ]; then
	echo 1 > /sys/devices/system/bpu/bpu0/power_enable
	echo 1 > /sys/devices/system/bpu/bpu0/test
	test_ret=`dmesg | grep 'BPU Test Case(1) Pass, Use time' |  grep -oP 'time\((\d+)us\)' | tail -n 1`
	if test -z "$test_ret"; then
		echo "BPU IPC test FAIL"
		exit 0
	fi
	test_len=${#test_ret}
	if [[ $bputime > $test_ret ]] || [[ $bpulen > $test_len ]]; then
		echo "BPU IPC test PASS"
	else
		echo "BPU IPC test FAIL"
	fi
	exit 0
fi

cat /sys/devices/platform/soc/29f00000.mailbox0/mbox_tool
test_result $?
cat /sys/devices/platform/soc/29f01000.mailbox1/mbox_tool
test_result $?
echo "IPC debug node test PASS"