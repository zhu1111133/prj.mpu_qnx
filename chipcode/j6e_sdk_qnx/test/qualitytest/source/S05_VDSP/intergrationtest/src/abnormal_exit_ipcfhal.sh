#!/bin/bash

#help information
if test -z $1 || test $1 == '--help' || test $1 == '-h'
then
	echo 'abnormal test case parameter:'
	echo '		$1--case name'
	echo '		$2--looptimes'
	echo '		-h || --help , tool help information'
	exit 0
fi

function check_process() {
	while [[ true ]]; do
		ps_hbvdspTest=`ps | grep hbvdspTest | grep -v grep `
		if [[ "${ps_hbvdspTest}x" == "x" ]]; then
			break
		fi
		killall hbvdspTest
		sleep 2
		echo "shell ps_hbvdspTest Program running is not finished"
	done
}

if test -z $2; then
	LOOPTIME=1
else
	LOOPTIME=$2
fi

echo "loop_times $LOOPTIME"
SECONDS=0
for i in $(seq 1 $LOOPTIME)
do
	echo "cur_loop_time $i"
	random_wait_time=$(($RANDOM % 5 + 3))
	echo "sleep time $random_wait_time(s)"
	check_process
	echo "/app/testcase/S05_VDSP/bin/hbvdspTest --gtest_filter=LibIpcfHalFunctionTest.$1 &"
	nohup /app/testcase/S05_VDSP/bin/hbvdspTest --gtest_filter=LibIpcfHalFunctionTest.$1 --test_time=8 > "/userdata/$1.log" 2>&1 &  
	sleep $random_wait_time
	echo "killall hbvdspTest"
	killall hbvdspTest
	RESULT=$(grep "Failure" "/userdata/$1.log" | head -n 1)
	if test -n "$RESULT"; then
		break
	fi
done
if test -z "$RESULT"; then
	echo "test result: PASS"
	rm "/userdata/$1.log"
else
	echo "test result: FAIL"
	echo "outfile: /userdata/$1.log"
fi
echo "Runtime: $SECONDS seconds"