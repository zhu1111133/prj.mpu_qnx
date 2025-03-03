#!/bin/bash

echo 1 >/sys/devices/system/bpu/bpu0/power_enable


fatal_0=`grep "========= Register dump  =========" -r /log/bpu/message | wc | awk '{print $1}'`

echo 7 >/sys/devices/system/bpu/bpu0/test
sleep 5

fatal_1=`grep "========= Register dump  =========" -r /log/bpu/message | wc | awk '{print $1}'`

if [ $fatal_1 -gt $fatal_0 ]; then
    echo "bpu fw fault test PASS"
else
    echo "bpu fw fault test FAIL"
fi

echo 0 >/sys/devices/system/bpu/bpu0/power_enable


exit 0

