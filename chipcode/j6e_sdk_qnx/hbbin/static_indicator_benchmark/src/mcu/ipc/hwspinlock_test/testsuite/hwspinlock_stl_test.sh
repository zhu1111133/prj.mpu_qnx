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
    if test -n "$bist"; then
        bist_ret0=`dmesg | grep 'Stl(module_id: 330) run the selfcheck case successfully'`
        bist_ret1=`dmesg | grep 'Stl(module_id: 331) run the selfcheck case successfully'`
        if test -z "$bist_ret0" || test -z "$bist_ret1"; then
            echo "hwspinlock stl bist test FAIL"
        else
            echo "hwspinlock stl bist test PASS"
        fi
        exit 0
    fi
else
    echo "${testcase} is not running, start now."
    stl_service&
    sleep 2
    PID=`pidof ${testcase}`
    echo "${testcase} pid:$PID test have been started."
    sleep 10
    if test -n "$bist"; then
        bist_ret0=`dmesg | grep 'Stl(module_id: 330) run the selfcheck case successfully'`
        bist_ret1=`dmesg | grep 'Stl(module_id: 331) run the selfcheck case successfully'`
        if test -z "$bist_ret0" || test -z "$bist_ret1"; then
            echo "hwspinlock stl bist test FAIL"
        else
            echo "hwspinlock stl bist test PASS"
        fi
        exit 0
    fi
fi

fatal_0=`grep "user_stl_inject failed, module_id:330" -r /log/usr/ | wc | awk '{print $1}'`
fatal_a=`grep "user_stl_inject failed, module_id:331" -r /log/usr/ | wc | awk '{print $1}'`

case $1 in
parity)
    stl_service_tool -F 1 -m 330 -f 5 -c 50
    stl_service_tool -F 1 -m 331 -f 5 -c 51
    sleep 1
    ;;
lockstep)
    stl_service_tool -F 1 -m 330 -f 5 -c 49
    stl_service_tool -F 1 -m 331 -f 5 -c 48
    sleep 1
    ;;
*)
    echo "no match case"
    exit 0
esac

fatal_1=`grep "user_stl_inject failed, module_id:330" -r /log/usr/ | wc | awk '{print $1}'`
fatal_b=`grep "user_stl_inject failed, module_id:331" -r /log/usr/ | wc | awk '{print $1}'`

if [ $fatal_1 -gt $fatal_0 ] || [ $fatal_b -gt $fatal_a ]; then
    echo "$1 stl test FAIL"
else
    echo "$1 stl test PASS"
fi

exit 0