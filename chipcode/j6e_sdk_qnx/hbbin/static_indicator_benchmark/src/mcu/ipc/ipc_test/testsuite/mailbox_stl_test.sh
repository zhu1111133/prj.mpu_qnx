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
    if test -n "$bist"; then
        bist_ret0=`dmesg | grep 'Stl(module_id: 494) run the selfcheck case successfully'`
        bist_ret1=`dmesg | grep 'Stl(module_id: 495) run the selfcheck case successfully'`
        if test -z "$bist_ret0" || test -z "$bist_ret1"; then
            echo "mailbox stl bist test FAIL"
        else
            echo "mailbox stl bist test PASS"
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
        bist_ret0=`dmesg | grep 'Stl(module_id: 494) run the selfcheck case successfully'`
        bist_ret1=`dmesg | grep 'Stl(module_id: 495) run the selfcheck case successfully'`
        if test -z "$bist_ret0" || test -z "$bist_ret1"; then
            echo "mailbox stl bist test FAIL"
        else
            echo "mailbox stl bist test PASS"
        fi
        exit 0
    fi
fi
fatal_0=`grep "user_stl_inject failed, module_id:494" -r /log/usr/ | wc | awk '{print $1}'`
fatal_a=`grep "user_stl_inject failed, module_id:495" -r /log/usr/ | wc | awk '{print $1}'`
stl_service_tool -F 1 -m 494 -f 5 -c 38
stl_service_tool -F 1 -m 495 -f 5 -c 40
fatal_1=`grep "user_stl_inject failed, module_id:494" -r /log/usr/ | wc | awk '{print $1}'`
fatal_b=`grep "user_stl_inject failed, module_id:495" -r /log/usr/ | wc | awk '{print $1}'`
if [ $fatal_1 -gt $fatal_0 ] || [ $fatal_b -gt $fatal_a ]; then
    echo "mailbox stl test FAIL"
else
    echo "mailbox stl test PASS"
fi
exit 0
