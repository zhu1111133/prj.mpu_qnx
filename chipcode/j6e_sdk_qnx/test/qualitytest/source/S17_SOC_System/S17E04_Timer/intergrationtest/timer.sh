#!/bin/bash

insmod /app/testcase/S17_SOC_System/S17E04_Timer/script/timer.ko
sleep 1
dmesg | grep "hrtimer_example: Timer callback function called"

if [ $? -eq 0 ]; then
    echo "time test success"
else
    echo "time test failed"
    exit 1
fi

cat /sys/devices/system/clocksource/clocksource0/current_clocksource | grep "arch_sys_counter"

if [ $? -eq 0 ]; then
    echo "time test success"
else
    echo "time test failed"
    exit 1
fi

exit 0