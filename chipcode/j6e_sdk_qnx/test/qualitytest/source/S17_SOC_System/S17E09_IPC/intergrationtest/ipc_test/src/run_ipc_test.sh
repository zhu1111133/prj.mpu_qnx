#!/bin/bash

#help information
if test -z $1 || test $1 == '--help' || test $1 == '-h'
then
	echo 'ipc test case parameter:'
	echo '		case name'
	echo '		-h || --help , tool help information'
	exit 0
fi

module_name="hb_ipc_test"

if lsmod | grep -Eq "^$module_name\s" ; then
	echo "${module_name} is loaded."
else
	echo "${module_name} is not loaded."
	insmod /app/testcase/S17_SOC_System/S17E09_IPC/ipc_test/bin/hb_ipc_test.ko
fi

#parameter
bin_sysfs_path='/sys/kernel/hb-ipc-test/'
bin_sysfs_name='ping'
obj="$bin_sysfs_path$bin_sysfs_name"

#write command to obj
echo -n $1 > $obj

#read result form obj
cat $obj
