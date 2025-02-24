#!/bin/bash
testcase=stl_service
if test -z $2; then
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
    bist_ret0=`grep 'Stl(module_id: 330) run the selfcheck case successfully' $(ls /log/kernel/message* /log/kernel/archive/J6x_Kernel-*$(cat /log/reset_count.txt)-*) -n`
    bist_ret1=`grep 'Stl(module_id: 331) run the selfcheck case successfully' $(ls /log/kernel/message* /log/kernel/archive/J6x_Kernel-*$(cat /log/reset_count.txt)-*) -n`
    if test -z "$bist_ret0" || test -z "$bist_ret1"; then
        echo "hwspinlock stl bist test FAIL"
        exit 1
    else
        echo "hwspinlock stl bist test PASS"
        exit 0
    fi
fi

case $1 in
parity)
    fatal_0=`grep 'Occur (5, 50, ' -r /log/mcu/ | wc | awk '{print $1}'`
    fatal_a=`grep 'Occur (5, 51, ' -r /log/mcu/ | wc | awk '{print $1}'`
    stl_service_tool -F 1 -m 330 -f 5 -c 50
    stl_service_tool -F 1 -m 331 -f 5 -c 51
    sleep 2
    fatal_1=`grep 'Occur (5, 50, ' -r /log/mcu/ | wc | awk '{print $1}'`
    fatal_b=`grep 'Occur (5, 51, ' -r /log/mcu/ | wc | awk '{print $1}'`
    ;;
lockstep)
    fatal_0=`grep 'Occur (5, 48, ' -r /log/mcu/ | wc | awk '{print $1}'`
    fatal_a=`grep 'Occur (5, 49, ' -r /log/mcu/ | wc | awk '{print $1}'`
    stl_service_tool -F 1 -m 330 -f 5 -c 48
    stl_service_tool -F 1 -m 331 -f 5 -c 49
    sleep 2
    fatal_1=`grep 'Occur (5, 48, ' -r /log/mcu/ | wc | awk '{print $1}'`
    fatal_b=`grep 'Occur (5, 49, ' -r /log/mcu/ | wc | awk '{print $1}'`
    ;;
*)
    echo "no match case"
    exit 0
esac

echo ${fatal_1} ${fatal_0}
echo ${fatal_b} ${fatal_a}

if [ $fatal_1 -gt $fatal_0 ] && [ $fatal_b -gt $fatal_a ]; then
    echo "$1 stl test PASS"
    exit 0
else
    echo "$1 stl test FAIL"
    exit 1
fi
