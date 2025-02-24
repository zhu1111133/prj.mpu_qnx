#!/bin/bash
testcase=stl_service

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

echo 1 >/sys/devices/system/bpu/bpu0/power_enable


start_value=3
end_value=834
hyp_end_value=163
step=1
success=1

# 初始化自增变量


# 需要跳过的数字列表
skip_numbers="495 496 497 498 499 500 501 502 503 504 505 506 507 508 509 510 511 512 513 514 686 688 690 692 694 696 698 700 702 704 706 708 710 712 714 716 734 735 736 832 833 834"
hyp_skip_numbers="109 110 111 112 113 114 115 116 117 118 119 120 121 122 123 124 125 126 127 128 129 130 151 152 153 154 155 156 157 158 159 160 161 162"

# 初始化自增变量
current_value=$start_value
# 循环输出自增变量
while [ $current_value -le $end_value ]; do

    fatal_0=`grep "module_id(376), fchm_id(19) , fchm_err_code($current_value) inject error failed!" -r /log/kernel/ | wc | awk '{print $1}'`
    # 检查当前值是否在跳过列表中
    skip=false
    for num in $skip_numbers; do
        if [ $current_value -eq $num ]; then
            skip=true
            echo "bpu vm0 fchm_err_code($current_value) not support "
            break
        fi
    done

    # 如果当前值不在跳过列表中，则输出
    if [ "$skip" = false ]; then
        stl_service_tool -F 1 -f 19 -m 376 -e 2 -c $current_value
    fi


    fatal_1=`grep "module_id(376), fchm_id(19) , fchm_err_code($current_value) inject error failed!" -r /log/kernel/ | wc | awk '{print $1}'`
    if [ $fatal_1 -gt $fatal_0 ]; then
        echo "bpu stl test FAIL"
        echo "stl_service_tool -F 1 -f 19 -m 376 -e 2 -c $current_value"
        success=0;
    fi

    current_value=$(( current_value + step ))

done
echo "bpu vm0 stl test finished"



# 初始化自增变量
current_value=$start_value
# 循环输出自增变量
while [ $current_value -le $end_value ]; do

    fatal_0=`grep "module_id(376), fchm_id(18) , fchm_err_code($current_value) inject error failed!" -r /log/kernel/ | wc | awk '{print $1}'`
    # 检查当前值是否在跳过列表中
    skip=false
    for num in $skip_numbers; do
        if [ $current_value -eq $num ]; then
            skip=true
            echo "bpu vm1 fchm_err_code($current_value) not support "
            break
        fi
    done

    # 如果当前值不在跳过列表中，则输出
    if [ "$skip" = false ]; then
        stl_service_tool -F 1 -f 18 -m 376 -e 2 -c $current_value
    fi


    fatal_1=`grep "module_id(376), fchm_id(18) , fchm_err_code($current_value) inject error failed!" -r /log/kernel/ | wc | awk '{print $1}'`
    if [ $fatal_1 -gt $fatal_0 ]; then
        echo "bpu stl test FAIL"
        echo "stl_service_tool -F 1 -f 18 -m 376 -e 2 -c $current_value"
        success=0;
    fi

    current_value=$(( current_value + step ))

done
echo "bpu vm1 stl test finished"


# 初始化自增变量
current_value=$start_value
# 循环输出自增变量
while [ $current_value -le $hyp_end_value ]; do

    fatal_0=`grep "module_id(376), fchm_id(17) , fchm_err_code($current_value) inject error failed!" -r /log/kernel/ | wc | awk '{print $1}'`
    # 检查当前值是否在跳过列表中
    skip=false
    for num in $hyp_skip_numbers; do
        if [ $current_value -eq $num ]; then
            skip=true
            echo "bpu hyp fchm_err_code($current_value) not support "
            break
        fi
    done

    # 如果当前值不在跳过列表中，则输出
    if [ "$skip" = false ]; then
        stl_service_tool -F 1 -f 18 -m 376 -e 2 -c $current_value
    fi


    fatal_1=`grep "module_id(376), fchm_id(17) , fchm_err_code($current_value) inject error failed!" -r /log/kernel/ | wc | awk '{print $1}'`
    if [ $fatal_1 -gt $fatal_0 ]; then
        echo "bpu stl test FAIL"
        echo "stl_service_tool -F 1 -f 17 -m 376 -e 2 -c $current_value"
        success=0;
    fi

    current_value=$(( current_value + step ))

done
echo "bpu hyp stl test finished"


echo "bpu stl test success"

if [ $success -eq 1 ]; then
        echo "bpu stl test PASS"
fi

echo 0 >/sys/devices/system/bpu/bpu0/power_enable

exit 0
