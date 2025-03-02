#!/bin/bash
function clear_log()
{
	dmesg -C
	logcat -c
}
res=0
log_path="/userdata/log_check/"
file_name="$1.log"
function check_log()
{
	logcat -d | grep 'error\|fail'
	if [ "$?" -eq "0" ]; then
		let res++
	fi
	dmesg | grep 'error\|fail'
	if [ "$?" -eq "0" ]; then
		let res++
	fi
}

function save_log()
{
	if [ ! -d $log_path ];then
		mkdir -p $log_path
	fi
	dmesg > ${log_path}${file_name}
	logcat -d >> ${log_path}${file_name}
}

clear_log
/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh $@
if [ "$?" -ne "0" ]; then
	let res++
fi
check_log
if [ $res -ne "0" ];then
	save_log
	exit 1
else
	exit 0
fi
