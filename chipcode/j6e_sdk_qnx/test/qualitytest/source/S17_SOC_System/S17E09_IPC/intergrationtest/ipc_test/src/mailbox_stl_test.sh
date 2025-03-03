#!/bin/bash
testcase=stl_service
if test -z $1; then
        bist=''
else
        bist='true'
fi

PID=`pidof ${testcase}`
if [ "$PID" ]; then
    echo "${testcase} pid:$PID is running, no need to start again."
else
    echo "${testcase} is not running, start now."
    stl_service&
    sleep 2
    PID=`pidof ${testcase}`
    echo "${testcase} pid:$PID test have been started."
    sleep 10
fi

if test -n "$bist"; then
    bist_ret0=`grep 'Stl(module_id: 494) run the selfcheck case successfully' $(ls /log/kernel/message* /log/kernel/archive/J6x_Kernel-*$(cat /log/reset_count.txt)-*) -n`
    bist_ret1=`grep 'Stl(module_id: 495) run the selfcheck case successfully' $(ls /log/kernel/message* /log/kernel/archive/J6x_Kernel-*$(cat /log/reset_count.txt)-*) -n`
    if test -z "$bist_ret0" || test -z "$bist_ret1"; then
        echo "mailbox stl bist test FAIL"
        exit 1
    else
        echo "mailbox stl bist test PASS"
        exit 0
    fi
fi

fatal_0=`grep 'Occur (5, 38, ' -r /log/mcu/ | wc | awk '{print $1}'`
fatal_a=`grep 'Occur (5, 40, ' -r /log/mcu/ | wc | awk '{print $1}'`
stl_service_tool -F 1 -m 494 -f 5 -c 38
stl_service_tool -F 1 -m 495 -f 5 -c 40
sleep 2
fatal_1=`grep 'Occur (5, 38, ' -r /log/mcu/ | wc | awk '{print $1}'`
fatal_b=`grep 'Occur (5, 40, ' -r /log/mcu/ | wc | awk '{print $1}'`

echo ${fatal_1} ${fatal_0}
echo ${fatal_b} ${fatal_a}

if [ $fatal_1 -gt $fatal_0 ] && [ $fatal_b -gt $fatal_a ]; then
    echo "mailbox stl test PASS"
    exit 0
else
    echo "mailbox stl test FAIL"
    exit 1
fi
