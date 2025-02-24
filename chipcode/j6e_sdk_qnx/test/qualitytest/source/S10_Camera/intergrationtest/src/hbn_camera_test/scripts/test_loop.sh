#!/bin/bash
test_cnt=0
test_num=$1

for (( i=1; i<=test_num; i++ )); do
	if [ "$test_pipe" -eq 11 ]; then
		/app/testcase/S10_Camera/testsuite/scripts/poc_test_recov.sh -t=0 -r=30 -f=1 -p=11 -l=2
	elif [ "$p_pipeline_num" -eq 4 ]; then
		if [ "$test_index" -eq 0 ]; then
			/app/testcase/S10_Camera/testsuite/scripts/poc_test_recov.sh -t=0 -r=30 -f=1 -p=4 -l=2
		elif [ "$test_index" -eq 1 ]; then
			/app/testcase/S10_Camera/testsuite/scripts/poc_test_recov.sh -t=0 -r=30 -f=1 -i=4 -p=4 -l=2
		fi
	fi
	result=$?
	if [ "$result" -eq 0 ]; then
		echo "@@@@@@@@@@$testcase test_cnt: $test_cnt"
		((test_cnt++))
	else
		echo "@@@@@@@@@$ Fail: testcase test_cnt: $test_cnt"
		exit 1
	fi
	sleep 2
done

