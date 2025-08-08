#!/bin/sh

killall hbvdspTest
num=$(date +%s%N)
random_wait_time=$((num % 10 + 1))

function check_process()
{
	while [[ true ]]; do
		ps_hbvdsp=`ps | grep hbvdspTest | grep -v grep `
		if [[ "${ps_hbvdsp}x" == "x" ]]; then
			break
		fi
		sleep 2
		echo "shell $1 Program running is not finished"
	done
}

echo "./hbvdspTest --gtest_filter=VdspExitTest.test_vdsp_exit &"
./hbvdspTest --gtest_filter=VdspExitTest.test_vdsp_exit &
echo "sleep time $i(s) = $random_wait_time"
sleep $random_wait_time
echo "killall hbvdspTest"
killall hbvdspTest
