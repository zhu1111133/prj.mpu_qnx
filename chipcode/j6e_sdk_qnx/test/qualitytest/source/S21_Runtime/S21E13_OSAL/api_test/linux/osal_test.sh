#!/bin/sh

echo "run OSAL test script, will take 15 seconds"

insmod /app/testcase/S21_Runtime/S21E13_OSAL/bin/osal_test.ko
sleep 1

result=`cat /sys/module/osal_test/parameters/failed_num`

rmmod osal_test
if [ $result -eq 0 ];then
	echo "osal_test: OSAL test all success"
	exit 0

else
	echo "osal_test: OSAL test failed num $result"
	exit 1
fi
