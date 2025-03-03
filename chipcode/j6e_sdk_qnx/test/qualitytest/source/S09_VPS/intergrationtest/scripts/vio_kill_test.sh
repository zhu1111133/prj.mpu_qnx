#!/bin/sh

ret=0
vio_kill_cnt=0

if [ $2 ];then
	vio_kill_cnt=$2
fi

for i in $(seq 0 $vio_kill_cnt)
do
	echo "===================================== Begin kill test $i"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh $1 &
	sleep 3
	killall vpm_gtest
	sleep 2
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh $1
	ret=$?
	if [[ $ret -ne 0 ]];then
		echo "===================================== FAIL !!!"
		exit 1
	else
		echo "===================================== PASS !!!"
	fi

done
exit 0

