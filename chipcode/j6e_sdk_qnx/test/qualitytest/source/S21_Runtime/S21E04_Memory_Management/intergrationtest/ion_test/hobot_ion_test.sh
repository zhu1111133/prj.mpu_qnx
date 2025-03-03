#!/bin/bash

case_type=$1
case_index=$2
test_time=$3

module_name="hobot_ion_test"

if lsmod | grep -Eq "^$module_name\s" ; then
    echo "${module_name} is loaded."
else
    echo "${module_name} is not loaded."
    insmod /app/testcase/S21_Runtime/S21E04_Memory_Management/bin/hobot_ion_test.ko
fi

echo "$case_type $case_index $test_time"

result=$(echo "$case_type $case_index $test_time" > /sys/kernel/debug/ion_test/ion-test-0;dmesg | tail -n 4 > ion_test.txt;cat ion_test.txt | grep PASS)
rm ion_test.txt
