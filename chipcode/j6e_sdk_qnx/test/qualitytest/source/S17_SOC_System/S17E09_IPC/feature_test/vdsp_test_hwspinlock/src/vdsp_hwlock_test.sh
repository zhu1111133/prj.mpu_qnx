#!/bin/bash

#help information
if test -z $1 || test $1 == '--help' || test $1 == '-h'
then
	echo 'hwspinlock test case parameter:'
	echo '		case name'
	echo '		-h || --help , tool help information'
	exit 0
fi

module_name="hb_hwspinlock_test"

if lsmod | grep -Eq "^$module_name\s" ; then
	echo "${module_name} is loaded."
else
	echo "${module_name} is not loaded."
	insmod /app/testcase/S17_SOC_System/S17E09_IPC/hwspinlock_test/bin/hb_hwspinlock_test.ko
fi

#parameter
bin_sysfs_path='/sys/kernel/hb-hwlock-test/'
bin_sysfs_name='ping'
obj="$bin_sysfs_path$bin_sysfs_name"

param_name='param'
param_obj="$bin_sysfs_path$param_name"

vdsp_path='/app/testcase/S05_VDSP/testsuite'
vdsp_name='q8sample'

#test param
runtime='5'
period='10'
length='128'

if test -z $2
then
	echo "--runtime ${runtime}"
	echo "--period ${period}"
	echo "--length ${length}"
elif	test $2 == '--runtime' && test -n $3
then
	runtime=$3
elif	test $2 == '--period' && test -n $3
then
	period=$3
elif	test $2 == '--length' && test -n $3
then
	length=$3
else
	echo 'param syntax error'
fi

if test -z $4
then
	echo "--runtime ${runtime}"
	echo "--period ${period}"
	echo "--length ${length}"
elif	test $4 == '--runtime' && test -n $5
then
	runtime=$5
elif	test $4 == '--period' && test -n $5
then
	period=$5
elif	test $4 == '--length' && test -n $5
then
	length=$5
else
	echo 'param syntax error'
fi

if test -z $6
then
	echo "--runtime ${runtime}"
	echo "--period ${period}"
	echo "--length ${length}"
elif	test $6 == '--runtime' && test -n $7
then
	runtime=$7
elif	test $6 == '--period' && test -n $7
then
	period=$7
elif	test $6 == '--length' && test -n $7
then
	length=$7
else
	echo 'param syntax error'
fi

#write param to param_obj
echo -n "--runtime ${runtime}" > $param_obj
echo -n "--period ${period}" > $param_obj
echo -n "--length ${length}" > $param_obj
#read result form param_obj
cat $param_obj

echo -n $vdsp_path > /sys/module/firmware_class/parameters/path
echo $vdsp_name > /sys/class/remoteproc/remoteproc1/firmware
echo start > /sys/class/remoteproc/remoteproc1/state
sleep 2

#write command to obj
echo -n $1 > $obj
#read result form obj
cat $obj

sleep 2
echo stop > /sys/class/remoteproc/remoteproc1/state

# Z:\test_J6_0510_Acore\out\debug-gcc_11.4-64\target\deploy\app\testcase\S17_SOC_System\S17E09_IPC\hwspinlock_test\bin

# echo -n "/app/testcase/S05_VDSP/testsuite" > /sys/module/firmware_class/parameters/path
# echo q8sample > /sys/class/remoteproc/remoteproc1/firmware
# echo start > /sys/class/remoteproc/remoteproc1/state

# echo -n hwspinlock_test_rely_cpu_vdsp_mul_kthread > /sys/kernel/hb-hwlock-test/ping

# /app/testcase/S17_SOC_System/S17E09_IPC/hwspinlock_test/testsuite/vdsp_hwlock_test.sh hwspinlock_test_rely_cpu_vdsp_mul_id_24h