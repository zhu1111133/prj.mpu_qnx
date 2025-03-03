#!/bin/bash

count=0
maxcount=$1
echo "=== hbvdsp_acore_lib_exit_test.sh stress maxcount=$maxcount ==="

while true ; do
	min=1
	max=8
	num=$(date +1%N)
	rnum=$(($num%$max+$min))
	testcase=$rnum
	
	let count+=1
	echo "============== hbvdsp_acore_lib_exit_test.sh stress count=$count maxcount=$maxcount==================="
	if (( $count > $maxcount));then
		break
	fi
	bash /app/testcase/S05_VDSP/testsuite/hbvdsp_acore_lib_exit_test.sh $testcase q8sample
	if [ $? -ne 0 ]; then
		echo "hbvdsp_acore_lib_exit_test.sh testcase-$testcase failed."
		break
	fi
	sleep 1
done
ps aux | grep hbvdspTest | awk '{print $2}' | xargs kill -9