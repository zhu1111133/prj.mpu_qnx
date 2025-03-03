#!/bin/bash

case_type=$1
case_index=$2
test_time=$3

module_name="hobot_smmu_test"

if lsmod | grep -Eq "^$module_name\s" ; then
    echo "${module_name} is loaded."
else
    echo "${module_name} is not loaded."
    insmod /app/testcase/S17_SOC_System/S17E08_SMMU/bin/hobot_smmu_test.ko
fi

echo "$case_type $case_index $test_time"

result=$(dmesg -C;echo "$case_type $case_index $test_time" > /sys/kernel/debug/smmu_test/smmu-test-0;dmesg | grep PASS)
