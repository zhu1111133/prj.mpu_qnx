#!/bin/bash

ls /map/stl_fail_result.txt && mv /map/stl_fail_result.txt /map/stl_fail_result.txt.$(date +%F:%T)
ls /map/stl_pass_result.txt && mv /map/stl_pass_result.txt /map/stl_pass_result.txt.$(date +%F:%T)

#0
stl_service_tool -F 1 -m 601 -f 3 -c 14 -e 39 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#0 stl_service_tool -F 1 -m 601 -f 3 -c 14 -e 39 -l 1 -t 1 : FAIL 负责人: xueyuan.zhou" >> /map/stl_fail_result.txt
else
    echo "#0 stl_service_tool -F 1 -m 601 -f 3 -c 14 -e 39 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1
stl_service_tool -F 1 -m 601 -f 3 -c 16 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1 stl_service_tool -F 1 -m 601 -f 3 -c 16 -e 6 -l 1 -t 1 : FAIL 负责人: xueyuan.zhou" >> /map/stl_fail_result.txt
else
    echo "#1 stl_service_tool -F 1 -m 601 -f 3 -c 16 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2
stl_service_tool -F 1 -m 601 -f 3 -c 17 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2 stl_service_tool -F 1 -m 601 -f 3 -c 17 -e 6 -l 1 -t 1 : FAIL 负责人: xueyuan.zhou" >> /map/stl_fail_result.txt
else
    echo "#2 stl_service_tool -F 1 -m 601 -f 3 -c 17 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#3
stl_service_tool -F 1 -m 601 -f 3 -c 18 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#3 stl_service_tool -F 1 -m 601 -f 3 -c 18 -e 6 -l 1 -t 1 : FAIL 负责人: xueyuan.zhou" >> /map/stl_fail_result.txt
else
    echo "#3 stl_service_tool -F 1 -m 601 -f 3 -c 18 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#4
stl_service_tool -F 1 -m 601 -f 3 -c 19 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#4 stl_service_tool -F 1 -m 601 -f 3 -c 19 -e 6 -l 1 -t 1 : FAIL 负责人: xueyuan.zhou" >> /map/stl_fail_result.txt
else
    echo "#4 stl_service_tool -F 1 -m 601 -f 3 -c 19 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#5
stl_service_tool -F 1 -m 601 -f 3 -c 20 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#5 stl_service_tool -F 1 -m 601 -f 3 -c 20 -e 6 -l 1 -t 1 : FAIL 负责人: xueyuan.zhou" >> /map/stl_fail_result.txt
else
    echo "#5 stl_service_tool -F 1 -m 601 -f 3 -c 20 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#6
stl_service_tool -F 1 -m 601 -f 3 -c 28 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#6 stl_service_tool -F 1 -m 601 -f 3 -c 28 -e 6 -l 1 -t 1 : FAIL 负责人: xueyuan.zhou" >> /map/stl_fail_result.txt
else
    echo "#6 stl_service_tool -F 1 -m 601 -f 3 -c 28 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#7
stl_service_tool -F 1 -m 446 -f 4 -c 41 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#7 stl_service_tool -F 1 -m 446 -f 4 -c 41 -e 4 -l 1 -t 1 : FAIL 负责人: zhen01.zhang" >> /map/stl_fail_result.txt
else
    echo "#7 stl_service_tool -F 1 -m 446 -f 4 -c 41 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#8
stl_service_tool -F 1 -m 446 -f 4 -c 43 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#8 stl_service_tool -F 1 -m 446 -f 4 -c 43 -e 4 -l 1 -t 1 : FAIL 负责人: zhen01.zhang" >> /map/stl_fail_result.txt
else
    echo "#8 stl_service_tool -F 1 -m 446 -f 4 -c 43 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#9
stl_service_tool -F 1 -m 447 -f 4 -c 51 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#9 stl_service_tool -F 1 -m 447 -f 4 -c 51 -e 4 -l 1 -t 1 : FAIL 负责人: zhen01.zhang" >> /map/stl_fail_result.txt
else
    echo "#9 stl_service_tool -F 1 -m 447 -f 4 -c 51 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#10
stl_service_tool -F 1 -m 447 -f 4 -c 53 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#10 stl_service_tool -F 1 -m 447 -f 4 -c 53 -e 4 -l 1 -t 1 : FAIL 负责人: zhen01.zhang" >> /map/stl_fail_result.txt
else
    echo "#10 stl_service_tool -F 1 -m 447 -f 4 -c 53 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#11
stl_service_tool -F 1 -m 560 -f 6 -c 3 -e 10 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#11 stl_service_tool -F 1 -m 560 -f 6 -c 3 -e 10 -l 1 -t 1 : FAIL 负责人: qiang.wang" >> /map/stl_fail_result.txt
else
    echo "#11 stl_service_tool -F 1 -m 560 -f 6 -c 3 -e 10 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#12
stl_service_tool -F 1 -m 560 -f 6 -c 5 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#12 stl_service_tool -F 1 -m 560 -f 6 -c 5 -e 4 -l 1 -t 1 : FAIL 负责人: qiang.wang" >> /map/stl_fail_result.txt
else
    echo "#12 stl_service_tool -F 1 -m 560 -f 6 -c 5 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#13
stl_service_tool -F 1 -m 560 -f 6 -c 6 -e 33 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#13 stl_service_tool -F 1 -m 560 -f 6 -c 6 -e 33 -l 1 -t 1 : FAIL 负责人: qiang.wang" >> /map/stl_fail_result.txt
else
    echo "#13 stl_service_tool -F 1 -m 560 -f 6 -c 6 -e 33 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#14
stl_service_tool -F 1 -m 549 -f 7 -c 22 -s 9   -e 10 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#14 stl_service_tool -F 1 -m 549 -f 7 -c 22 -s 9   -e 10 -l 1 -t 1 : FAIL 负责人: 陈刚" >> /map/stl_fail_result.txt
else
    echo "#14 stl_service_tool -F 1 -m 549 -f 7 -c 22 -s 9   -e 10 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#15
stl_service_tool -F 1 -m 549 -f 7 -c 39 -s 10     -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#15 stl_service_tool -F 1 -m 549 -f 7 -c 39 -s 10     -e 6 -l 1 -t 1 : FAIL 负责人: 陈刚" >> /map/stl_fail_result.txt
else
    echo "#15 stl_service_tool -F 1 -m 549 -f 7 -c 39 -s 10     -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#16
stl_service_tool -F 1 -m 453 -f 7 -c 95 -s 1 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#16 stl_service_tool -F 1 -m 453 -f 7 -c 95 -s 1 -e 4 -l 1 -t 1 : FAIL 负责人: 许慧鹏" >> /map/stl_fail_result.txt
else
    echo "#16 stl_service_tool -F 1 -m 453 -f 7 -c 95 -s 1 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#17
stl_service_tool -F 1 -m 454 -f 7 -c 97 -s 1 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#17 stl_service_tool -F 1 -m 454 -f 7 -c 97 -s 1 -e 4 -l 1 -t 1 : FAIL 负责人: 许慧鹏" >> /map/stl_fail_result.txt
else
    echo "#17 stl_service_tool -F 1 -m 454 -f 7 -c 97 -s 1 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#18
stl_service_tool -F 1 -m 505 -f 12 -c 4 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#18 stl_service_tool -F 1 -m 505 -f 12 -c 4 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#18 stl_service_tool -F 1 -m 505 -f 12 -c 4 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#19
stl_service_tool -F 1 -m 505 -f 12 -c 5 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#19 stl_service_tool -F 1 -m 505 -f 12 -c 5 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#19 stl_service_tool -F 1 -m 505 -f 12 -c 5 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#20
stl_service_tool -F 1 -m 505 -f 12 -c 6 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#20 stl_service_tool -F 1 -m 505 -f 12 -c 6 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#20 stl_service_tool -F 1 -m 505 -f 12 -c 6 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#21
stl_service_tool -F 1 -m 505 -f 12 -c 7 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#21 stl_service_tool -F 1 -m 505 -f 12 -c 7 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#21 stl_service_tool -F 1 -m 505 -f 12 -c 7 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#22
stl_service_tool -F 1 -m 505 -f 12 -c 8 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#22 stl_service_tool -F 1 -m 505 -f 12 -c 8 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#22 stl_service_tool -F 1 -m 505 -f 12 -c 8 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#23
stl_service_tool -F 1 -m 505 -f 12 -c 9 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#23 stl_service_tool -F 1 -m 505 -f 12 -c 9 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#23 stl_service_tool -F 1 -m 505 -f 12 -c 9 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#24
stl_service_tool -F 1 -m 505 -f 12 -c 10 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#24 stl_service_tool -F 1 -m 505 -f 12 -c 10 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#24 stl_service_tool -F 1 -m 505 -f 12 -c 10 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#25
stl_service_tool -F 1 -m 505 -f 12 -c 11 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#25 stl_service_tool -F 1 -m 505 -f 12 -c 11 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#25 stl_service_tool -F 1 -m 505 -f 12 -c 11 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#26
stl_service_tool -F 1 -m 505 -f 12 -c 12 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#26 stl_service_tool -F 1 -m 505 -f 12 -c 12 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#26 stl_service_tool -F 1 -m 505 -f 12 -c 12 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#27
stl_service_tool -F 1 -m 505 -f 12 -c 14 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#27 stl_service_tool -F 1 -m 505 -f 12 -c 14 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#27 stl_service_tool -F 1 -m 505 -f 12 -c 14 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#28
stl_service_tool -F 1 -m 505 -f 12 -c 15 -s 0 -e 11 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#28 stl_service_tool -F 1 -m 505 -f 12 -c 15 -s 0 -e 11 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#28 stl_service_tool -F 1 -m 505 -f 12 -c 15 -s 0 -e 11 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#29
stl_service_tool -F 1 -m 505 -f 12 -c 16 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#29 stl_service_tool -F 1 -m 505 -f 12 -c 16 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#29 stl_service_tool -F 1 -m 505 -f 12 -c 16 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#30
stl_service_tool -F 1 -m 505 -f 12 -c 17 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#30 stl_service_tool -F 1 -m 505 -f 12 -c 17 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#30 stl_service_tool -F 1 -m 505 -f 12 -c 17 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#31
stl_service_tool -F 1 -m 505 -f 12 -c 18 -s 0 -e 46 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#31 stl_service_tool -F 1 -m 505 -f 12 -c 18 -s 0 -e 46 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#31 stl_service_tool -F 1 -m 505 -f 12 -c 18 -s 0 -e 46 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#32
stl_service_tool -F 1 -m 505 -f 12 -c 19 -s 0 -e 33 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#32 stl_service_tool -F 1 -m 505 -f 12 -c 19 -s 0 -e 33 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#32 stl_service_tool -F 1 -m 505 -f 12 -c 19 -s 0 -e 33 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#33
stl_service_tool -F 1 -m 505 -f 12 -c 20 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#33 stl_service_tool -F 1 -m 505 -f 12 -c 20 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#33 stl_service_tool -F 1 -m 505 -f 12 -c 20 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#34
stl_service_tool -F 1 -m 16 -f 12 -c 21 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#34 stl_service_tool -F 1 -m 16 -f 12 -c 21 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#34 stl_service_tool -F 1 -m 16 -f 12 -c 21 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#35
stl_service_tool -F 1 -m 16 -f 12 -c 22 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#35 stl_service_tool -F 1 -m 16 -f 12 -c 22 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#35 stl_service_tool -F 1 -m 16 -f 12 -c 22 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#36
stl_service_tool -F 1 -m 16 -f 12 -c 31 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#36 stl_service_tool -F 1 -m 16 -f 12 -c 31 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#36 stl_service_tool -F 1 -m 16 -f 12 -c 31 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#37
stl_service_tool -F 1 -m 16 -f 12 -c 32 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#37 stl_service_tool -F 1 -m 16 -f 12 -c 32 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#37 stl_service_tool -F 1 -m 16 -f 12 -c 32 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#38
stl_service_tool -F 1 -m 16 -f 12 -c 33 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#38 stl_service_tool -F 1 -m 16 -f 12 -c 33 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#38 stl_service_tool -F 1 -m 16 -f 12 -c 33 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#39
stl_service_tool -F 1 -m 16 -f 12 -c 34 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#39 stl_service_tool -F 1 -m 16 -f 12 -c 34 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#39 stl_service_tool -F 1 -m 16 -f 12 -c 34 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#40
stl_service_tool -F 1 -m 16 -f 12 -c 35 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#40 stl_service_tool -F 1 -m 16 -f 12 -c 35 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#40 stl_service_tool -F 1 -m 16 -f 12 -c 35 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#41
stl_service_tool -F 1 -m 16 -f 12 -c 36 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#41 stl_service_tool -F 1 -m 16 -f 12 -c 36 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#41 stl_service_tool -F 1 -m 16 -f 12 -c 36 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#42
stl_service_tool -F 1 -m 16 -f 12 -c 37 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#42 stl_service_tool -F 1 -m 16 -f 12 -c 37 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#42 stl_service_tool -F 1 -m 16 -f 12 -c 37 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#43
stl_service_tool -F 1 -m 16 -f 12 -c 38 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#43 stl_service_tool -F 1 -m 16 -f 12 -c 38 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#43 stl_service_tool -F 1 -m 16 -f 12 -c 38 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#44
stl_service_tool -F 1 -m 16 -f 12 -c 39 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#44 stl_service_tool -F 1 -m 16 -f 12 -c 39 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#44 stl_service_tool -F 1 -m 16 -f 12 -c 39 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#45
stl_service_tool -F 1 -m 16 -f 12 -c 40 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#45 stl_service_tool -F 1 -m 16 -f 12 -c 40 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#45 stl_service_tool -F 1 -m 16 -f 12 -c 40 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#46
stl_service_tool -F 1 -m 16 -f 12 -c 41 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#46 stl_service_tool -F 1 -m 16 -f 12 -c 41 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#46 stl_service_tool -F 1 -m 16 -f 12 -c 41 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#47
stl_service_tool -F 1 -m 16 -f 12 -c 42 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#47 stl_service_tool -F 1 -m 16 -f 12 -c 42 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#47 stl_service_tool -F 1 -m 16 -f 12 -c 42 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#48
stl_service_tool -F 1 -m 16 -f 12 -c 43 -s 0 -e 1 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#48 stl_service_tool -F 1 -m 16 -f 12 -c 43 -s 0 -e 1 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#48 stl_service_tool -F 1 -m 16 -f 12 -c 43 -s 0 -e 1 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#49
stl_service_tool -F 1 -m 16 -f 12 -c 44 -s 0 -e 10 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#49 stl_service_tool -F 1 -m 16 -f 12 -c 44 -s 0 -e 10 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#49 stl_service_tool -F 1 -m 16 -f 12 -c 44 -s 0 -e 10 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#50
stl_service_tool -F 1 -m 16 -f 12 -c 45 -s 0 -e 1 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#50 stl_service_tool -F 1 -m 16 -f 12 -c 45 -s 0 -e 1 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#50 stl_service_tool -F 1 -m 16 -f 12 -c 45 -s 0 -e 1 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#51
stl_service_tool -F 1 -m 16 -f 12 -c 46 -s 0 -e 1 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#51 stl_service_tool -F 1 -m 16 -f 12 -c 46 -s 0 -e 1 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#51 stl_service_tool -F 1 -m 16 -f 12 -c 46 -s 0 -e 1 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#52
stl_service_tool -F 1 -m 16 -f 12 -c 47 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#52 stl_service_tool -F 1 -m 16 -f 12 -c 47 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#52 stl_service_tool -F 1 -m 16 -f 12 -c 47 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#53
stl_service_tool -F 1 -m 16 -f 12 -c 48 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#53 stl_service_tool -F 1 -m 16 -f 12 -c 48 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#53 stl_service_tool -F 1 -m 16 -f 12 -c 48 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#54
stl_service_tool -F 1 -m 16 -f 12 -c 49 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#54 stl_service_tool -F 1 -m 16 -f 12 -c 49 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#54 stl_service_tool -F 1 -m 16 -f 12 -c 49 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#55
stl_service_tool -F 1 -m 16 -f 12 -c 50 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#55 stl_service_tool -F 1 -m 16 -f 12 -c 50 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#55 stl_service_tool -F 1 -m 16 -f 12 -c 50 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#56
stl_service_tool -F 1 -m 501 -f 12 -c 51 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#56 stl_service_tool -F 1 -m 501 -f 12 -c 51 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#56 stl_service_tool -F 1 -m 501 -f 12 -c 51 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#57
stl_service_tool -F 1 -m 501 -f 12 -c 52 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#57 stl_service_tool -F 1 -m 501 -f 12 -c 52 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#57 stl_service_tool -F 1 -m 501 -f 12 -c 52 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#58
stl_service_tool -F 1 -m 501 -f 12 -c 53 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#58 stl_service_tool -F 1 -m 501 -f 12 -c 53 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#58 stl_service_tool -F 1 -m 501 -f 12 -c 53 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#59
stl_service_tool -F 1 -m 501 -f 12 -c 54 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#59 stl_service_tool -F 1 -m 501 -f 12 -c 54 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#59 stl_service_tool -F 1 -m 501 -f 12 -c 54 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#60
stl_service_tool -F 1 -m 501 -f 12 -c 55 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#60 stl_service_tool -F 1 -m 501 -f 12 -c 55 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#60 stl_service_tool -F 1 -m 501 -f 12 -c 55 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#61
stl_service_tool -F 1 -m 501 -f 12 -c 56 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#61 stl_service_tool -F 1 -m 501 -f 12 -c 56 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#61 stl_service_tool -F 1 -m 501 -f 12 -c 56 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#62
stl_service_tool -F 1 -m 501 -f 12 -c 57 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#62 stl_service_tool -F 1 -m 501 -f 12 -c 57 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#62 stl_service_tool -F 1 -m 501 -f 12 -c 57 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#63
stl_service_tool -F 1 -m 501 -f 12 -c 58 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#63 stl_service_tool -F 1 -m 501 -f 12 -c 58 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#63 stl_service_tool -F 1 -m 501 -f 12 -c 58 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#64
stl_service_tool -F 1 -m 501 -f 12 -c 59 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#64 stl_service_tool -F 1 -m 501 -f 12 -c 59 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#64 stl_service_tool -F 1 -m 501 -f 12 -c 59 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#65
stl_service_tool -F 1 -m 501 -f 12 -c 60 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#65 stl_service_tool -F 1 -m 501 -f 12 -c 60 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#65 stl_service_tool -F 1 -m 501 -f 12 -c 60 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#66
stl_service_tool -F 1 -m 501 -f 12 -c 61 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#66 stl_service_tool -F 1 -m 501 -f 12 -c 61 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#66 stl_service_tool -F 1 -m 501 -f 12 -c 61 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#67
stl_service_tool -F 1 -m 501 -f 12 -c 62 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#67 stl_service_tool -F 1 -m 501 -f 12 -c 62 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#67 stl_service_tool -F 1 -m 501 -f 12 -c 62 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#68
stl_service_tool -F 1 -m 501 -f 12 -c 63 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#68 stl_service_tool -F 1 -m 501 -f 12 -c 63 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#68 stl_service_tool -F 1 -m 501 -f 12 -c 63 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#69
stl_service_tool -F 1 -m 501 -f 12 -c 64 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#69 stl_service_tool -F 1 -m 501 -f 12 -c 64 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#69 stl_service_tool -F 1 -m 501 -f 12 -c 64 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#70
stl_service_tool -F 1 -m 501 -f 12 -c 65 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#70 stl_service_tool -F 1 -m 501 -f 12 -c 65 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#70 stl_service_tool -F 1 -m 501 -f 12 -c 65 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#71
stl_service_tool -F 1 -m 501 -f 12 -c 66 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#71 stl_service_tool -F 1 -m 501 -f 12 -c 66 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#71 stl_service_tool -F 1 -m 501 -f 12 -c 66 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#72
stl_service_tool -F 1 -m 501 -f 12 -c 67 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#72 stl_service_tool -F 1 -m 501 -f 12 -c 67 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#72 stl_service_tool -F 1 -m 501 -f 12 -c 67 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#73
stl_service_tool -F 1 -m 501 -f 12 -c 68 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#73 stl_service_tool -F 1 -m 501 -f 12 -c 68 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#73 stl_service_tool -F 1 -m 501 -f 12 -c 68 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#74
stl_service_tool -F 1 -m 501 -f 12 -c 69 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#74 stl_service_tool -F 1 -m 501 -f 12 -c 69 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#74 stl_service_tool -F 1 -m 501 -f 12 -c 69 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#75
stl_service_tool -F 1 -m 501 -f 12 -c 70 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#75 stl_service_tool -F 1 -m 501 -f 12 -c 70 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#75 stl_service_tool -F 1 -m 501 -f 12 -c 70 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#76
stl_service_tool -F 1 -m 501 -f 12 -c 71 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#76 stl_service_tool -F 1 -m 501 -f 12 -c 71 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#76 stl_service_tool -F 1 -m 501 -f 12 -c 71 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#77
stl_service_tool -F 1 -m 501 -f 12 -c 72 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#77 stl_service_tool -F 1 -m 501 -f 12 -c 72 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#77 stl_service_tool -F 1 -m 501 -f 12 -c 72 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#78
stl_service_tool -F 1 -m 501 -f 12 -c 73 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#78 stl_service_tool -F 1 -m 501 -f 12 -c 73 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#78 stl_service_tool -F 1 -m 501 -f 12 -c 73 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#79
stl_service_tool -F 1 -m 501 -f 12 -c 74 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#79 stl_service_tool -F 1 -m 501 -f 12 -c 74 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#79 stl_service_tool -F 1 -m 501 -f 12 -c 74 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#80
stl_service_tool -F 1 -m 501 -f 12 -c 75 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#80 stl_service_tool -F 1 -m 501 -f 12 -c 75 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#80 stl_service_tool -F 1 -m 501 -f 12 -c 75 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#81
stl_service_tool -F 1 -m 501 -f 12 -c 76 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#81 stl_service_tool -F 1 -m 501 -f 12 -c 76 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#81 stl_service_tool -F 1 -m 501 -f 12 -c 76 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#82
stl_service_tool -F 1 -m 501 -f 12 -c 77 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#82 stl_service_tool -F 1 -m 501 -f 12 -c 77 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#82 stl_service_tool -F 1 -m 501 -f 12 -c 77 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#83
stl_service_tool -F 1 -m 501 -f 12 -c 78 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#83 stl_service_tool -F 1 -m 501 -f 12 -c 78 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#83 stl_service_tool -F 1 -m 501 -f 12 -c 78 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#84
stl_service_tool -F 1 -m 501 -f 12 -c 80 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#84 stl_service_tool -F 1 -m 501 -f 12 -c 80 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#84 stl_service_tool -F 1 -m 501 -f 12 -c 80 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#85
stl_service_tool -F 1 -m 224 -f 12 -c 105 -s 27 -e 5 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#85 stl_service_tool -F 1 -m 224 -f 12 -c 105 -s 27 -e 5 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#85 stl_service_tool -F 1 -m 224 -f 12 -c 105 -s 27 -e 5 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#86
stl_service_tool -F 1 -m 224 -f 12 -c 109 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#86 stl_service_tool -F 1 -m 224 -f 12 -c 109 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#86 stl_service_tool -F 1 -m 224 -f 12 -c 109 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#87
stl_service_tool -F 1 -m 506 -f 13 -c 4 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#87 stl_service_tool -F 1 -m 506 -f 13 -c 4 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#87 stl_service_tool -F 1 -m 506 -f 13 -c 4 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#88
stl_service_tool -F 1 -m 506 -f 13 -c 5 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#88 stl_service_tool -F 1 -m 506 -f 13 -c 5 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#88 stl_service_tool -F 1 -m 506 -f 13 -c 5 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#89
stl_service_tool -F 1 -m 506 -f 13 -c 6 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#89 stl_service_tool -F 1 -m 506 -f 13 -c 6 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#89 stl_service_tool -F 1 -m 506 -f 13 -c 6 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#90
stl_service_tool -F 1 -m 506 -f 13 -c 7 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#90 stl_service_tool -F 1 -m 506 -f 13 -c 7 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#90 stl_service_tool -F 1 -m 506 -f 13 -c 7 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#91
stl_service_tool -F 1 -m 506 -f 13 -c 8 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#91 stl_service_tool -F 1 -m 506 -f 13 -c 8 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#91 stl_service_tool -F 1 -m 506 -f 13 -c 8 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#92
stl_service_tool -F 1 -m 506 -f 13 -c 9 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#92 stl_service_tool -F 1 -m 506 -f 13 -c 9 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#92 stl_service_tool -F 1 -m 506 -f 13 -c 9 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#93
stl_service_tool -F 1 -m 506 -f 13 -c 10 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#93 stl_service_tool -F 1 -m 506 -f 13 -c 10 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#93 stl_service_tool -F 1 -m 506 -f 13 -c 10 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#94
stl_service_tool -F 1 -m 506 -f 13 -c 11 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#94 stl_service_tool -F 1 -m 506 -f 13 -c 11 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#94 stl_service_tool -F 1 -m 506 -f 13 -c 11 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#95
stl_service_tool -F 1 -m 506 -f 13 -c 12 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#95 stl_service_tool -F 1 -m 506 -f 13 -c 12 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#95 stl_service_tool -F 1 -m 506 -f 13 -c 12 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#96
stl_service_tool -F 1 -m 506 -f 13 -c 14 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#96 stl_service_tool -F 1 -m 506 -f 13 -c 14 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#96 stl_service_tool -F 1 -m 506 -f 13 -c 14 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#97
stl_service_tool -F 1 -m 506 -f 13 -c 15 -s 0 -e 11 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#97 stl_service_tool -F 1 -m 506 -f 13 -c 15 -s 0 -e 11 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#97 stl_service_tool -F 1 -m 506 -f 13 -c 15 -s 0 -e 11 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#98
stl_service_tool -F 1 -m 506 -f 13 -c 16 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#98 stl_service_tool -F 1 -m 506 -f 13 -c 16 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#98 stl_service_tool -F 1 -m 506 -f 13 -c 16 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#99
stl_service_tool -F 1 -m 506 -f 13 -c 17 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#99 stl_service_tool -F 1 -m 506 -f 13 -c 17 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#99 stl_service_tool -F 1 -m 506 -f 13 -c 17 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#100
stl_service_tool -F 1 -m 506 -f 13 -c 18 -s 0 -e 46 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#100 stl_service_tool -F 1 -m 506 -f 13 -c 18 -s 0 -e 46 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#100 stl_service_tool -F 1 -m 506 -f 13 -c 18 -s 0 -e 46 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#101
stl_service_tool -F 1 -m 506 -f 13 -c 19 -s 0 -e 33 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#101 stl_service_tool -F 1 -m 506 -f 13 -c 19 -s 0 -e 33 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#101 stl_service_tool -F 1 -m 506 -f 13 -c 19 -s 0 -e 33 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#102
stl_service_tool -F 1 -m 506 -f 13 -c 20 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#102 stl_service_tool -F 1 -m 506 -f 13 -c 20 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#102 stl_service_tool -F 1 -m 506 -f 13 -c 20 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#103
stl_service_tool -F 1 -m 17 -f 13 -c 21 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#103 stl_service_tool -F 1 -m 17 -f 13 -c 21 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#103 stl_service_tool -F 1 -m 17 -f 13 -c 21 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#104
stl_service_tool -F 1 -m 17 -f 13 -c 22 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#104 stl_service_tool -F 1 -m 17 -f 13 -c 22 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#104 stl_service_tool -F 1 -m 17 -f 13 -c 22 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#105
stl_service_tool -F 1 -m 17 -f 13 -c 31 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#105 stl_service_tool -F 1 -m 17 -f 13 -c 31 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#105 stl_service_tool -F 1 -m 17 -f 13 -c 31 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#106
stl_service_tool -F 1 -m 17 -f 13 -c 32 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#106 stl_service_tool -F 1 -m 17 -f 13 -c 32 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#106 stl_service_tool -F 1 -m 17 -f 13 -c 32 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#107
stl_service_tool -F 1 -m 17 -f 13 -c 33 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#107 stl_service_tool -F 1 -m 17 -f 13 -c 33 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#107 stl_service_tool -F 1 -m 17 -f 13 -c 33 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#108
stl_service_tool -F 1 -m 17 -f 13 -c 34 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#108 stl_service_tool -F 1 -m 17 -f 13 -c 34 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#108 stl_service_tool -F 1 -m 17 -f 13 -c 34 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#109
stl_service_tool -F 1 -m 17 -f 13 -c 35 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#109 stl_service_tool -F 1 -m 17 -f 13 -c 35 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#109 stl_service_tool -F 1 -m 17 -f 13 -c 35 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#110
stl_service_tool -F 1 -m 17 -f 13 -c 36 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#110 stl_service_tool -F 1 -m 17 -f 13 -c 36 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#110 stl_service_tool -F 1 -m 17 -f 13 -c 36 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#111
stl_service_tool -F 1 -m 17 -f 13 -c 37 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#111 stl_service_tool -F 1 -m 17 -f 13 -c 37 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#111 stl_service_tool -F 1 -m 17 -f 13 -c 37 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#112
stl_service_tool -F 1 -m 17 -f 13 -c 38 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#112 stl_service_tool -F 1 -m 17 -f 13 -c 38 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#112 stl_service_tool -F 1 -m 17 -f 13 -c 38 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#113
stl_service_tool -F 1 -m 17 -f 13 -c 39 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#113 stl_service_tool -F 1 -m 17 -f 13 -c 39 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#113 stl_service_tool -F 1 -m 17 -f 13 -c 39 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#114
stl_service_tool -F 1 -m 17 -f 13 -c 40 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#114 stl_service_tool -F 1 -m 17 -f 13 -c 40 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#114 stl_service_tool -F 1 -m 17 -f 13 -c 40 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#115
stl_service_tool -F 1 -m 17 -f 13 -c 41 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#115 stl_service_tool -F 1 -m 17 -f 13 -c 41 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#115 stl_service_tool -F 1 -m 17 -f 13 -c 41 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#116
stl_service_tool -F 1 -m 17 -f 13 -c 42 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#116 stl_service_tool -F 1 -m 17 -f 13 -c 42 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#116 stl_service_tool -F 1 -m 17 -f 13 -c 42 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#117
stl_service_tool -F 1 -m 17 -f 13 -c 43 -s 0 -e 1 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#117 stl_service_tool -F 1 -m 17 -f 13 -c 43 -s 0 -e 1 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#117 stl_service_tool -F 1 -m 17 -f 13 -c 43 -s 0 -e 1 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#118
stl_service_tool -F 1 -m 17 -f 13 -c 44 -s 0 -e 10 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#118 stl_service_tool -F 1 -m 17 -f 13 -c 44 -s 0 -e 10 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#118 stl_service_tool -F 1 -m 17 -f 13 -c 44 -s 0 -e 10 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#119
stl_service_tool -F 1 -m 17 -f 13 -c 45 -s 0 -e 1 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#119 stl_service_tool -F 1 -m 17 -f 13 -c 45 -s 0 -e 1 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#119 stl_service_tool -F 1 -m 17 -f 13 -c 45 -s 0 -e 1 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#120
stl_service_tool -F 1 -m 17 -f 13 -c 46 -s 0 -e 1 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#120 stl_service_tool -F 1 -m 17 -f 13 -c 46 -s 0 -e 1 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#120 stl_service_tool -F 1 -m 17 -f 13 -c 46 -s 0 -e 1 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#121
stl_service_tool -F 1 -m 17 -f 13 -c 47 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#121 stl_service_tool -F 1 -m 17 -f 13 -c 47 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#121 stl_service_tool -F 1 -m 17 -f 13 -c 47 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#122
stl_service_tool -F 1 -m 17 -f 13 -c 48 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#122 stl_service_tool -F 1 -m 17 -f 13 -c 48 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#122 stl_service_tool -F 1 -m 17 -f 13 -c 48 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#123
stl_service_tool -F 1 -m 17 -f 13 -c 49 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#123 stl_service_tool -F 1 -m 17 -f 13 -c 49 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#123 stl_service_tool -F 1 -m 17 -f 13 -c 49 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#124
stl_service_tool -F 1 -m 17 -f 13 -c 50 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#124 stl_service_tool -F 1 -m 17 -f 13 -c 50 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#124 stl_service_tool -F 1 -m 17 -f 13 -c 50 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#125
stl_service_tool -F 1 -m 502 -f 13 -c 51 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#125 stl_service_tool -F 1 -m 502 -f 13 -c 51 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#125 stl_service_tool -F 1 -m 502 -f 13 -c 51 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#126
stl_service_tool -F 1 -m 502 -f 13 -c 52 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#126 stl_service_tool -F 1 -m 502 -f 13 -c 52 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#126 stl_service_tool -F 1 -m 502 -f 13 -c 52 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#127
stl_service_tool -F 1 -m 502 -f 13 -c 53 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#127 stl_service_tool -F 1 -m 502 -f 13 -c 53 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#127 stl_service_tool -F 1 -m 502 -f 13 -c 53 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#128
stl_service_tool -F 1 -m 502 -f 13 -c 54 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#128 stl_service_tool -F 1 -m 502 -f 13 -c 54 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#128 stl_service_tool -F 1 -m 502 -f 13 -c 54 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#129
stl_service_tool -F 1 -m 502 -f 13 -c 55 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#129 stl_service_tool -F 1 -m 502 -f 13 -c 55 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#129 stl_service_tool -F 1 -m 502 -f 13 -c 55 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#130
stl_service_tool -F 1 -m 502 -f 13 -c 56 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#130 stl_service_tool -F 1 -m 502 -f 13 -c 56 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#130 stl_service_tool -F 1 -m 502 -f 13 -c 56 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#131
stl_service_tool -F 1 -m 502 -f 13 -c 57 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#131 stl_service_tool -F 1 -m 502 -f 13 -c 57 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#131 stl_service_tool -F 1 -m 502 -f 13 -c 57 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#132
stl_service_tool -F 1 -m 502 -f 13 -c 58 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#132 stl_service_tool -F 1 -m 502 -f 13 -c 58 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#132 stl_service_tool -F 1 -m 502 -f 13 -c 58 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#133
stl_service_tool -F 1 -m 502 -f 13 -c 59 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#133 stl_service_tool -F 1 -m 502 -f 13 -c 59 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#133 stl_service_tool -F 1 -m 502 -f 13 -c 59 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#134
stl_service_tool -F 1 -m 502 -f 13 -c 60 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#134 stl_service_tool -F 1 -m 502 -f 13 -c 60 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#134 stl_service_tool -F 1 -m 502 -f 13 -c 60 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#135
stl_service_tool -F 1 -m 502 -f 13 -c 61 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#135 stl_service_tool -F 1 -m 502 -f 13 -c 61 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#135 stl_service_tool -F 1 -m 502 -f 13 -c 61 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#136
stl_service_tool -F 1 -m 502 -f 13 -c 62 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#136 stl_service_tool -F 1 -m 502 -f 13 -c 62 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#136 stl_service_tool -F 1 -m 502 -f 13 -c 62 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#137
stl_service_tool -F 1 -m 502 -f 13 -c 63 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#137 stl_service_tool -F 1 -m 502 -f 13 -c 63 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#137 stl_service_tool -F 1 -m 502 -f 13 -c 63 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#138
stl_service_tool -F 1 -m 502 -f 13 -c 64 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#138 stl_service_tool -F 1 -m 502 -f 13 -c 64 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#138 stl_service_tool -F 1 -m 502 -f 13 -c 64 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#139
stl_service_tool -F 1 -m 502 -f 13 -c 65 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#139 stl_service_tool -F 1 -m 502 -f 13 -c 65 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#139 stl_service_tool -F 1 -m 502 -f 13 -c 65 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#140
stl_service_tool -F 1 -m 502 -f 13 -c 66 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#140 stl_service_tool -F 1 -m 502 -f 13 -c 66 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#140 stl_service_tool -F 1 -m 502 -f 13 -c 66 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#141
stl_service_tool -F 1 -m 502 -f 13 -c 67 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#141 stl_service_tool -F 1 -m 502 -f 13 -c 67 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#141 stl_service_tool -F 1 -m 502 -f 13 -c 67 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#142
stl_service_tool -F 1 -m 502 -f 13 -c 68 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#142 stl_service_tool -F 1 -m 502 -f 13 -c 68 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#142 stl_service_tool -F 1 -m 502 -f 13 -c 68 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#143
stl_service_tool -F 1 -m 502 -f 13 -c 69 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#143 stl_service_tool -F 1 -m 502 -f 13 -c 69 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#143 stl_service_tool -F 1 -m 502 -f 13 -c 69 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#144
stl_service_tool -F 1 -m 502 -f 13 -c 70 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#144 stl_service_tool -F 1 -m 502 -f 13 -c 70 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#144 stl_service_tool -F 1 -m 502 -f 13 -c 70 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#145
stl_service_tool -F 1 -m 502 -f 13 -c 71 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#145 stl_service_tool -F 1 -m 502 -f 13 -c 71 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#145 stl_service_tool -F 1 -m 502 -f 13 -c 71 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#146
stl_service_tool -F 1 -m 502 -f 13 -c 72 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#146 stl_service_tool -F 1 -m 502 -f 13 -c 72 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#146 stl_service_tool -F 1 -m 502 -f 13 -c 72 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#147
stl_service_tool -F 1 -m 502 -f 13 -c 73 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#147 stl_service_tool -F 1 -m 502 -f 13 -c 73 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#147 stl_service_tool -F 1 -m 502 -f 13 -c 73 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#148
stl_service_tool -F 1 -m 502 -f 13 -c 74 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#148 stl_service_tool -F 1 -m 502 -f 13 -c 74 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#148 stl_service_tool -F 1 -m 502 -f 13 -c 74 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#149
stl_service_tool -F 1 -m 502 -f 13 -c 75 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#149 stl_service_tool -F 1 -m 502 -f 13 -c 75 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#149 stl_service_tool -F 1 -m 502 -f 13 -c 75 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#150
stl_service_tool -F 1 -m 502 -f 13 -c 76 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#150 stl_service_tool -F 1 -m 502 -f 13 -c 76 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#150 stl_service_tool -F 1 -m 502 -f 13 -c 76 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#151
stl_service_tool -F 1 -m 502 -f 13 -c 77 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#151 stl_service_tool -F 1 -m 502 -f 13 -c 77 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#151 stl_service_tool -F 1 -m 502 -f 13 -c 77 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#152
stl_service_tool -F 1 -m 502 -f 13 -c 78 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#152 stl_service_tool -F 1 -m 502 -f 13 -c 78 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#152 stl_service_tool -F 1 -m 502 -f 13 -c 78 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#153
stl_service_tool -F 1 -m 502 -f 13 -c 80 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#153 stl_service_tool -F 1 -m 502 -f 13 -c 80 -e 18 -l 1 -t 1 : FAIL 负责人: 沈友进" >> /map/stl_fail_result.txt
else
    echo "#153 stl_service_tool -F 1 -m 502 -f 13 -c 80 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#154
stl_service_tool -F 1 -m 328 -f 13 -c 83 -s 0 -e 10 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#154 stl_service_tool -F 1 -m 328 -f 13 -c 83 -s 0 -e 10 -l 1 -t 1 : FAIL 负责人: 张志路" >> /map/stl_fail_result.txt
else
    echo "#154 stl_service_tool -F 1 -m 328 -f 13 -c 83 -s 0 -e 10 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#155
stl_service_tool -F 1 -m 328 -f 13 -c 84 -s 0 -e 34 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#155 stl_service_tool -F 1 -m 328 -f 13 -c 84 -s 0 -e 34 -l 1 -t 1 : FAIL 负责人: 张志路" >> /map/stl_fail_result.txt
else
    echo "#155 stl_service_tool -F 1 -m 328 -f 13 -c 84 -s 0 -e 34 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#156
stl_service_tool -F 1 -m 328 -f 13 -c 85 -s 0 -e 34 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#156 stl_service_tool -F 1 -m 328 -f 13 -c 85 -s 0 -e 34 -l 1 -t 1 : FAIL 负责人: 张志路" >> /map/stl_fail_result.txt
else
    echo "#156 stl_service_tool -F 1 -m 328 -f 13 -c 85 -s 0 -e 34 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#157
stl_service_tool -F 1 -m 328 -f 13 -c 86 -s 0 -e 34 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#157 stl_service_tool -F 1 -m 328 -f 13 -c 86 -s 0 -e 34 -l 1 -t 1 : FAIL 负责人: 张志路" >> /map/stl_fail_result.txt
else
    echo "#157 stl_service_tool -F 1 -m 328 -f 13 -c 86 -s 0 -e 34 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#158
stl_service_tool -F 1 -m 328 -f 13 -c 87 -s 0 -e 34 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#158 stl_service_tool -F 1 -m 328 -f 13 -c 87 -s 0 -e 34 -l 1 -t 1 : FAIL 负责人: 张志路" >> /map/stl_fail_result.txt
else
    echo "#158 stl_service_tool -F 1 -m 328 -f 13 -c 87 -s 0 -e 34 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#159
stl_service_tool -F 1 -m 328 -f 13 -c 88 -s 0 -e 34 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#159 stl_service_tool -F 1 -m 328 -f 13 -c 88 -s 0 -e 34 -l 1 -t 1 : FAIL 负责人: 张志路" >> /map/stl_fail_result.txt
else
    echo "#159 stl_service_tool -F 1 -m 328 -f 13 -c 88 -s 0 -e 34 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#160
stl_service_tool -F 1 -m 225 -f 13 -c 105 -s 27 -e 5 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#160 stl_service_tool -F 1 -m 225 -f 13 -c 105 -s 27 -e 5 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#160 stl_service_tool -F 1 -m 225 -f 13 -c 105 -s 27 -e 5 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#161
stl_service_tool -F 1 -m 225 -f 13 -c 109 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#161 stl_service_tool -F 1 -m 225 -f 13 -c 109 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#161 stl_service_tool -F 1 -m 225 -f 13 -c 109 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#162
stl_service_tool -F 1 -m 303 -f 14 -c 6 -s 0  -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#162 stl_service_tool -F 1 -m 303 -f 14 -c 6 -s 0  -e 19 -l 1 -t 1 : FAIL 负责人: 张世瑶" >> /map/stl_fail_result.txt
else
    echo "#162 stl_service_tool -F 1 -m 303 -f 14 -c 6 -s 0  -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#163
stl_service_tool -F 1 -m 303 -f 14 -c 8 -s 0  -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#163 stl_service_tool -F 1 -m 303 -f 14 -c 8 -s 0  -e 19 -l 1 -t 1 : FAIL 负责人: 张世瑶" >> /map/stl_fail_result.txt
else
    echo "#163 stl_service_tool -F 1 -m 303 -f 14 -c 8 -s 0  -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#164
stl_service_tool -F 1 -m 20 -f 14 -c 11 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#164 stl_service_tool -F 1 -m 20 -f 14 -c 11 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#164 stl_service_tool -F 1 -m 20 -f 14 -c 11 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#165
stl_service_tool -F 1 -m 20 -f 14 -c 12 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#165 stl_service_tool -F 1 -m 20 -f 14 -c 12 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#165 stl_service_tool -F 1 -m 20 -f 14 -c 12 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#166
stl_service_tool -F 1 -m 20 -f 14 -c 21 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#166 stl_service_tool -F 1 -m 20 -f 14 -c 21 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#166 stl_service_tool -F 1 -m 20 -f 14 -c 21 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#167
stl_service_tool -F 1 -m 20 -f 14 -c 22 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#167 stl_service_tool -F 1 -m 20 -f 14 -c 22 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#167 stl_service_tool -F 1 -m 20 -f 14 -c 22 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#168
stl_service_tool -F 1 -m 20 -f 14 -c 23 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#168 stl_service_tool -F 1 -m 20 -f 14 -c 23 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#168 stl_service_tool -F 1 -m 20 -f 14 -c 23 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#169
stl_service_tool -F 1 -m 20 -f 14 -c 24 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#169 stl_service_tool -F 1 -m 20 -f 14 -c 24 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#169 stl_service_tool -F 1 -m 20 -f 14 -c 24 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#170
stl_service_tool -F 1 -m 20 -f 14 -c 25 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#170 stl_service_tool -F 1 -m 20 -f 14 -c 25 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#170 stl_service_tool -F 1 -m 20 -f 14 -c 25 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#171
stl_service_tool -F 1 -m 20 -f 14 -c 26 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#171 stl_service_tool -F 1 -m 20 -f 14 -c 26 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#171 stl_service_tool -F 1 -m 20 -f 14 -c 26 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#172
stl_service_tool -F 1 -m 20 -f 14 -c 27 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#172 stl_service_tool -F 1 -m 20 -f 14 -c 27 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#172 stl_service_tool -F 1 -m 20 -f 14 -c 27 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#173
stl_service_tool -F 1 -m 20 -f 14 -c 28 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#173 stl_service_tool -F 1 -m 20 -f 14 -c 28 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#173 stl_service_tool -F 1 -m 20 -f 14 -c 28 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#174
stl_service_tool -F 1 -m 20 -f 14 -c 29 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#174 stl_service_tool -F 1 -m 20 -f 14 -c 29 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#174 stl_service_tool -F 1 -m 20 -f 14 -c 29 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#175
stl_service_tool -F 1 -m 20 -f 14 -c 30 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#175 stl_service_tool -F 1 -m 20 -f 14 -c 30 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#175 stl_service_tool -F 1 -m 20 -f 14 -c 30 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#176
stl_service_tool -F 1 -m 20 -f 14 -c 31 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#176 stl_service_tool -F 1 -m 20 -f 14 -c 31 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#176 stl_service_tool -F 1 -m 20 -f 14 -c 31 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#177
stl_service_tool -F 1 -m 20 -f 14 -c 32 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#177 stl_service_tool -F 1 -m 20 -f 14 -c 32 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#177 stl_service_tool -F 1 -m 20 -f 14 -c 32 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#178
stl_service_tool -F 1 -m 20 -f 14 -c 33 -s 0 -e 1 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#178 stl_service_tool -F 1 -m 20 -f 14 -c 33 -s 0 -e 1 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#178 stl_service_tool -F 1 -m 20 -f 14 -c 33 -s 0 -e 1 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#179
stl_service_tool -F 1 -m 20 -f 14 -c 34 -s 0 -e 10 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#179 stl_service_tool -F 1 -m 20 -f 14 -c 34 -s 0 -e 10 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#179 stl_service_tool -F 1 -m 20 -f 14 -c 34 -s 0 -e 10 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#180
stl_service_tool -F 1 -m 20 -f 14 -c 35 -s 0 -e 1 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#180 stl_service_tool -F 1 -m 20 -f 14 -c 35 -s 0 -e 1 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#180 stl_service_tool -F 1 -m 20 -f 14 -c 35 -s 0 -e 1 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#181
stl_service_tool -F 1 -m 20 -f 14 -c 36 -s 0 -e 1 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#181 stl_service_tool -F 1 -m 20 -f 14 -c 36 -s 0 -e 1 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#181 stl_service_tool -F 1 -m 20 -f 14 -c 36 -s 0 -e 1 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#182
stl_service_tool -F 1 -m 20 -f 14 -c 37 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#182 stl_service_tool -F 1 -m 20 -f 14 -c 37 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#182 stl_service_tool -F 1 -m 20 -f 14 -c 37 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#183
stl_service_tool -F 1 -m 20 -f 14 -c 38 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#183 stl_service_tool -F 1 -m 20 -f 14 -c 38 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#183 stl_service_tool -F 1 -m 20 -f 14 -c 38 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#184
stl_service_tool -F 1 -m 20 -f 14 -c 39 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#184 stl_service_tool -F 1 -m 20 -f 14 -c 39 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#184 stl_service_tool -F 1 -m 20 -f 14 -c 39 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#185
stl_service_tool -F 1 -m 20 -f 14 -c 40 -s 0 -e 19 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#185 stl_service_tool -F 1 -m 20 -f 14 -c 40 -s 0 -e 19 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#185 stl_service_tool -F 1 -m 20 -f 14 -c 40 -s 0 -e 19 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#186
stl_service_tool -F 1 -m 509 -f 14 -c 42 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#186 stl_service_tool -F 1 -m 509 -f 14 -c 42 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#186 stl_service_tool -F 1 -m 509 -f 14 -c 42 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#187
stl_service_tool -F 1 -m 509 -f 14 -c 43 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#187 stl_service_tool -F 1 -m 509 -f 14 -c 43 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#187 stl_service_tool -F 1 -m 509 -f 14 -c 43 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#188
stl_service_tool -F 1 -m 509 -f 14 -c 44 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#188 stl_service_tool -F 1 -m 509 -f 14 -c 44 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#188 stl_service_tool -F 1 -m 509 -f 14 -c 44 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#189
stl_service_tool -F 1 -m 509 -f 14 -c 45 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#189 stl_service_tool -F 1 -m 509 -f 14 -c 45 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#189 stl_service_tool -F 1 -m 509 -f 14 -c 45 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#190
stl_service_tool -F 1 -m 509 -f 14 -c 46 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#190 stl_service_tool -F 1 -m 509 -f 14 -c 46 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#190 stl_service_tool -F 1 -m 509 -f 14 -c 46 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#191
stl_service_tool -F 1 -m 509 -f 14 -c 47 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#191 stl_service_tool -F 1 -m 509 -f 14 -c 47 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#191 stl_service_tool -F 1 -m 509 -f 14 -c 47 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#192
stl_service_tool -F 1 -m 509 -f 14 -c 48 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#192 stl_service_tool -F 1 -m 509 -f 14 -c 48 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#192 stl_service_tool -F 1 -m 509 -f 14 -c 48 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#193
stl_service_tool -F 1 -m 509 -f 14 -c 49 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#193 stl_service_tool -F 1 -m 509 -f 14 -c 49 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#193 stl_service_tool -F 1 -m 509 -f 14 -c 49 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#194
stl_service_tool -F 1 -m 509 -f 14 -c  50 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#194 stl_service_tool -F 1 -m 509 -f 14 -c  50 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#194 stl_service_tool -F 1 -m 509 -f 14 -c  50 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#195
stl_service_tool -F 1 -m 509 -f 14 -c 52 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#195 stl_service_tool -F 1 -m 509 -f 14 -c 52 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#195 stl_service_tool -F 1 -m 509 -f 14 -c 52 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#196
stl_service_tool -F 1 -m 509 -f 14 -c 53 -s 0 -e 11 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#196 stl_service_tool -F 1 -m 509 -f 14 -c 53 -s 0 -e 11 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#196 stl_service_tool -F 1 -m 509 -f 14 -c 53 -s 0 -e 11 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#197
stl_service_tool -F 1 -m 509 -f 14 -c 54 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#197 stl_service_tool -F 1 -m 509 -f 14 -c 54 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#197 stl_service_tool -F 1 -m 509 -f 14 -c 54 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#198
stl_service_tool -F 1 -m 509 -f 14 -c 55 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#198 stl_service_tool -F 1 -m 509 -f 14 -c 55 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#198 stl_service_tool -F 1 -m 509 -f 14 -c 55 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#199
stl_service_tool -F 1 -m 509 -f 14 -c 56 -s 0 -e 46 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#199 stl_service_tool -F 1 -m 509 -f 14 -c 56 -s 0 -e 46 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#199 stl_service_tool -F 1 -m 509 -f 14 -c 56 -s 0 -e 46 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#200
stl_service_tool -F 1 -m 509 -f 14 -c 57 -s 0 -e 33 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#200 stl_service_tool -F 1 -m 509 -f 14 -c 57 -s 0 -e 33 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#200 stl_service_tool -F 1 -m 509 -f 14 -c 57 -s 0 -e 33 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#201
stl_service_tool -F 1 -m 509 -f 14 -c 58 -s 0 -e 18 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#201 stl_service_tool -F 1 -m 509 -f 14 -c 58 -s 0 -e 18 -l 1 -t 1 : FAIL 负责人: 兰敏刚" >> /map/stl_fail_result.txt
else
    echo "#201 stl_service_tool -F 1 -m 509 -f 14 -c 58 -s 0 -e 18 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#202
stl_service_tool -F 1 -m 228 -f 14 -c 96 -s 0 -e 2 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#202 stl_service_tool -F 1 -m 228 -f 14 -c 96 -s 0 -e 2 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#202 stl_service_tool -F 1 -m 228 -f 14 -c 96 -s 0 -e 2 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#203
stl_service_tool -F 1 -m 228 -f 14 -c 99 -s 27 -e 5 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#203 stl_service_tool -F 1 -m 228 -f 14 -c 99 -s 27 -e 5 -l 1 -t 1 : FAIL 负责人: 孙凯凯" >> /map/stl_fail_result.txt
else
    echo "#203 stl_service_tool -F 1 -m 228 -f 14 -c 99 -s 27 -e 5 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#204
stl_service_tool -F 1 -m 335 -f 15 -c 3 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#204 stl_service_tool -F 1 -m 335 -f 15 -c 3 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#204 stl_service_tool -F 1 -m 335 -f 15 -c 3 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#205
stl_service_tool -F 1 -m 512 -f 15 -c 12 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#205 stl_service_tool -F 1 -m 512 -f 15 -c 12 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#205 stl_service_tool -F 1 -m 512 -f 15 -c 12 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#206
stl_service_tool -F 1 -m 512 -f 15 -c 14 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#206 stl_service_tool -F 1 -m 512 -f 15 -c 14 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#206 stl_service_tool -F 1 -m 512 -f 15 -c 14 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#207
stl_service_tool -F 1 -m 511 -f 15 -c 22 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#207 stl_service_tool -F 1 -m 511 -f 15 -c 22 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#207 stl_service_tool -F 1 -m 511 -f 15 -c 22 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#208
stl_service_tool -F 1 -m 511 -f 15 -c 24 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#208 stl_service_tool -F 1 -m 511 -f 15 -c 24 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#208 stl_service_tool -F 1 -m 511 -f 15 -c 24 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#209
stl_service_tool -F 1 -m 512 -f 15 -c 27 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#209 stl_service_tool -F 1 -m 512 -f 15 -c 27 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#209 stl_service_tool -F 1 -m 512 -f 15 -c 27 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#210
stl_service_tool -F 1 -m 336 -f 15 -c 28 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#210 stl_service_tool -F 1 -m 336 -f 15 -c 28 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#210 stl_service_tool -F 1 -m 336 -f 15 -c 28 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#211
stl_service_tool -F 1 -m 512 -f 15 -c 29 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#211 stl_service_tool -F 1 -m 512 -f 15 -c 29 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#211 stl_service_tool -F 1 -m 512 -f 15 -c 29 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#212
stl_service_tool -F 1 -m 336 -f 15 -c 30 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#212 stl_service_tool -F 1 -m 336 -f 15 -c 30 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#212 stl_service_tool -F 1 -m 336 -f 15 -c 30 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#213
stl_service_tool -F 1 -m 511 -f 15 -c 31 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#213 stl_service_tool -F 1 -m 511 -f 15 -c 31 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#213 stl_service_tool -F 1 -m 511 -f 15 -c 31 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#214
stl_service_tool -F 1 -m 335 -f 15 -c 32 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#214 stl_service_tool -F 1 -m 335 -f 15 -c 32 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#214 stl_service_tool -F 1 -m 335 -f 15 -c 32 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#215
stl_service_tool -F 1 -m 511 -f 15 -c 33 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#215 stl_service_tool -F 1 -m 511 -f 15 -c 33 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#215 stl_service_tool -F 1 -m 511 -f 15 -c 33 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#216
stl_service_tool -F 1 -m 335 -f 15 -c 34 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#216 stl_service_tool -F 1 -m 335 -f 15 -c 34 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#216 stl_service_tool -F 1 -m 335 -f 15 -c 34 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#217
stl_service_tool -F 1 -m 504 -f 15 -c 35 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#217 stl_service_tool -F 1 -m 504 -f 15 -c 35 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#217 stl_service_tool -F 1 -m 504 -f 15 -c 35 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#218
stl_service_tool -F 1 -m 504 -f 15 -c 36 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#218 stl_service_tool -F 1 -m 504 -f 15 -c 36 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#218 stl_service_tool -F 1 -m 504 -f 15 -c 36 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#219
stl_service_tool -F 1 -m 504 -f 15 -c 37 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#219 stl_service_tool -F 1 -m 504 -f 15 -c 37 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#219 stl_service_tool -F 1 -m 504 -f 15 -c 37 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#220
stl_service_tool -F 1 -m 504 -f 15 -c 38 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#220 stl_service_tool -F 1 -m 504 -f 15 -c 38 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#220 stl_service_tool -F 1 -m 504 -f 15 -c 38 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#221
stl_service_tool -F 1 -m 504 -f 15 -c 39 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#221 stl_service_tool -F 1 -m 504 -f 15 -c 39 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#221 stl_service_tool -F 1 -m 504 -f 15 -c 39 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#222
stl_service_tool -F 1 -m 504 -f 15 -c 40 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#222 stl_service_tool -F 1 -m 504 -f 15 -c 40 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#222 stl_service_tool -F 1 -m 504 -f 15 -c 40 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#223
stl_service_tool -F 1 -m 512 -f 15 -c 41 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#223 stl_service_tool -F 1 -m 512 -f 15 -c 41 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#223 stl_service_tool -F 1 -m 512 -f 15 -c 41 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#224
stl_service_tool -F 1 -m 512 -f 15 -c 42 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#224 stl_service_tool -F 1 -m 512 -f 15 -c 42 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#224 stl_service_tool -F 1 -m 512 -f 15 -c 42 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#225
stl_service_tool -F 1 -m 512 -f 15 -c 43 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#225 stl_service_tool -F 1 -m 512 -f 15 -c 43 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#225 stl_service_tool -F 1 -m 512 -f 15 -c 43 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#226
stl_service_tool -F 1 -m 512 -f 15 -c 44 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#226 stl_service_tool -F 1 -m 512 -f 15 -c 44 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#226 stl_service_tool -F 1 -m 512 -f 15 -c 44 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#227
stl_service_tool -F 1 -m 512 -f 15 -c 45 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#227 stl_service_tool -F 1 -m 512 -f 15 -c 45 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#227 stl_service_tool -F 1 -m 512 -f 15 -c 45 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#228
stl_service_tool -F 1 -m 504 -f 15 -c 46 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#228 stl_service_tool -F 1 -m 504 -f 15 -c 46 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#228 stl_service_tool -F 1 -m 504 -f 15 -c 46 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#229
stl_service_tool -F 1 -m 504 -f 15 -c 47 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#229 stl_service_tool -F 1 -m 504 -f 15 -c 47 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#229 stl_service_tool -F 1 -m 504 -f 15 -c 47 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#230
stl_service_tool -F 1 -m 503 -f 15 -c 48 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#230 stl_service_tool -F 1 -m 503 -f 15 -c 48 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#230 stl_service_tool -F 1 -m 503 -f 15 -c 48 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#231
stl_service_tool -F 1 -m 503 -f 15 -c 49 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#231 stl_service_tool -F 1 -m 503 -f 15 -c 49 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#231 stl_service_tool -F 1 -m 503 -f 15 -c 49 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#232
stl_service_tool -F 1 -m 503 -f 15 -c 50 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#232 stl_service_tool -F 1 -m 503 -f 15 -c 50 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#232 stl_service_tool -F 1 -m 503 -f 15 -c 50 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#233
stl_service_tool -F 1 -m 503 -f 15 -c 51 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#233 stl_service_tool -F 1 -m 503 -f 15 -c 51 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#233 stl_service_tool -F 1 -m 503 -f 15 -c 51 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#234
stl_service_tool -F 1 -m 503 -f 15 -c 52 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#234 stl_service_tool -F 1 -m 503 -f 15 -c 52 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#234 stl_service_tool -F 1 -m 503 -f 15 -c 52 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#235
stl_service_tool -F 1 -m 503 -f 15 -c 53 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#235 stl_service_tool -F 1 -m 503 -f 15 -c 53 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#235 stl_service_tool -F 1 -m 503 -f 15 -c 53 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#236
stl_service_tool -F 1 -m 511 -f 15 -c 54 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#236 stl_service_tool -F 1 -m 511 -f 15 -c 54 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#236 stl_service_tool -F 1 -m 511 -f 15 -c 54 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#237
stl_service_tool -F 1 -m 511 -f 15 -c 55 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#237 stl_service_tool -F 1 -m 511 -f 15 -c 55 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#237 stl_service_tool -F 1 -m 511 -f 15 -c 55 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#238
stl_service_tool -F 1 -m 511 -f 15 -c 56 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#238 stl_service_tool -F 1 -m 511 -f 15 -c 56 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#238 stl_service_tool -F 1 -m 511 -f 15 -c 56 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#239
stl_service_tool -F 1 -m 511 -f 15 -c 57 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#239 stl_service_tool -F 1 -m 511 -f 15 -c 57 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#239 stl_service_tool -F 1 -m 511 -f 15 -c 57 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#240
stl_service_tool -F 1 -m 511 -f 15 -c 58 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#240 stl_service_tool -F 1 -m 511 -f 15 -c 58 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#240 stl_service_tool -F 1 -m 511 -f 15 -c 58 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#241
stl_service_tool -F 1 -m 503 -f 15 -c 59 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#241 stl_service_tool -F 1 -m 503 -f 15 -c 59 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#241 stl_service_tool -F 1 -m 503 -f 15 -c 59 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#242
stl_service_tool -F 1 -m 503 -f 15 -c 60 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#242 stl_service_tool -F 1 -m 503 -f 15 -c 60 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#242 stl_service_tool -F 1 -m 503 -f 15 -c 60 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#243
stl_service_tool -F 1 -m 511 -f 15 -c 81 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#243 stl_service_tool -F 1 -m 511 -f 15 -c 81 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#243 stl_service_tool -F 1 -m 511 -f 15 -c 81 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#244
stl_service_tool -F 1 -m 511 -f 15 -c 82 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#244 stl_service_tool -F 1 -m 511 -f 15 -c 82 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#244 stl_service_tool -F 1 -m 511 -f 15 -c 82 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#245
stl_service_tool -F 1 -m 512 -f 15 -c 83 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#245 stl_service_tool -F 1 -m 512 -f 15 -c 83 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#245 stl_service_tool -F 1 -m 512 -f 15 -c 83 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#246
stl_service_tool -F 1 -m 512 -f 15 -c 84 -s 000 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#246 stl_service_tool -F 1 -m 512 -f 15 -c 84 -s 000 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#246 stl_service_tool -F 1 -m 512 -f 15 -c 84 -s 000 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#247
stl_service_tool -F 1 -m 335 -f 15 -c 85 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#247 stl_service_tool -F 1 -m 335 -f 15 -c 85 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#247 stl_service_tool -F 1 -m 335 -f 15 -c 85 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#248
stl_service_tool -F 1 -m 335 -f 15 -c 86 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#248 stl_service_tool -F 1 -m 335 -f 15 -c 86 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#248 stl_service_tool -F 1 -m 335 -f 15 -c 86 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#249
stl_service_tool -F 1 -m 335 -f 15 -c 87 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#249 stl_service_tool -F 1 -m 335 -f 15 -c 87 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#249 stl_service_tool -F 1 -m 335 -f 15 -c 87 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#250
stl_service_tool -F 1 -m 336 -f 15 -c 88 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#250 stl_service_tool -F 1 -m 336 -f 15 -c 88 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#250 stl_service_tool -F 1 -m 336 -f 15 -c 88 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#251
stl_service_tool -F 1 -m 336 -f 15 -c 89 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#251 stl_service_tool -F 1 -m 336 -f 15 -c 89 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#251 stl_service_tool -F 1 -m 336 -f 15 -c 89 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#252
stl_service_tool -F 1 -m 336 -f 15 -c 90 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#252 stl_service_tool -F 1 -m 336 -f 15 -c 90 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#252 stl_service_tool -F 1 -m 336 -f 15 -c 90 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#253
stl_service_tool -F 1 -m 335 -f 15 -c 91 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#253 stl_service_tool -F 1 -m 335 -f 15 -c 91 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#253 stl_service_tool -F 1 -m 335 -f 15 -c 91 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#254
stl_service_tool -F 1 -m 335 -f 15 -c 92 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#254 stl_service_tool -F 1 -m 335 -f 15 -c 92 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#254 stl_service_tool -F 1 -m 335 -f 15 -c 92 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#255
stl_service_tool -F 1 -m 335 -f 15 -c 93 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#255 stl_service_tool -F 1 -m 335 -f 15 -c 93 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#255 stl_service_tool -F 1 -m 335 -f 15 -c 93 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#256
stl_service_tool -F 1 -m 335 -f 15 -c 96 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#256 stl_service_tool -F 1 -m 335 -f 15 -c 96 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#256 stl_service_tool -F 1 -m 335 -f 15 -c 96 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#257
stl_service_tool -F 1 -m 335 -f 15 -c 97 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#257 stl_service_tool -F 1 -m 335 -f 15 -c 97 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#257 stl_service_tool -F 1 -m 335 -f 15 -c 97 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#258
stl_service_tool -F 1 -m 335 -f 15 -c 98 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#258 stl_service_tool -F 1 -m 335 -f 15 -c 98 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#258 stl_service_tool -F 1 -m 335 -f 15 -c 98 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#259
stl_service_tool -F 1 -m 336 -f 15 -c 105 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#259 stl_service_tool -F 1 -m 336 -f 15 -c 105 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#259 stl_service_tool -F 1 -m 336 -f 15 -c 105 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#260
stl_service_tool -F 1 -m 336 -f 15 -c 106 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#260 stl_service_tool -F 1 -m 336 -f 15 -c 106 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#260 stl_service_tool -F 1 -m 336 -f 15 -c 106 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#261
stl_service_tool -F 1 -m 336 -f 15 -c 107 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#261 stl_service_tool -F 1 -m 336 -f 15 -c 107 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#261 stl_service_tool -F 1 -m 336 -f 15 -c 107 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#262
stl_service_tool -F 1 -m 336 -f 15 -c 110 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#262 stl_service_tool -F 1 -m 336 -f 15 -c 110 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#262 stl_service_tool -F 1 -m 336 -f 15 -c 110 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#263
stl_service_tool -F 1 -m 336 -f 15 -c 111 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#263 stl_service_tool -F 1 -m 336 -f 15 -c 111 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#263 stl_service_tool -F 1 -m 336 -f 15 -c 111 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#264
stl_service_tool -F 1 -m 336 -f 15 -c 112 -s 0 -e 6 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#264 stl_service_tool -F 1 -m 336 -f 15 -c 112 -s 0 -e 6 -l 1 -t 1 : FAIL 负责人: 叶宇欣" >> /map/stl_fail_result.txt
else
    echo "#264 stl_service_tool -F 1 -m 336 -f 15 -c 112 -s 0 -e 6 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

echo 1 > /sys/devices/system/bpu/bpu0/power_enable

#265
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 3 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#265 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 3 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#265 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 3 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#266
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 4 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#266 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 4 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#266 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 4 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#267
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 5 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#267 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 5 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#267 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 5 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#268
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 6 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#268 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 6 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#268 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 6 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#269
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 7 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#269 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 7 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#269 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 7 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#270
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 8 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#270 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 8 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#270 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 8 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#271
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 9 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#271 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 9 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#271 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 9 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#272
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 10 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#272 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 10 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#272 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 10 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#273
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 11 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#273 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 11 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#273 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 11 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#274
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 12 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#274 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 12 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#274 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 12 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#275
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 13 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#275 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 13 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#275 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 13 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#276
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 14 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#276 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 14 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#276 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 14 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#277
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 15 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#277 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 15 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#277 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 15 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#278
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 16 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#278 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 16 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#278 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 16 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#279
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 17 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#279 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 17 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#279 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 17 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#280
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 18 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#280 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 18 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#280 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 18 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#281
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 19 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#281 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 19 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#281 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 19 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#282
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 20 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#282 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 20 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#282 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 20 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#283
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 21 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#283 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 21 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#283 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 21 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#284
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 22 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#284 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 22 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#284 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 22 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#285
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 23 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#285 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 23 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#285 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 23 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#286
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 24 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#286 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 24 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#286 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 24 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#287
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 25 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#287 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 25 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#287 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 25 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#288
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 26 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#288 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 26 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#288 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 26 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#289
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 27 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#289 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 27 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#289 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 27 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#290
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 28 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#290 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 28 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#290 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 28 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#291
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 29 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#291 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 29 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#291 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 29 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#292
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 30 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#292 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 30 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#292 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 30 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#293
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 31 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#293 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 31 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#293 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 31 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#294
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 32 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#294 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 32 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#294 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 32 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#295
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 33 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#295 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 33 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#295 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 33 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#296
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 34 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#296 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 34 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#296 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 34 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#297
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 35 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#297 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 35 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#297 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 35 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#298
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 36 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#298 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 36 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#298 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 36 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#299
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 37 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#299 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 37 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#299 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 37 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#300
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 38 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#300 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 38 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#300 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 38 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#301
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 39 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#301 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 39 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#301 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 39 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#302
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 40 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#302 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 40 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#302 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 40 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#303
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 41 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#303 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 41 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#303 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 41 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#304
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 42 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#304 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 42 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#304 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 42 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#305
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 43 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#305 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 43 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#305 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 43 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#306
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 44 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#306 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 44 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#306 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 44 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#307
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 45 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#307 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 45 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#307 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 45 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#308
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 46 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#308 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 46 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#308 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 46 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#309
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 47 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#309 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 47 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#309 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 47 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#310
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 48 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#310 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 48 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#310 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 48 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#311
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 49 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#311 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 49 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#311 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 49 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#312
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 50 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#312 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 50 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#312 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 50 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#313
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 51 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#313 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 51 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#313 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 51 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#314
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 52 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#314 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 52 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#314 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 52 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#315
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 53 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#315 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 53 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#315 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 53 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#316
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 54 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#316 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 54 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#316 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 54 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#317
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 55 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#317 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 55 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#317 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 55 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#318
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 56 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#318 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 56 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#318 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 56 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#319
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 57 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#319 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 57 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#319 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 57 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#320
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 58 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#320 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 58 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#320 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 58 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#321
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 59 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#321 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 59 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#321 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 59 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#322
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 60 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#322 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 60 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#322 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 60 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#323
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 61 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#323 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 61 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#323 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 61 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#324
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 62 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#324 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 62 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#324 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 62 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#325
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 63 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#325 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 63 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#325 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 63 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#326
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 64 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#326 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 64 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#326 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 64 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#327
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 65 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#327 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 65 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#327 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 65 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#328
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 66 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#328 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 66 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#328 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 66 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#329
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 67 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#329 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 67 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#329 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 67 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#330
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 68 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#330 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 68 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#330 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 68 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#331
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 69 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#331 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 69 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#331 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 69 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#332
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 70 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#332 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 70 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#332 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 70 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#333
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 71 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#333 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 71 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#333 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 71 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#334
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 72 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#334 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 72 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#334 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 72 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#335
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 73 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#335 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 73 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#335 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 73 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#336
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 74 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#336 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 74 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#336 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 74 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#337
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 75 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#337 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 75 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#337 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 75 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#338
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 76 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#338 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 76 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#338 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 76 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#339
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 77 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#339 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 77 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#339 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 77 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#340
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 78 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#340 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 78 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#340 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 78 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#341
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 79 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#341 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 79 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#341 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 79 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#342
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 80 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#342 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 80 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#342 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 80 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#343
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 81 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#343 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 81 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#343 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 81 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#344
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 82 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#344 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 82 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#344 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 82 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#345
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 83 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#345 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 83 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#345 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 83 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#346
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 84 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#346 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 84 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#346 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 84 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#347
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 85 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#347 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 85 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#347 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 85 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#348
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 86 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#348 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 86 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#348 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 86 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#349
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 87 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#349 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 87 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#349 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 87 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#350
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 88 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#350 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 88 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#350 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 88 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#351
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 89 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#351 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 89 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#351 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 89 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#352
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 90 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#352 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 90 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#352 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 90 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#353
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 91 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#353 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 91 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#353 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 91 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#354
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 92 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#354 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 92 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#354 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 92 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#355
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 93 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#355 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 93 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#355 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 93 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#356
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 94 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#356 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 94 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#356 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 94 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#357
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 95 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#357 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 95 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#357 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 95 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#358
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 96 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#358 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 96 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#358 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 96 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#359
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 97 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#359 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 97 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#359 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 97 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#360
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 98 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#360 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 98 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#360 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 98 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#361
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 99 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#361 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 99 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#361 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 99 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#362
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 100 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#362 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 100 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#362 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 100 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#363
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 101 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#363 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 101 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#363 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 101 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#364
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 102 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#364 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 102 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#364 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 102 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#365
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 103 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#365 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 103 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#365 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 103 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#366
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 104 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#366 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 104 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#366 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 104 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#367
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 105 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#367 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 105 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#367 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 105 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#368
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 106 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#368 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 106 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#368 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 106 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#369
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 107 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#369 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 107 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#369 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 107 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#370
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 108 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#370 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 108 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#370 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 108 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#371
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 109 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#371 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 109 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#371 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 109 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#372
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 110 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#372 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 110 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#372 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 110 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#373
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 111 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#373 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 111 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#373 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 111 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#374
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 112 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#374 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 112 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#374 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 112 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#375
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 113 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#375 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 113 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#375 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 113 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#376
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 114 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#376 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 114 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#376 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 114 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#377
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 115 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#377 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 115 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#377 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 115 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#378
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 116 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#378 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 116 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#378 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 116 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#379
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 117 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#379 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 117 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#379 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 117 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#380
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 118 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#380 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 118 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#380 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 118 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#381
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 119 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#381 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 119 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#381 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 119 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#382
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 120 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#382 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 120 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#382 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 120 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#383
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 121 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#383 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 121 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#383 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 121 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#384
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 122 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#384 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 122 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#384 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 122 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#385
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 123 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#385 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 123 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#385 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 123 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#386
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 124 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#386 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 124 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#386 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 124 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#387
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 125 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#387 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 125 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#387 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 125 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#388
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 126 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#388 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 126 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#388 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 126 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#389
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 127 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#389 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 127 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#389 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 127 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#390
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 128 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#390 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 128 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#390 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 128 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#391
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 129 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#391 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 129 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#391 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 129 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#392
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 130 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#392 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 130 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#392 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 130 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#393
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 131 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#393 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 131 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#393 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 131 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#394
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 132 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#394 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 132 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#394 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 132 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#395
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 133 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#395 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 133 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#395 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 133 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#396
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 134 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#396 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 134 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#396 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 134 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#397
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 135 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#397 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 135 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#397 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 135 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#398
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 136 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#398 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 136 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#398 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 136 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#399
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 137 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#399 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 137 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#399 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 137 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#400
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 138 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#400 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 138 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#400 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 138 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#401
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 139 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#401 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 139 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#401 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 139 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#402
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 140 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#402 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 140 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#402 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 140 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#403
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 141 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#403 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 141 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#403 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 141 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#404
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 142 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#404 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 142 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#404 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 142 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#405
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 143 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#405 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 143 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#405 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 143 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#406
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 144 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#406 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 144 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#406 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 144 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#407
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 145 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#407 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 145 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#407 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 145 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#408
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 146 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#408 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 146 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#408 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 146 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#409
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 147 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#409 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 147 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#409 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 147 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#410
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 148 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#410 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 148 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#410 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 148 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#411
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 149 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#411 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 149 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#411 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 149 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#412
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 150 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#412 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 150 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#412 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 150 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#413
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 151 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#413 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 151 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#413 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 151 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#414
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 152 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#414 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 152 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#414 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 152 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#415
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 153 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#415 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 153 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#415 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 153 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#416
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 154 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#416 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 154 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#416 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 154 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#417
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 155 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#417 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 155 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#417 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 155 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#418
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 156 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#418 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 156 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#418 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 156 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#419
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 157 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#419 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 157 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#419 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 157 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#420
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 158 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#420 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 158 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#420 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 158 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#421
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 159 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#421 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 159 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#421 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 159 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#422
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 160 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#422 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 160 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#422 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 160 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#423
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 161 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#423 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 161 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#423 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 161 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#424
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 162 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#424 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 162 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#424 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 162 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#425
stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 163 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#425 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 163 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#425 stl_service_tool -F 1 -f 17 -m 376 -e 2 -c 163 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#426
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 3 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#426 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 3 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#426 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 3 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#427
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 4 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#427 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 4 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#427 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 4 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#428
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 5 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#428 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 5 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#428 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 5 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#429
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 6 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#429 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 6 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#429 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 6 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#430
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 7 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#430 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 7 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#430 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 7 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#431
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 8 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#431 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 8 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#431 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 8 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#432
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 9 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#432 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 9 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#432 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 9 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#433
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 10 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#433 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 10 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#433 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 10 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#434
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 11 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#434 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 11 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#434 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 11 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#435
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 12 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#435 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 12 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#435 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 12 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#436
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 13 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#436 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 13 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#436 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 13 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#437
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 14 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#437 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 14 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#437 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 14 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#438
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 15 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#438 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 15 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#438 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 15 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#439
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 16 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#439 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 16 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#439 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 16 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#440
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 17 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#440 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 17 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#440 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 17 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#441
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 18 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#441 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 18 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#441 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 18 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#442
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 19 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#442 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 19 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#442 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 19 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#443
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 20 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#443 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 20 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#443 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 20 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#444
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 21 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#444 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 21 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#444 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 21 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#445
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 22 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#445 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 22 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#445 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 22 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#446
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 23 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#446 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 23 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#446 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 23 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#447
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 24 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#447 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 24 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#447 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 24 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#448
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 25 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#448 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 25 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#448 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 25 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#449
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 26 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#449 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 26 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#449 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 26 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#450
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 27 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#450 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 27 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#450 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 27 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#451
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 28 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#451 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 28 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#451 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 28 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#452
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 29 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#452 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 29 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#452 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 29 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#453
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 30 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#453 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 30 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#453 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 30 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#454
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 31 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#454 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 31 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#454 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 31 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#455
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 32 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#455 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 32 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#455 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 32 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#456
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 33 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#456 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 33 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#456 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 33 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#457
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 34 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#457 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 34 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#457 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 34 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#458
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 35 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#458 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 35 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#458 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 35 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#459
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 36 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#459 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 36 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#459 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 36 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#460
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 37 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#460 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 37 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#460 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 37 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#461
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 38 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#461 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 38 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#461 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 38 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#462
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 39 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#462 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 39 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#462 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 39 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#463
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 40 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#463 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 40 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#463 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 40 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#464
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 41 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#464 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 41 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#464 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 41 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#465
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 42 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#465 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 42 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#465 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 42 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#466
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 43 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#466 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 43 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#466 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 43 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#467
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 44 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#467 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 44 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#467 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 44 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#468
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 45 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#468 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 45 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#468 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 45 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#469
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 46 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#469 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 46 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#469 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 46 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#470
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 47 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#470 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 47 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#470 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 47 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#471
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 48 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#471 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 48 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#471 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 48 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#472
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 49 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#472 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 49 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#472 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 49 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#473
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 50 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#473 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 50 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#473 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 50 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#474
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 51 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#474 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 51 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#474 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 51 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#475
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 52 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#475 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 52 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#475 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 52 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#476
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 53 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#476 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 53 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#476 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 53 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#477
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 54 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#477 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 54 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#477 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 54 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#478
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 55 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#478 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 55 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#478 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 55 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#479
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 56 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#479 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 56 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#479 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 56 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#480
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 57 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#480 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 57 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#480 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 57 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#481
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 58 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#481 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 58 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#481 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 58 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#482
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 59 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#482 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 59 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#482 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 59 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#483
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 60 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#483 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 60 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#483 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 60 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#484
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 61 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#484 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 61 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#484 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 61 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#485
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 62 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#485 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 62 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#485 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 62 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#486
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 63 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#486 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 63 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#486 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 63 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#487
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 64 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#487 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 64 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#487 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 64 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#488
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 65 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#488 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 65 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#488 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 65 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#489
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 66 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#489 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 66 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#489 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 66 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#490
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 67 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#490 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 67 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#490 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 67 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#491
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 68 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#491 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 68 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#491 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 68 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#492
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 69 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#492 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 69 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#492 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 69 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#493
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 70 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#493 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 70 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#493 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 70 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#494
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 71 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#494 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 71 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#494 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 71 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#495
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 72 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#495 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 72 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#495 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 72 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#496
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 73 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#496 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 73 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#496 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 73 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#497
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 74 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#497 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 74 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#497 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 74 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#498
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 75 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#498 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 75 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#498 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 75 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#499
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 76 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#499 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 76 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#499 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 76 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#500
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 77 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#500 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 77 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#500 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 77 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#501
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 78 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#501 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 78 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#501 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 78 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#502
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 79 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#502 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 79 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#502 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 79 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#503
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 80 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#503 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 80 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#503 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 80 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#504
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 81 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#504 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 81 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#504 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 81 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#505
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 82 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#505 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 82 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#505 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 82 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#506
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 83 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#506 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 83 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#506 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 83 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#507
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 84 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#507 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 84 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#507 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 84 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#508
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 85 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#508 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 85 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#508 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 85 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#509
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 86 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#509 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 86 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#509 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 86 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#510
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 87 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#510 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 87 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#510 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 87 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#511
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 88 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#511 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 88 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#511 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 88 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#512
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 89 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#512 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 89 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#512 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 89 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#513
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 90 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#513 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 90 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#513 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 90 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#514
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 91 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#514 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 91 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#514 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 91 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#515
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 92 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#515 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 92 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#515 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 92 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#516
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 93 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#516 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 93 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#516 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 93 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#517
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 94 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#517 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 94 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#517 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 94 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#518
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 95 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#518 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 95 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#518 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 95 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#519
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 96 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#519 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 96 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#519 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 96 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#520
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 97 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#520 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 97 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#520 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 97 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#521
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 98 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#521 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 98 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#521 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 98 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#522
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 99 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#522 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 99 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#522 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 99 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#523
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 100 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#523 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 100 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#523 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 100 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#524
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 101 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#524 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 101 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#524 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 101 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#525
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 102 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#525 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 102 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#525 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 102 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#526
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 103 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#526 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 103 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#526 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 103 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#527
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 104 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#527 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 104 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#527 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 104 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#528
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 105 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#528 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 105 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#528 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 105 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#529
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 106 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#529 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 106 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#529 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 106 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#530
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 107 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#530 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 107 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#530 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 107 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#531
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 108 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#531 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 108 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#531 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 108 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#532
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 109 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#532 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 109 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#532 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 109 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#533
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 110 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#533 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 110 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#533 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 110 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#534
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 111 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#534 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 111 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#534 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 111 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#535
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 112 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#535 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 112 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#535 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 112 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#536
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 113 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#536 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 113 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#536 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 113 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#537
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 114 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#537 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 114 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#537 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 114 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#538
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 115 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#538 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 115 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#538 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 115 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#539
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 116 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#539 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 116 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#539 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 116 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#540
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 117 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#540 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 117 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#540 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 117 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#541
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 118 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#541 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 118 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#541 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 118 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#542
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 119 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#542 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 119 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#542 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 119 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#543
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 120 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#543 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 120 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#543 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 120 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#544
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 121 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#544 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 121 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#544 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 121 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#545
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 122 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#545 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 122 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#545 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 122 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#546
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 123 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#546 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 123 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#546 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 123 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#547
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 124 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#547 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 124 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#547 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 124 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#548
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 125 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#548 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 125 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#548 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 125 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#549
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 126 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#549 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 126 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#549 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 126 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#550
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 127 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#550 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 127 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#550 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 127 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#551
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 128 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#551 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 128 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#551 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 128 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#552
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 129 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#552 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 129 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#552 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 129 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#553
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 130 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#553 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 130 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#553 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 130 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#554
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 131 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#554 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 131 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#554 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 131 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#555
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 132 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#555 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 132 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#555 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 132 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#556
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 133 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#556 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 133 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#556 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 133 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#557
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 134 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#557 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 134 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#557 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 134 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#558
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 135 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#558 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 135 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#558 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 135 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#559
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 136 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#559 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 136 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#559 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 136 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#560
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 137 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#560 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 137 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#560 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 137 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#561
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 138 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#561 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 138 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#561 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 138 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#562
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 139 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#562 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 139 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#562 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 139 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#563
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 140 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#563 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 140 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#563 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 140 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#564
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 141 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#564 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 141 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#564 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 141 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#565
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 142 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#565 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 142 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#565 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 142 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#566
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 143 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#566 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 143 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#566 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 143 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#567
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 144 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#567 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 144 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#567 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 144 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#568
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 145 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#568 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 145 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#568 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 145 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#569
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 146 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#569 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 146 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#569 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 146 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#570
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 147 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#570 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 147 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#570 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 147 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#571
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 148 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#571 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 148 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#571 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 148 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#572
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 149 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#572 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 149 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#572 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 149 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#573
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 150 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#573 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 150 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#573 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 150 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#574
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 151 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#574 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 151 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#574 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 151 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#575
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 152 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#575 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 152 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#575 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 152 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#576
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 153 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#576 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 153 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#576 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 153 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#577
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 154 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#577 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 154 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#577 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 154 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#578
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 155 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#578 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 155 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#578 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 155 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#579
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 156 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#579 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 156 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#579 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 156 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#580
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 157 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#580 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 157 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#580 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 157 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#581
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 158 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#581 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 158 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#581 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 158 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#582
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 159 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#582 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 159 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#582 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 159 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#583
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 160 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#583 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 160 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#583 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 160 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#584
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 161 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#584 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 161 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#584 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 161 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#585
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 162 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#585 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 162 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#585 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 162 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#586
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 163 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#586 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 163 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#586 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 163 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#587
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 164 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#587 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 164 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#587 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 164 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#588
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 165 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#588 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 165 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#588 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 165 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#589
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 166 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#589 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 166 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#589 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 166 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#590
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 167 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#590 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 167 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#590 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 167 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#591
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 168 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#591 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 168 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#591 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 168 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#592
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 169 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#592 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 169 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#592 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 169 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#593
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 170 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#593 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 170 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#593 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 170 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#594
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 171 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#594 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 171 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#594 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 171 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#595
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 172 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#595 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 172 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#595 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 172 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#596
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 173 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#596 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 173 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#596 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 173 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#597
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 174 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#597 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 174 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#597 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 174 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#598
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 175 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#598 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 175 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#598 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 175 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#599
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 176 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#599 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 176 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#599 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 176 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#600
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 177 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#600 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 177 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#600 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 177 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#601
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 178 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#601 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 178 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#601 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 178 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#602
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 179 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#602 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 179 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#602 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 179 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#603
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 180 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#603 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 180 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#603 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 180 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#604
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 181 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#604 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 181 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#604 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 181 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#605
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 182 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#605 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 182 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#605 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 182 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#606
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 183 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#606 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 183 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#606 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 183 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#607
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 184 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#607 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 184 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#607 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 184 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#608
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 185 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#608 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 185 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#608 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 185 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#609
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 186 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#609 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 186 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#609 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 186 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#610
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 187 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#610 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 187 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#610 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 187 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#611
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 188 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#611 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 188 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#611 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 188 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#612
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 189 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#612 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 189 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#612 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 189 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#613
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 190 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#613 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 190 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#613 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 190 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#614
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 191 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#614 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 191 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#614 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 191 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#615
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 192 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#615 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 192 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#615 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 192 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#616
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 193 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#616 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 193 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#616 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 193 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#617
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 194 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#617 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 194 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#617 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 194 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#618
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 195 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#618 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 195 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#618 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 195 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#619
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 196 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#619 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 196 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#619 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 196 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#620
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 197 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#620 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 197 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#620 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 197 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#621
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 198 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#621 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 198 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#621 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 198 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#622
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 199 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#622 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 199 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#622 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 199 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#623
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 200 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#623 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 200 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#623 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 200 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#624
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 201 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#624 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 201 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#624 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 201 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#625
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 202 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#625 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 202 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#625 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 202 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#626
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 203 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#626 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 203 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#626 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 203 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#627
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 204 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#627 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 204 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#627 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 204 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#628
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 205 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#628 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 205 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#628 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 205 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#629
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 206 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#629 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 206 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#629 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 206 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#630
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 207 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#630 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 207 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#630 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 207 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#631
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 208 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#631 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 208 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#631 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 208 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#632
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 209 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#632 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 209 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#632 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 209 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#633
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 210 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#633 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 210 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#633 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 210 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#634
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 211 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#634 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 211 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#634 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 211 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#635
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 212 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#635 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 212 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#635 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 212 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#636
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 213 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#636 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 213 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#636 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 213 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#637
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 214 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#637 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 214 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#637 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 214 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#638
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 215 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#638 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 215 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#638 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 215 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#639
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 216 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#639 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 216 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#639 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 216 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#640
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 217 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#640 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 217 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#640 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 217 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#641
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 218 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#641 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 218 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#641 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 218 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#642
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 219 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#642 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 219 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#642 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 219 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#643
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 220 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#643 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 220 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#643 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 220 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#644
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 221 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#644 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 221 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#644 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 221 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#645
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 222 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#645 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 222 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#645 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 222 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#646
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 223 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#646 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 223 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#646 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 223 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#647
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 224 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#647 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 224 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#647 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 224 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#648
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 225 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#648 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 225 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#648 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 225 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#649
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 226 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#649 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 226 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#649 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 226 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#650
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 227 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#650 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 227 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#650 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 227 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#651
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 228 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#651 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 228 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#651 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 228 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#652
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 229 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#652 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 229 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#652 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 229 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#653
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 230 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#653 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 230 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#653 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 230 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#654
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 231 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#654 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 231 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#654 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 231 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#655
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 232 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#655 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 232 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#655 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 232 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#656
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 233 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#656 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 233 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#656 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 233 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#657
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 234 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#657 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 234 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#657 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 234 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#658
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 235 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#658 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 235 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#658 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 235 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#659
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 236 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#659 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 236 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#659 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 236 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#660
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 237 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#660 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 237 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#660 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 237 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#661
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 238 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#661 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 238 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#661 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 238 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#662
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 239 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#662 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 239 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#662 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 239 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#663
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 240 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#663 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 240 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#663 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 240 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#664
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 241 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#664 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 241 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#664 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 241 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#665
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 242 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#665 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 242 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#665 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 242 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#666
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 243 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#666 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 243 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#666 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 243 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#667
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 244 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#667 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 244 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#667 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 244 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#668
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 245 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#668 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 245 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#668 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 245 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#669
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 246 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#669 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 246 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#669 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 246 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#670
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 247 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#670 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 247 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#670 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 247 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#671
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 248 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#671 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 248 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#671 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 248 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#672
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 249 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#672 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 249 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#672 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 249 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#673
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 250 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#673 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 250 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#673 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 250 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#674
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 251 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#674 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 251 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#674 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 251 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#675
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 252 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#675 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 252 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#675 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 252 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#676
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 253 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#676 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 253 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#676 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 253 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#677
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 254 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#677 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 254 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#677 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 254 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#678
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 255 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#678 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 255 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#678 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 255 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#679
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 256 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#679 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 256 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#679 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 256 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#680
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 257 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#680 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 257 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#680 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 257 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#681
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 258 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#681 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 258 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#681 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 258 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#682
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 259 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#682 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 259 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#682 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 259 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#683
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 260 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#683 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 260 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#683 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 260 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#684
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 261 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#684 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 261 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#684 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 261 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#685
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 262 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#685 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 262 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#685 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 262 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#686
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 263 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#686 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 263 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#686 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 263 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#687
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 264 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#687 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 264 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#687 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 264 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#688
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 265 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#688 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 265 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#688 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 265 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#689
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 266 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#689 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 266 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#689 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 266 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#690
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 267 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#690 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 267 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#690 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 267 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#691
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 268 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#691 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 268 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#691 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 268 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#692
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 269 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#692 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 269 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#692 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 269 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#693
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 270 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#693 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 270 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#693 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 270 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#694
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 271 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#694 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 271 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#694 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 271 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#695
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 272 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#695 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 272 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#695 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 272 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#696
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 273 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#696 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 273 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#696 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 273 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#697
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 274 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#697 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 274 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#697 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 274 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#698
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 275 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#698 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 275 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#698 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 275 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#699
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 276 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#699 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 276 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#699 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 276 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#700
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 277 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#700 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 277 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#700 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 277 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#701
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 278 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#701 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 278 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#701 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 278 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#702
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 279 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#702 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 279 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#702 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 279 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#703
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 280 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#703 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 280 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#703 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 280 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#704
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 281 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#704 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 281 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#704 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 281 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#705
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 282 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#705 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 282 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#705 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 282 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#706
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 283 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#706 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 283 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#706 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 283 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#707
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 284 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#707 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 284 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#707 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 284 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#708
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 285 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#708 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 285 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#708 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 285 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#709
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 286 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#709 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 286 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#709 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 286 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#710
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 287 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#710 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 287 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#710 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 287 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#711
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 288 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#711 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 288 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#711 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 288 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#712
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 289 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#712 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 289 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#712 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 289 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#713
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 290 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#713 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 290 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#713 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 290 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#714
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 291 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#714 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 291 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#714 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 291 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#715
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 292 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#715 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 292 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#715 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 292 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#716
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 293 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#716 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 293 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#716 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 293 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#717
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 294 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#717 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 294 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#717 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 294 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#718
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 295 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#718 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 295 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#718 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 295 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#719
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 296 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#719 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 296 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#719 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 296 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#720
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 297 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#720 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 297 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#720 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 297 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#721
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 298 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#721 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 298 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#721 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 298 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#722
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 299 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#722 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 299 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#722 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 299 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#723
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 300 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#723 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 300 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#723 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 300 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#724
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 301 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#724 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 301 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#724 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 301 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#725
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 302 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#725 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 302 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#725 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 302 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#726
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 303 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#726 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 303 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#726 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 303 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#727
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 304 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#727 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 304 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#727 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 304 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#728
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 305 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#728 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 305 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#728 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 305 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#729
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 306 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#729 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 306 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#729 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 306 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#730
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 307 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#730 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 307 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#730 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 307 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#731
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 308 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#731 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 308 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#731 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 308 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#732
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 309 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#732 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 309 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#732 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 309 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#733
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 310 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#733 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 310 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#733 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 310 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#734
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 311 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#734 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 311 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#734 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 311 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#735
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 312 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#735 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 312 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#735 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 312 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#736
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 313 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#736 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 313 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#736 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 313 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#737
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 314 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#737 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 314 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#737 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 314 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#738
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 315 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#738 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 315 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#738 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 315 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#739
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 316 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#739 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 316 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#739 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 316 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#740
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 317 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#740 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 317 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#740 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 317 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#741
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 318 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#741 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 318 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#741 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 318 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#742
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 319 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#742 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 319 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#742 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 319 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#743
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 320 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#743 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 320 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#743 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 320 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#744
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 321 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#744 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 321 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#744 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 321 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#745
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 322 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#745 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 322 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#745 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 322 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#746
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 323 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#746 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 323 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#746 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 323 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#747
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 324 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#747 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 324 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#747 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 324 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#748
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 325 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#748 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 325 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#748 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 325 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#749
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 326 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#749 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 326 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#749 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 326 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#750
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 327 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#750 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 327 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#750 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 327 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#751
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 328 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#751 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 328 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#751 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 328 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#752
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 329 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#752 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 329 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#752 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 329 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#753
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 330 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#753 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 330 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#753 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 330 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#754
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 331 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#754 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 331 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#754 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 331 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#755
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 332 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#755 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 332 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#755 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 332 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#756
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 333 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#756 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 333 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#756 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 333 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#757
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 334 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#757 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 334 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#757 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 334 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#758
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 335 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#758 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 335 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#758 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 335 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#759
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 336 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#759 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 336 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#759 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 336 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#760
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 337 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#760 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 337 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#760 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 337 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#761
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 338 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#761 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 338 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#761 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 338 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#762
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 339 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#762 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 339 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#762 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 339 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#763
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 340 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#763 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 340 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#763 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 340 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#764
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 341 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#764 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 341 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#764 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 341 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#765
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 342 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#765 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 342 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#765 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 342 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#766
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 343 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#766 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 343 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#766 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 343 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#767
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 344 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#767 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 344 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#767 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 344 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#768
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 345 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#768 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 345 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#768 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 345 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#769
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 346 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#769 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 346 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#769 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 346 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#770
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 347 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#770 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 347 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#770 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 347 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#771
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 348 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#771 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 348 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#771 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 348 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#772
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 349 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#772 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 349 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#772 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 349 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#773
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 350 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#773 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 350 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#773 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 350 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#774
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 351 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#774 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 351 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#774 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 351 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#775
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 352 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#775 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 352 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#775 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 352 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#776
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 353 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#776 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 353 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#776 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 353 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#777
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 354 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#777 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 354 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#777 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 354 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#778
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 355 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#778 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 355 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#778 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 355 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#779
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 356 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#779 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 356 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#779 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 356 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#780
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 357 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#780 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 357 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#780 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 357 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#781
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 358 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#781 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 358 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#781 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 358 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#782
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 359 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#782 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 359 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#782 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 359 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#783
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 360 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#783 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 360 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#783 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 360 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#784
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 361 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#784 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 361 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#784 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 361 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#785
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 362 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#785 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 362 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#785 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 362 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#786
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 363 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#786 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 363 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#786 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 363 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#787
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 364 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#787 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 364 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#787 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 364 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#788
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 365 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#788 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 365 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#788 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 365 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#789
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 366 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#789 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 366 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#789 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 366 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#790
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 367 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#790 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 367 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#790 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 367 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#791
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 368 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#791 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 368 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#791 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 368 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#792
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 369 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#792 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 369 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#792 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 369 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#793
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 370 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#793 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 370 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#793 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 370 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#794
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 371 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#794 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 371 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#794 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 371 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#795
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 372 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#795 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 372 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#795 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 372 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#796
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 373 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#796 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 373 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#796 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 373 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#797
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 374 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#797 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 374 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#797 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 374 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#798
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 375 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#798 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 375 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#798 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 375 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#799
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 376 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#799 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 376 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#799 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 376 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#800
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 377 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#800 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 377 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#800 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 377 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#801
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 378 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#801 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 378 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#801 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 378 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#802
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 379 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#802 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 379 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#802 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 379 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#803
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 380 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#803 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 380 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#803 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 380 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#804
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 381 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#804 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 381 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#804 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 381 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#805
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 382 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#805 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 382 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#805 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 382 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#806
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 383 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#806 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 383 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#806 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 383 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#807
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 384 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#807 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 384 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#807 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 384 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#808
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 385 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#808 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 385 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#808 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 385 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#809
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 386 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#809 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 386 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#809 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 386 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#810
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 387 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#810 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 387 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#810 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 387 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#811
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 388 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#811 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 388 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#811 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 388 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#812
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 389 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#812 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 389 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#812 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 389 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#813
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 390 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#813 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 390 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#813 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 390 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#814
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 391 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#814 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 391 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#814 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 391 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#815
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 392 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#815 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 392 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#815 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 392 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#816
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 393 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#816 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 393 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#816 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 393 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#817
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 394 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#817 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 394 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#817 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 394 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#818
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 395 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#818 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 395 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#818 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 395 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#819
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 396 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#819 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 396 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#819 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 396 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#820
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 397 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#820 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 397 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#820 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 397 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#821
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 398 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#821 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 398 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#821 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 398 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#822
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 399 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#822 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 399 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#822 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 399 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#823
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 400 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#823 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 400 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#823 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 400 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#824
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 401 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#824 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 401 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#824 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 401 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#825
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 402 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#825 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 402 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#825 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 402 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#826
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 403 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#826 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 403 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#826 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 403 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#827
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 404 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#827 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 404 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#827 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 404 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#828
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 405 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#828 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 405 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#828 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 405 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#829
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 406 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#829 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 406 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#829 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 406 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#830
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 407 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#830 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 407 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#830 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 407 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#831
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 408 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#831 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 408 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#831 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 408 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#832
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 409 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#832 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 409 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#832 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 409 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#833
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 410 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#833 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 410 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#833 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 410 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#834
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 411 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#834 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 411 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#834 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 411 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#835
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 412 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#835 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 412 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#835 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 412 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#836
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 413 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#836 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 413 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#836 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 413 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#837
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 414 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#837 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 414 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#837 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 414 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#838
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 415 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#838 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 415 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#838 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 415 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#839
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 416 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#839 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 416 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#839 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 416 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#840
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 417 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#840 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 417 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#840 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 417 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#841
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 418 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#841 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 418 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#841 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 418 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#842
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 419 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#842 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 419 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#842 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 419 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#843
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 420 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#843 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 420 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#843 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 420 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#844
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 421 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#844 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 421 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#844 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 421 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#845
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 422 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#845 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 422 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#845 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 422 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#846
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 423 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#846 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 423 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#846 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 423 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#847
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 424 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#847 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 424 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#847 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 424 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#848
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 425 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#848 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 425 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#848 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 425 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#849
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 426 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#849 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 426 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#849 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 426 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#850
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 427 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#850 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 427 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#850 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 427 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#851
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 428 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#851 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 428 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#851 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 428 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#852
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 429 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#852 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 429 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#852 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 429 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#853
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 430 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#853 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 430 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#853 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 430 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#854
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 431 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#854 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 431 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#854 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 431 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#855
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 432 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#855 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 432 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#855 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 432 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#856
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 433 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#856 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 433 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#856 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 433 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#857
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 434 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#857 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 434 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#857 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 434 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#858
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 435 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#858 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 435 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#858 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 435 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#859
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 436 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#859 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 436 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#859 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 436 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#860
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 437 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#860 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 437 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#860 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 437 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#861
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 438 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#861 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 438 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#861 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 438 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#862
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 439 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#862 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 439 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#862 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 439 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#863
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 440 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#863 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 440 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#863 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 440 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#864
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 441 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#864 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 441 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#864 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 441 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#865
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 442 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#865 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 442 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#865 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 442 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#866
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 443 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#866 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 443 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#866 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 443 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#867
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 444 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#867 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 444 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#867 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 444 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#868
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 445 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#868 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 445 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#868 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 445 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#869
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 446 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#869 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 446 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#869 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 446 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#870
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 447 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#870 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 447 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#870 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 447 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#871
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 448 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#871 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 448 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#871 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 448 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#872
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 449 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#872 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 449 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#872 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 449 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#873
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 450 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#873 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 450 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#873 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 450 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#874
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 451 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#874 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 451 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#874 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 451 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#875
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 452 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#875 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 452 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#875 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 452 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#876
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 453 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#876 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 453 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#876 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 453 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#877
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 454 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#877 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 454 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#877 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 454 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#878
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 455 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#878 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 455 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#878 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 455 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#879
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 456 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#879 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 456 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#879 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 456 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#880
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 457 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#880 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 457 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#880 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 457 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#881
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 458 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#881 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 458 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#881 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 458 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#882
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 459 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#882 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 459 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#882 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 459 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#883
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 460 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#883 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 460 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#883 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 460 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#884
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 461 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#884 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 461 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#884 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 461 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#885
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 462 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#885 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 462 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#885 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 462 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#886
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 463 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#886 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 463 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#886 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 463 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#887
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 464 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#887 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 464 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#887 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 464 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#888
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 465 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#888 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 465 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#888 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 465 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#889
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 466 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#889 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 466 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#889 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 466 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#890
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 467 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#890 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 467 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#890 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 467 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#891
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 468 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#891 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 468 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#891 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 468 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#892
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 469 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#892 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 469 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#892 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 469 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#893
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 470 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#893 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 470 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#893 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 470 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#894
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 471 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#894 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 471 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#894 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 471 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#895
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 472 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#895 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 472 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#895 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 472 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#896
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 473 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#896 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 473 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#896 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 473 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#897
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 474 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#897 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 474 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#897 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 474 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#898
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 475 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#898 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 475 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#898 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 475 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#899
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 476 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#899 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 476 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#899 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 476 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#900
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 477 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#900 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 477 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#900 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 477 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#901
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 478 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#901 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 478 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#901 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 478 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#902
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 479 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#902 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 479 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#902 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 479 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#903
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 480 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#903 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 480 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#903 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 480 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#904
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 481 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#904 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 481 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#904 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 481 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#905
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 482 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#905 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 482 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#905 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 482 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#906
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 483 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#906 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 483 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#906 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 483 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#907
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 484 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#907 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 484 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#907 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 484 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#908
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 485 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#908 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 485 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#908 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 485 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#909
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 486 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#909 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 486 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#909 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 486 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#910
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 487 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#910 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 487 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#910 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 487 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#911
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 488 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#911 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 488 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#911 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 488 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#912
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 489 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#912 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 489 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#912 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 489 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#913
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 490 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#913 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 490 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#913 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 490 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#914
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 491 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#914 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 491 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#914 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 491 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#915
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 492 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#915 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 492 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#915 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 492 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#916
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 493 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#916 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 493 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#916 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 493 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#917
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 494 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#917 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 494 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#917 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 494 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#918
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 495 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#918 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 495 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#918 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 495 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#919
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 496 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#919 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 496 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#919 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 496 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#920
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 497 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#920 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 497 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#920 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 497 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#921
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 498 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#921 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 498 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#921 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 498 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#922
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 499 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#922 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 499 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#922 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 499 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#923
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 500 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#923 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 500 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#923 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 500 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#924
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 501 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#924 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 501 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#924 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 501 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#925
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 502 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#925 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 502 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#925 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 502 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#926
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 503 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#926 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 503 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#926 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 503 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#927
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 504 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#927 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 504 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#927 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 504 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#928
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 505 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#928 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 505 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#928 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 505 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#929
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 506 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#929 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 506 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#929 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 506 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#930
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 507 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#930 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 507 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#930 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 507 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#931
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 508 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#931 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 508 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#931 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 508 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#932
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 509 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#932 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 509 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#932 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 509 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#933
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 510 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#933 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 510 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#933 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 510 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#934
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 511 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#934 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 511 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#934 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 511 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#935
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 512 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#935 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 512 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#935 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 512 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#936
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 513 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#936 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 513 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#936 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 513 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#937
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 514 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#937 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 514 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#937 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 514 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#938
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 515 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#938 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 515 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#938 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 515 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#939
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 516 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#939 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 516 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#939 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 516 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#940
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 517 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#940 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 517 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#940 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 517 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#941
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 518 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#941 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 518 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#941 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 518 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#942
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 519 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#942 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 519 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#942 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 519 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#943
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 520 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#943 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 520 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#943 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 520 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#944
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 521 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#944 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 521 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#944 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 521 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#945
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 522 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#945 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 522 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#945 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 522 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#946
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 523 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#946 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 523 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#946 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 523 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#947
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 524 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#947 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 524 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#947 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 524 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#948
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 525 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#948 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 525 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#948 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 525 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#949
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 526 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#949 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 526 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#949 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 526 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#950
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 527 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#950 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 527 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#950 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 527 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#951
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 528 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#951 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 528 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#951 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 528 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#952
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 529 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#952 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 529 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#952 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 529 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#953
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 530 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#953 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 530 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#953 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 530 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#954
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 531 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#954 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 531 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#954 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 531 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#955
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 532 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#955 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 532 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#955 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 532 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#956
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 533 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#956 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 533 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#956 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 533 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#957
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 534 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#957 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 534 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#957 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 534 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#958
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 535 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#958 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 535 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#958 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 535 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#959
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 536 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#959 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 536 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#959 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 536 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#960
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 537 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#960 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 537 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#960 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 537 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#961
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 538 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#961 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 538 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#961 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 538 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#962
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 539 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#962 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 539 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#962 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 539 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#963
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 540 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#963 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 540 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#963 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 540 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#964
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 541 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#964 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 541 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#964 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 541 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#965
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 542 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#965 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 542 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#965 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 542 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#966
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 543 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#966 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 543 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#966 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 543 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#967
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 544 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#967 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 544 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#967 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 544 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#968
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 545 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#968 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 545 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#968 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 545 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#969
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 546 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#969 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 546 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#969 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 546 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#970
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 547 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#970 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 547 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#970 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 547 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#971
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 548 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#971 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 548 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#971 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 548 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#972
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 549 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#972 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 549 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#972 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 549 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#973
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 550 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#973 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 550 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#973 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 550 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#974
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 551 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#974 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 551 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#974 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 551 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#975
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 552 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#975 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 552 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#975 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 552 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#976
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 553 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#976 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 553 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#976 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 553 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#977
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 554 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#977 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 554 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#977 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 554 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#978
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 555 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#978 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 555 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#978 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 555 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#979
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 556 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#979 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 556 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#979 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 556 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#980
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 557 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#980 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 557 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#980 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 557 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#981
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 558 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#981 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 558 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#981 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 558 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#982
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 559 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#982 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 559 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#982 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 559 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#983
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 560 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#983 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 560 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#983 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 560 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#984
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 561 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#984 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 561 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#984 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 561 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#985
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 562 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#985 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 562 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#985 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 562 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#986
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 563 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#986 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 563 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#986 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 563 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#987
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 564 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#987 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 564 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#987 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 564 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#988
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 565 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#988 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 565 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#988 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 565 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#989
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 566 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#989 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 566 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#989 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 566 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#990
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 567 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#990 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 567 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#990 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 567 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#991
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 568 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#991 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 568 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#991 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 568 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#992
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 569 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#992 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 569 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#992 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 569 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#993
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 570 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#993 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 570 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#993 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 570 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#994
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 571 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#994 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 571 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#994 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 571 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#995
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 572 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#995 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 572 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#995 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 572 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#996
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 573 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#996 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 573 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#996 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 573 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#997
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 574 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#997 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 574 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#997 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 574 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#998
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 575 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#998 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 575 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#998 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 575 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#999
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 576 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#999 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 576 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#999 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 576 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1000
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 577 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1000 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 577 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1000 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 577 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1001
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 578 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1001 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 578 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1001 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 578 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1002
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 579 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1002 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 579 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1002 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 579 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1003
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 580 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1003 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 580 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1003 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 580 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1004
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 581 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1004 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 581 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1004 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 581 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1005
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 582 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1005 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 582 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1005 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 582 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1006
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 583 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1006 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 583 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1006 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 583 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1007
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 584 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1007 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 584 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1007 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 584 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1008
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 585 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1008 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 585 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1008 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 585 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1009
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 586 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1009 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 586 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1009 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 586 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1010
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 587 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1010 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 587 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1010 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 587 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1011
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 588 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1011 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 588 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1011 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 588 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1012
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 589 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1012 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 589 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1012 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 589 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1013
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 590 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1013 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 590 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1013 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 590 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1014
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 591 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1014 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 591 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1014 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 591 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1015
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 592 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1015 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 592 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1015 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 592 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1016
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 593 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1016 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 593 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1016 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 593 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1017
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 594 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1017 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 594 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1017 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 594 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1018
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 595 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1018 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 595 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1018 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 595 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1019
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 596 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1019 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 596 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1019 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 596 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1020
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 597 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1020 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 597 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1020 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 597 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1021
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 598 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1021 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 598 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1021 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 598 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1022
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 599 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1022 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 599 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1022 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 599 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1023
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 600 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1023 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 600 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1023 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 600 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1024
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 601 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1024 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 601 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1024 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 601 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1025
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 602 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1025 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 602 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1025 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 602 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1026
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 603 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1026 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 603 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1026 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 603 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1027
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 604 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1027 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 604 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1027 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 604 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1028
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 605 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1028 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 605 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1028 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 605 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1029
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 606 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1029 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 606 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1029 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 606 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1030
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 607 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1030 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 607 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1030 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 607 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1031
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 608 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1031 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 608 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1031 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 608 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1032
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 609 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1032 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 609 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1032 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 609 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1033
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 610 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1033 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 610 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1033 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 610 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1034
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 611 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1034 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 611 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1034 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 611 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1035
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 612 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1035 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 612 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1035 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 612 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1036
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 613 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1036 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 613 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1036 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 613 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1037
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 614 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1037 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 614 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1037 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 614 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1038
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 615 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1038 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 615 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1038 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 615 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1039
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 616 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1039 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 616 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1039 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 616 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1040
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 617 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1040 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 617 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1040 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 617 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1041
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 618 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1041 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 618 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1041 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 618 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1042
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 619 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1042 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 619 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1042 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 619 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1043
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 620 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1043 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 620 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1043 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 620 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1044
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 621 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1044 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 621 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1044 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 621 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1045
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 622 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1045 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 622 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1045 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 622 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1046
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 623 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1046 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 623 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1046 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 623 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1047
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 624 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1047 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 624 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1047 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 624 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1048
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 625 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1048 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 625 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1048 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 625 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1049
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 626 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1049 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 626 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1049 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 626 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1050
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 627 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1050 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 627 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1050 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 627 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1051
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 628 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1051 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 628 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1051 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 628 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1052
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 629 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1052 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 629 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1052 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 629 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1053
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 630 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1053 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 630 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1053 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 630 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1054
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 631 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1054 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 631 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1054 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 631 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1055
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 632 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1055 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 632 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1055 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 632 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1056
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 633 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1056 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 633 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1056 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 633 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1057
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 634 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1057 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 634 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1057 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 634 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1058
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 635 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1058 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 635 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1058 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 635 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1059
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 636 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1059 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 636 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1059 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 636 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1060
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 637 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1060 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 637 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1060 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 637 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1061
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 638 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1061 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 638 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1061 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 638 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1062
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 639 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1062 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 639 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1062 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 639 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1063
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 640 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1063 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 640 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1063 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 640 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1064
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 641 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1064 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 641 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1064 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 641 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1065
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 642 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1065 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 642 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1065 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 642 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1066
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 643 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1066 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 643 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1066 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 643 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1067
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 644 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1067 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 644 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1067 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 644 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1068
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 645 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1068 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 645 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1068 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 645 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1069
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 646 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1069 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 646 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1069 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 646 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1070
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 647 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1070 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 647 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1070 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 647 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1071
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 648 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1071 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 648 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1071 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 648 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1072
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 649 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1072 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 649 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1072 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 649 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1073
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 650 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1073 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 650 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1073 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 650 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1074
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 651 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1074 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 651 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1074 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 651 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1075
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 652 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1075 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 652 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1075 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 652 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1076
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 653 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1076 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 653 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1076 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 653 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1077
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 654 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1077 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 654 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1077 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 654 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1078
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 655 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1078 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 655 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1078 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 655 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1079
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 656 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1079 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 656 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1079 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 656 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1080
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 657 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1080 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 657 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1080 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 657 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1081
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 658 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1081 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 658 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1081 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 658 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1082
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 659 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1082 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 659 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1082 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 659 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1083
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 660 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1083 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 660 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1083 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 660 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1084
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 661 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1084 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 661 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1084 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 661 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1085
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 662 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1085 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 662 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1085 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 662 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1086
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 663 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1086 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 663 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1086 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 663 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1087
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 664 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1087 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 664 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1087 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 664 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1088
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 665 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1088 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 665 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1088 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 665 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1089
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 666 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1089 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 666 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1089 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 666 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1090
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 667 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1090 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 667 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1090 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 667 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1091
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 668 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1091 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 668 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1091 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 668 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1092
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 669 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1092 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 669 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1092 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 669 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1093
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 670 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1093 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 670 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1093 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 670 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1094
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 671 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1094 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 671 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1094 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 671 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1095
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 672 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1095 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 672 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1095 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 672 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1096
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 673 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1096 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 673 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1096 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 673 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1097
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 674 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1097 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 674 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1097 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 674 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1098
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 675 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1098 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 675 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1098 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 675 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1099
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 676 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1099 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 676 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1099 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 676 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1100
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 677 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1100 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 677 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1100 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 677 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1101
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 678 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1101 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 678 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1101 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 678 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1102
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 679 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1102 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 679 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1102 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 679 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1103
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 680 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1103 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 680 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1103 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 680 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1104
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 681 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1104 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 681 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1104 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 681 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1105
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 682 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1105 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 682 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1105 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 682 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1106
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 683 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1106 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 683 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1106 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 683 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1107
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 684 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1107 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 684 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1107 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 684 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1108
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 685 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1108 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 685 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1108 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 685 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1109
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 686 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1109 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 686 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1109 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 686 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1110
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 687 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1110 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 687 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1110 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 687 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1111
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 688 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1111 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 688 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1111 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 688 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1112
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 689 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1112 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 689 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1112 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 689 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1113
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 690 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1113 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 690 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1113 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 690 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1114
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 691 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1114 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 691 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1114 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 691 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1115
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 692 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1115 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 692 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1115 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 692 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1116
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 693 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1116 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 693 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1116 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 693 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1117
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 694 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1117 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 694 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1117 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 694 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1118
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 695 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1118 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 695 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1118 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 695 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1119
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 696 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1119 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 696 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1119 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 696 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1120
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 697 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1120 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 697 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1120 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 697 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1121
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 698 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1121 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 698 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1121 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 698 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1122
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 699 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1122 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 699 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1122 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 699 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1123
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 700 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1123 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 700 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1123 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 700 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1124
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 701 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1124 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 701 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1124 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 701 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1125
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 702 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1125 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 702 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1125 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 702 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1126
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 703 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1126 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 703 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1126 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 703 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1127
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 704 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1127 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 704 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1127 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 704 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1128
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 705 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1128 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 705 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1128 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 705 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1129
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 706 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1129 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 706 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1129 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 706 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1130
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 707 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1130 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 707 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1130 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 707 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1131
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 708 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1131 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 708 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1131 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 708 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1132
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 709 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1132 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 709 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1132 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 709 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1133
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 710 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1133 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 710 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1133 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 710 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1134
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 711 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1134 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 711 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1134 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 711 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1135
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 712 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1135 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 712 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1135 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 712 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1136
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 713 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1136 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 713 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1136 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 713 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1137
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 714 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1137 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 714 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1137 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 714 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1138
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 715 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1138 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 715 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1138 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 715 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1139
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 716 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1139 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 716 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1139 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 716 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1140
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 717 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1140 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 717 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1140 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 717 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1141
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 718 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1141 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 718 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1141 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 718 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1142
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 719 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1142 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 719 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1142 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 719 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1143
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 720 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1143 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 720 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1143 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 720 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1144
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 721 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1144 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 721 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1144 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 721 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1145
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 722 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1145 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 722 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1145 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 722 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1146
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 723 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1146 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 723 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1146 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 723 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1147
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 724 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1147 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 724 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1147 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 724 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1148
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 725 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1148 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 725 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1148 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 725 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1149
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 726 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1149 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 726 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1149 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 726 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1150
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 727 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1150 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 727 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1150 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 727 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1151
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 728 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1151 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 728 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1151 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 728 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1152
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 729 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1152 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 729 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1152 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 729 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1153
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 730 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1153 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 730 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1153 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 730 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1154
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 731 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1154 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 731 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1154 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 731 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1155
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 732 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1155 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 732 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1155 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 732 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1156
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 733 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1156 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 733 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1156 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 733 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1157
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 734 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1157 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 734 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1157 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 734 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1158
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 735 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1158 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 735 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1158 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 735 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1159
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 736 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1159 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 736 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1159 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 736 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1160
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 737 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1160 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 737 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1160 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 737 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1161
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 738 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1161 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 738 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1161 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 738 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1162
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 739 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1162 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 739 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1162 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 739 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1163
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 740 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1163 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 740 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1163 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 740 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1164
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 741 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1164 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 741 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1164 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 741 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1165
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 742 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1165 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 742 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1165 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 742 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1166
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 743 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1166 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 743 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1166 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 743 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1167
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 744 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1167 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 744 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1167 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 744 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1168
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 745 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1168 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 745 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1168 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 745 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1169
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 746 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1169 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 746 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1169 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 746 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1170
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 747 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1170 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 747 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1170 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 747 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1171
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 748 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1171 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 748 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1171 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 748 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1172
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 749 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1172 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 749 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1172 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 749 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1173
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 750 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1173 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 750 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1173 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 750 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1174
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 751 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1174 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 751 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1174 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 751 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1175
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 752 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1175 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 752 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1175 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 752 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1176
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 753 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1176 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 753 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1176 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 753 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1177
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 754 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1177 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 754 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1177 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 754 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1178
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 755 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1178 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 755 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1178 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 755 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1179
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 756 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1179 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 756 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1179 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 756 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1180
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 757 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1180 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 757 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1180 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 757 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1181
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 758 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1181 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 758 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1181 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 758 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1182
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 759 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1182 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 759 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1182 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 759 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1183
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 760 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1183 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 760 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1183 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 760 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1184
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 761 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1184 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 761 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1184 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 761 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1185
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 762 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1185 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 762 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1185 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 762 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1186
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 763 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1186 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 763 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1186 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 763 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1187
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 764 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1187 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 764 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1187 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 764 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1188
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 765 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1188 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 765 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1188 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 765 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1189
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 766 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1189 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 766 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1189 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 766 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1190
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 767 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1190 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 767 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1190 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 767 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1191
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 768 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1191 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 768 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1191 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 768 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1192
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 769 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1192 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 769 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1192 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 769 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1193
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 770 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1193 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 770 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1193 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 770 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1194
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 771 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1194 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 771 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1194 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 771 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1195
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 772 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1195 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 772 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1195 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 772 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1196
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 773 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1196 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 773 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1196 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 773 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1197
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 774 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1197 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 774 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1197 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 774 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1198
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 775 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1198 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 775 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1198 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 775 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1199
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 776 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1199 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 776 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1199 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 776 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1200
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 777 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1200 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 777 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1200 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 777 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1201
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 778 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1201 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 778 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1201 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 778 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1202
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 779 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1202 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 779 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1202 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 779 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1203
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 780 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1203 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 780 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1203 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 780 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1204
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 781 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1204 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 781 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1204 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 781 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1205
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 782 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1205 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 782 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1205 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 782 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1206
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 783 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1206 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 783 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1206 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 783 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1207
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 784 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1207 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 784 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1207 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 784 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1208
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 785 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1208 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 785 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1208 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 785 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1209
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 786 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1209 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 786 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1209 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 786 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1210
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 787 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1210 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 787 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1210 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 787 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1211
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 788 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1211 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 788 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1211 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 788 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1212
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 789 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1212 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 789 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1212 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 789 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1213
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 790 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1213 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 790 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1213 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 790 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1214
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 791 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1214 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 791 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1214 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 791 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1215
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 792 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1215 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 792 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1215 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 792 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1216
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 793 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1216 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 793 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1216 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 793 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1217
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 794 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1217 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 794 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1217 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 794 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1218
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 795 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1218 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 795 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1218 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 795 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1219
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 796 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1219 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 796 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1219 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 796 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1220
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 797 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1220 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 797 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1220 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 797 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1221
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 798 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1221 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 798 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1221 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 798 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1222
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 799 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1222 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 799 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1222 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 799 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1223
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 800 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1223 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 800 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1223 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 800 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1224
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 801 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1224 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 801 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1224 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 801 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1225
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 802 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1225 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 802 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1225 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 802 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1226
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 803 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1226 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 803 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1226 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 803 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1227
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 804 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1227 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 804 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1227 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 804 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1228
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 805 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1228 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 805 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1228 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 805 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1229
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 806 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1229 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 806 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1229 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 806 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1230
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 807 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1230 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 807 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1230 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 807 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1231
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 808 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1231 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 808 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1231 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 808 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1232
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 809 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1232 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 809 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1232 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 809 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1233
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 810 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1233 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 810 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1233 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 810 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1234
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 811 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1234 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 811 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1234 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 811 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1235
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 812 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1235 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 812 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1235 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 812 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1236
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 813 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1236 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 813 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1236 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 813 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1237
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 814 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1237 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 814 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1237 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 814 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1238
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 815 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1238 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 815 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1238 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 815 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1239
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 816 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1239 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 816 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1239 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 816 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1240
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 817 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1240 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 817 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1240 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 817 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1241
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 818 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1241 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 818 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1241 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 818 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1242
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 819 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1242 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 819 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1242 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 819 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1243
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 820 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1243 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 820 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1243 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 820 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1244
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 821 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1244 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 821 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1244 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 821 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1245
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 822 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1245 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 822 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1245 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 822 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1246
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 823 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1246 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 823 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1246 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 823 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1247
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 824 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1247 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 824 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1247 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 824 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1248
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 825 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1248 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 825 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1248 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 825 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1249
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 826 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1249 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 826 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1249 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 826 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1250
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 827 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1250 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 827 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1250 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 827 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1251
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 828 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1251 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 828 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1251 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 828 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1252
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 829 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1252 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 829 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1252 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 829 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1253
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 830 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1253 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 830 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1253 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 830 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1254
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 831 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1254 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 831 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1254 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 831 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1255
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 832 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1255 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 832 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1255 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 832 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1256
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 833 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1256 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 833 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1256 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 833 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1257
stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 834 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1257 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 834 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1257 stl_service_tool -F 1 -f 18 -m 376 -e 2 -c 834 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1258
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 3 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1258 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 3 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1258 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 3 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1259
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 4 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1259 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 4 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1259 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 4 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1260
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 5 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1260 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 5 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1260 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 5 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1261
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 6 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1261 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 6 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1261 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 6 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1262
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 7 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1262 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 7 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1262 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 7 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1263
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 8 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1263 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 8 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1263 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 8 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1264
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 9 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1264 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 9 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1264 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 9 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1265
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 10 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1265 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 10 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1265 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 10 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1266
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 11 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1266 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 11 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1266 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 11 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1267
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 12 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1267 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 12 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1267 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 12 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1268
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 13 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1268 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 13 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1268 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 13 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1269
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 14 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1269 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 14 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1269 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 14 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1270
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 15 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1270 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 15 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1270 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 15 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1271
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 16 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1271 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 16 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1271 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 16 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1272
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 17 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1272 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 17 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1272 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 17 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1273
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 18 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1273 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 18 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1273 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 18 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1274
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 19 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1274 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 19 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1274 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 19 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1275
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 20 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1275 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 20 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1275 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 20 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1276
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 21 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1276 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 21 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1276 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 21 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1277
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 22 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1277 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 22 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1277 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 22 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1278
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 23 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1278 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 23 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1278 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 23 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1279
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 24 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1279 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 24 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1279 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 24 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1280
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 25 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1280 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 25 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1280 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 25 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1281
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 26 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1281 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 26 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1281 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 26 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1282
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 27 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1282 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 27 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1282 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 27 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1283
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 28 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1283 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 28 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1283 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 28 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1284
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 29 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1284 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 29 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1284 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 29 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1285
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 30 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1285 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 30 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1285 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 30 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1286
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 31 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1286 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 31 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1286 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 31 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1287
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 32 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1287 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 32 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1287 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 32 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1288
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 33 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1288 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 33 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1288 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 33 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1289
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 34 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1289 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 34 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1289 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 34 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1290
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 35 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1290 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 35 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1290 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 35 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1291
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 36 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1291 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 36 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1291 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 36 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1292
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 37 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1292 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 37 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1292 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 37 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1293
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 38 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1293 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 38 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1293 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 38 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1294
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 39 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1294 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 39 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1294 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 39 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1295
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 40 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1295 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 40 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1295 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 40 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1296
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 41 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1296 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 41 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1296 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 41 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1297
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 42 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1297 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 42 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1297 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 42 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1298
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 43 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1298 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 43 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1298 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 43 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1299
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 44 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1299 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 44 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1299 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 44 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1300
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 45 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1300 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 45 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1300 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 45 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1301
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 46 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1301 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 46 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1301 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 46 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1302
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 47 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1302 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 47 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1302 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 47 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1303
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 48 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1303 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 48 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1303 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 48 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1304
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 49 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1304 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 49 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1304 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 49 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1305
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 50 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1305 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 50 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1305 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 50 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1306
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 51 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1306 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 51 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1306 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 51 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1307
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 52 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1307 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 52 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1307 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 52 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1308
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 53 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1308 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 53 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1308 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 53 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1309
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 54 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1309 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 54 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1309 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 54 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1310
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 55 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1310 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 55 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1310 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 55 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1311
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 56 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1311 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 56 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1311 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 56 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1312
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 57 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1312 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 57 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1312 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 57 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1313
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 58 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1313 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 58 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1313 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 58 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1314
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 59 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1314 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 59 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1314 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 59 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1315
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 60 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1315 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 60 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1315 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 60 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1316
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 61 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1316 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 61 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1316 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 61 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1317
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 62 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1317 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 62 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1317 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 62 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1318
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 63 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1318 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 63 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1318 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 63 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1319
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 64 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1319 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 64 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1319 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 64 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1320
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 65 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1320 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 65 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1320 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 65 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1321
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 66 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1321 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 66 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1321 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 66 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1322
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 67 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1322 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 67 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1322 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 67 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1323
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 68 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1323 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 68 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1323 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 68 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1324
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 69 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1324 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 69 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1324 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 69 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1325
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 70 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1325 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 70 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1325 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 70 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1326
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 71 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1326 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 71 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1326 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 71 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1327
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 72 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1327 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 72 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1327 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 72 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1328
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 73 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1328 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 73 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1328 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 73 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1329
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 74 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1329 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 74 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1329 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 74 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1330
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 75 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1330 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 75 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1330 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 75 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1331
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 76 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1331 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 76 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1331 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 76 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1332
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 77 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1332 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 77 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1332 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 77 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1333
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 78 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1333 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 78 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1333 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 78 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1334
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 79 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1334 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 79 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1334 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 79 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1335
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 80 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1335 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 80 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1335 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 80 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1336
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 81 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1336 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 81 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1336 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 81 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1337
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 82 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1337 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 82 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1337 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 82 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1338
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 83 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1338 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 83 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1338 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 83 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1339
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 84 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1339 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 84 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1339 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 84 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1340
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 85 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1340 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 85 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1340 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 85 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1341
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 86 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1341 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 86 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1341 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 86 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1342
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 87 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1342 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 87 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1342 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 87 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1343
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 88 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1343 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 88 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1343 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 88 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1344
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 89 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1344 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 89 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1344 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 89 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1345
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 90 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1345 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 90 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1345 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 90 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1346
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 91 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1346 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 91 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1346 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 91 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1347
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 92 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1347 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 92 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1347 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 92 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1348
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 93 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1348 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 93 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1348 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 93 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1349
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 94 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1349 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 94 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1349 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 94 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1350
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 95 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1350 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 95 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1350 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 95 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1351
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 96 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1351 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 96 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1351 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 96 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1352
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 97 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1352 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 97 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1352 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 97 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1353
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 98 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1353 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 98 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1353 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 98 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1354
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 99 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1354 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 99 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1354 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 99 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1355
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 100 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1355 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 100 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1355 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 100 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1356
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 101 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1356 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 101 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1356 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 101 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1357
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 102 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1357 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 102 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1357 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 102 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1358
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 103 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1358 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 103 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1358 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 103 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1359
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 104 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1359 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 104 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1359 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 104 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1360
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 105 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1360 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 105 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1360 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 105 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1361
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 106 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1361 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 106 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1361 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 106 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1362
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 107 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1362 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 107 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1362 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 107 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1363
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 108 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1363 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 108 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1363 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 108 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1364
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 109 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1364 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 109 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1364 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 109 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1365
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 110 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1365 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 110 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1365 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 110 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1366
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 111 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1366 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 111 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1366 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 111 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1367
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 112 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1367 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 112 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1367 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 112 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1368
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 113 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1368 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 113 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1368 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 113 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1369
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 114 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1369 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 114 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1369 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 114 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1370
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 115 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1370 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 115 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1370 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 115 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1371
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 116 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1371 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 116 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1371 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 116 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1372
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 117 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1372 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 117 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1372 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 117 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1373
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 118 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1373 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 118 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1373 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 118 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1374
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 119 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1374 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 119 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1374 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 119 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1375
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 120 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1375 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 120 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1375 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 120 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1376
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 121 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1376 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 121 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1376 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 121 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1377
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 122 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1377 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 122 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1377 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 122 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1378
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 123 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1378 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 123 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1378 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 123 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1379
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 124 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1379 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 124 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1379 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 124 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1380
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 125 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1380 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 125 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1380 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 125 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1381
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 126 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1381 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 126 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1381 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 126 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1382
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 127 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1382 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 127 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1382 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 127 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1383
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 128 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1383 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 128 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1383 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 128 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1384
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 129 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1384 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 129 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1384 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 129 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1385
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 130 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1385 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 130 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1385 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 130 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1386
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 131 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1386 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 131 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1386 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 131 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1387
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 132 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1387 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 132 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1387 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 132 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1388
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 133 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1388 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 133 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1388 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 133 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1389
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 134 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1389 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 134 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1389 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 134 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1390
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 135 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1390 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 135 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1390 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 135 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1391
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 136 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1391 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 136 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1391 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 136 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1392
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 137 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1392 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 137 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1392 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 137 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1393
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 138 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1393 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 138 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1393 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 138 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1394
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 139 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1394 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 139 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1394 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 139 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1395
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 140 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1395 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 140 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1395 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 140 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1396
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 141 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1396 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 141 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1396 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 141 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1397
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 142 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1397 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 142 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1397 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 142 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1398
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 143 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1398 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 143 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1398 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 143 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1399
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 144 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1399 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 144 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1399 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 144 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1400
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 145 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1400 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 145 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1400 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 145 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1401
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 146 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1401 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 146 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1401 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 146 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1402
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 147 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1402 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 147 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1402 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 147 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1403
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 148 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1403 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 148 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1403 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 148 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1404
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 149 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1404 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 149 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1404 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 149 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1405
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 150 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1405 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 150 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1405 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 150 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1406
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 151 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1406 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 151 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1406 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 151 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1407
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 152 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1407 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 152 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1407 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 152 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1408
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 153 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1408 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 153 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1408 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 153 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1409
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 154 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1409 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 154 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1409 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 154 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1410
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 155 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1410 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 155 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1410 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 155 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1411
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 156 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1411 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 156 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1411 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 156 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1412
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 157 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1412 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 157 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1412 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 157 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1413
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 158 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1413 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 158 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1413 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 158 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1414
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 159 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1414 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 159 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1414 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 159 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1415
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 160 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1415 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 160 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1415 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 160 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1416
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 161 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1416 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 161 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1416 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 161 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1417
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 162 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1417 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 162 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1417 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 162 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1418
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 163 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1418 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 163 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1418 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 163 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1419
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 164 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1419 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 164 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1419 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 164 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1420
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 165 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1420 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 165 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1420 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 165 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1421
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 166 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1421 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 166 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1421 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 166 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1422
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 167 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1422 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 167 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1422 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 167 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1423
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 168 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1423 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 168 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1423 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 168 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1424
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 169 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1424 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 169 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1424 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 169 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1425
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 170 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1425 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 170 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1425 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 170 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1426
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 171 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1426 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 171 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1426 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 171 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1427
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 172 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1427 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 172 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1427 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 172 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1428
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 173 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1428 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 173 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1428 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 173 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1429
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 174 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1429 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 174 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1429 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 174 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1430
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 175 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1430 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 175 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1430 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 175 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1431
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 176 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1431 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 176 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1431 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 176 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1432
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 177 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1432 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 177 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1432 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 177 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1433
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 178 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1433 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 178 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1433 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 178 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1434
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 179 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1434 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 179 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1434 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 179 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1435
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 180 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1435 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 180 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1435 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 180 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1436
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 181 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1436 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 181 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1436 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 181 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1437
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 182 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1437 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 182 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1437 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 182 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1438
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 183 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1438 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 183 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1438 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 183 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1439
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 184 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1439 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 184 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1439 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 184 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1440
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 185 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1440 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 185 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1440 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 185 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1441
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 186 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1441 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 186 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1441 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 186 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1442
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 187 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1442 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 187 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1442 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 187 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1443
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 188 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1443 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 188 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1443 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 188 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1444
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 189 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1444 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 189 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1444 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 189 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1445
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 190 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1445 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 190 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1445 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 190 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1446
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 191 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1446 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 191 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1446 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 191 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1447
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 192 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1447 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 192 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1447 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 192 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1448
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 193 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1448 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 193 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1448 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 193 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1449
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 194 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1449 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 194 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1449 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 194 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1450
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 195 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1450 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 195 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1450 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 195 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1451
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 196 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1451 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 196 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1451 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 196 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1452
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 197 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1452 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 197 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1452 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 197 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1453
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 198 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1453 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 198 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1453 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 198 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1454
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 199 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1454 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 199 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1454 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 199 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1455
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 200 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1455 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 200 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1455 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 200 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1456
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 201 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1456 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 201 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1456 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 201 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1457
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 202 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1457 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 202 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1457 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 202 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1458
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 203 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1458 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 203 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1458 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 203 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1459
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 204 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1459 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 204 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1459 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 204 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1460
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 205 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1460 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 205 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1460 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 205 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1461
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 206 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1461 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 206 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1461 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 206 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1462
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 207 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1462 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 207 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1462 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 207 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1463
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 208 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1463 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 208 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1463 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 208 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1464
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 209 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1464 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 209 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1464 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 209 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1465
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 210 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1465 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 210 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1465 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 210 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1466
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 211 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1466 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 211 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1466 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 211 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1467
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 212 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1467 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 212 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1467 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 212 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1468
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 213 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1468 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 213 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1468 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 213 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1469
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 214 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1469 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 214 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1469 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 214 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1470
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 215 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1470 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 215 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1470 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 215 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1471
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 216 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1471 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 216 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1471 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 216 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1472
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 217 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1472 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 217 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1472 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 217 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1473
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 218 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1473 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 218 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1473 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 218 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1474
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 219 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1474 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 219 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1474 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 219 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1475
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 220 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1475 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 220 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1475 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 220 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1476
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 221 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1476 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 221 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1476 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 221 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1477
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 222 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1477 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 222 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1477 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 222 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1478
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 223 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1478 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 223 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1478 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 223 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1479
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 224 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1479 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 224 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1479 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 224 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1480
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 225 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1480 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 225 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1480 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 225 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1481
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 226 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1481 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 226 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1481 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 226 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1482
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 227 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1482 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 227 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1482 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 227 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1483
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 228 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1483 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 228 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1483 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 228 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1484
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 229 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1484 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 229 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1484 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 229 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1485
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 230 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1485 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 230 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1485 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 230 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1486
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 231 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1486 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 231 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1486 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 231 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1487
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 232 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1487 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 232 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1487 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 232 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1488
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 233 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1488 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 233 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1488 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 233 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1489
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 234 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1489 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 234 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1489 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 234 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1490
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 235 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1490 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 235 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1490 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 235 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1491
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 236 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1491 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 236 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1491 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 236 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1492
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 237 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1492 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 237 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1492 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 237 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1493
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 238 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1493 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 238 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1493 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 238 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1494
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 239 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1494 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 239 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1494 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 239 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1495
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 240 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1495 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 240 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1495 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 240 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1496
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 241 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1496 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 241 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1496 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 241 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1497
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 242 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1497 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 242 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1497 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 242 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1498
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 243 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1498 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 243 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1498 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 243 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1499
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 244 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1499 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 244 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1499 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 244 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1500
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 245 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1500 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 245 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1500 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 245 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1501
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 246 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1501 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 246 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1501 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 246 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1502
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 247 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1502 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 247 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1502 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 247 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1503
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 248 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1503 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 248 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1503 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 248 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1504
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 249 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1504 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 249 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1504 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 249 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1505
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 250 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1505 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 250 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1505 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 250 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1506
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 251 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1506 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 251 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1506 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 251 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1507
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 252 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1507 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 252 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1507 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 252 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1508
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 253 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1508 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 253 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1508 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 253 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1509
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 254 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1509 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 254 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1509 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 254 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1510
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 255 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1510 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 255 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1510 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 255 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1511
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 256 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1511 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 256 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1511 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 256 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1512
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 257 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1512 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 257 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1512 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 257 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1513
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 258 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1513 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 258 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1513 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 258 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1514
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 259 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1514 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 259 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1514 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 259 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1515
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 260 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1515 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 260 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1515 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 260 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1516
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 261 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1516 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 261 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1516 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 261 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1517
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 262 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1517 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 262 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1517 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 262 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1518
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 263 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1518 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 263 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1518 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 263 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1519
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 264 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1519 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 264 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1519 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 264 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1520
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 265 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1520 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 265 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1520 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 265 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1521
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 266 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1521 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 266 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1521 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 266 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1522
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 267 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1522 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 267 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1522 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 267 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1523
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 268 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1523 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 268 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1523 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 268 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1524
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 269 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1524 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 269 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1524 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 269 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1525
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 270 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1525 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 270 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1525 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 270 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1526
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 271 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1526 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 271 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1526 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 271 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1527
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 272 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1527 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 272 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1527 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 272 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1528
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 273 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1528 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 273 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1528 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 273 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1529
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 274 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1529 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 274 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1529 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 274 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1530
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 275 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1530 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 275 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1530 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 275 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1531
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 276 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1531 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 276 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1531 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 276 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1532
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 277 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1532 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 277 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1532 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 277 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1533
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 278 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1533 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 278 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1533 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 278 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1534
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 279 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1534 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 279 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1534 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 279 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1535
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 280 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1535 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 280 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1535 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 280 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1536
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 281 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1536 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 281 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1536 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 281 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1537
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 282 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1537 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 282 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1537 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 282 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1538
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 283 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1538 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 283 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1538 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 283 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1539
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 284 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1539 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 284 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1539 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 284 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1540
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 285 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1540 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 285 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1540 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 285 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1541
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 286 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1541 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 286 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1541 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 286 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1542
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 287 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1542 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 287 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1542 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 287 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1543
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 288 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1543 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 288 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1543 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 288 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1544
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 289 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1544 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 289 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1544 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 289 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1545
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 290 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1545 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 290 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1545 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 290 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1546
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 291 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1546 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 291 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1546 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 291 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1547
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 292 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1547 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 292 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1547 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 292 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1548
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 293 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1548 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 293 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1548 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 293 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1549
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 294 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1549 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 294 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1549 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 294 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1550
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 295 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1550 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 295 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1550 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 295 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1551
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 296 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1551 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 296 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1551 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 296 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1552
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 297 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1552 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 297 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1552 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 297 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1553
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 298 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1553 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 298 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1553 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 298 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1554
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 299 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1554 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 299 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1554 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 299 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1555
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 300 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1555 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 300 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1555 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 300 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1556
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 301 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1556 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 301 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1556 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 301 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1557
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 302 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1557 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 302 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1557 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 302 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1558
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 303 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1558 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 303 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1558 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 303 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1559
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 304 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1559 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 304 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1559 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 304 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1560
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 305 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1560 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 305 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1560 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 305 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1561
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 306 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1561 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 306 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1561 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 306 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1562
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 307 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1562 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 307 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1562 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 307 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1563
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 308 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1563 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 308 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1563 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 308 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1564
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 309 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1564 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 309 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1564 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 309 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1565
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 310 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1565 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 310 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1565 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 310 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1566
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 311 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1566 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 311 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1566 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 311 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1567
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 312 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1567 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 312 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1567 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 312 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1568
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 313 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1568 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 313 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1568 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 313 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1569
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 314 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1569 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 314 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1569 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 314 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1570
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 315 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1570 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 315 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1570 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 315 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1571
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 316 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1571 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 316 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1571 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 316 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1572
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 317 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1572 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 317 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1572 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 317 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1573
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 318 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1573 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 318 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1573 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 318 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1574
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 319 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1574 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 319 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1574 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 319 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1575
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 320 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1575 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 320 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1575 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 320 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1576
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 321 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1576 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 321 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1576 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 321 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1577
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 322 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1577 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 322 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1577 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 322 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1578
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 323 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1578 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 323 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1578 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 323 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1579
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 324 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1579 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 324 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1579 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 324 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1580
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 325 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1580 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 325 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1580 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 325 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1581
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 326 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1581 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 326 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1581 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 326 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1582
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 327 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1582 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 327 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1582 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 327 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1583
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 328 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1583 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 328 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1583 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 328 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1584
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 329 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1584 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 329 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1584 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 329 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1585
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 330 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1585 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 330 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1585 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 330 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1586
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 331 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1586 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 331 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1586 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 331 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1587
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 332 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1587 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 332 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1587 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 332 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1588
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 333 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1588 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 333 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1588 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 333 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1589
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 334 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1589 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 334 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1589 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 334 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1590
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 335 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1590 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 335 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1590 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 335 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1591
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 336 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1591 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 336 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1591 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 336 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1592
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 337 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1592 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 337 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1592 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 337 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1593
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 338 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1593 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 338 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1593 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 338 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1594
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 339 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1594 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 339 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1594 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 339 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1595
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 340 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1595 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 340 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1595 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 340 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1596
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 341 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1596 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 341 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1596 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 341 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1597
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 342 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1597 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 342 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1597 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 342 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1598
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 343 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1598 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 343 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1598 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 343 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1599
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 344 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1599 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 344 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1599 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 344 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1600
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 345 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1600 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 345 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1600 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 345 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1601
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 346 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1601 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 346 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1601 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 346 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1602
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 347 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1602 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 347 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1602 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 347 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1603
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 348 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1603 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 348 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1603 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 348 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1604
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 349 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1604 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 349 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1604 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 349 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1605
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 350 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1605 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 350 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1605 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 350 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1606
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 351 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1606 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 351 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1606 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 351 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1607
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 352 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1607 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 352 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1607 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 352 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1608
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 353 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1608 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 353 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1608 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 353 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1609
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 354 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1609 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 354 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1609 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 354 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1610
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 355 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1610 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 355 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1610 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 355 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1611
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 356 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1611 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 356 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1611 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 356 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1612
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 357 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1612 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 357 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1612 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 357 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1613
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 358 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1613 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 358 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1613 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 358 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1614
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 359 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1614 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 359 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1614 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 359 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1615
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 360 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1615 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 360 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1615 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 360 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1616
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 361 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1616 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 361 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1616 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 361 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1617
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 362 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1617 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 362 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1617 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 362 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1618
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 363 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1618 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 363 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1618 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 363 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1619
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 364 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1619 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 364 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1619 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 364 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1620
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 365 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1620 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 365 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1620 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 365 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1621
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 366 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1621 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 366 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1621 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 366 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1622
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 367 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1622 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 367 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1622 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 367 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1623
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 368 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1623 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 368 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1623 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 368 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1624
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 369 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1624 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 369 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1624 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 369 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1625
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 370 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1625 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 370 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1625 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 370 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1626
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 371 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1626 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 371 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1626 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 371 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1627
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 372 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1627 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 372 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1627 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 372 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1628
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 373 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1628 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 373 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1628 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 373 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1629
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 374 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1629 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 374 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1629 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 374 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1630
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 375 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1630 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 375 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1630 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 375 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1631
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 376 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1631 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 376 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1631 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 376 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1632
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 377 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1632 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 377 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1632 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 377 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1633
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 378 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1633 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 378 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1633 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 378 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1634
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 379 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1634 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 379 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1634 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 379 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1635
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 380 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1635 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 380 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1635 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 380 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1636
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 381 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1636 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 381 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1636 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 381 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1637
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 382 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1637 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 382 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1637 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 382 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1638
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 383 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1638 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 383 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1638 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 383 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1639
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 384 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1639 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 384 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1639 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 384 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1640
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 385 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1640 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 385 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1640 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 385 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1641
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 386 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1641 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 386 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1641 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 386 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1642
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 387 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1642 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 387 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1642 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 387 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1643
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 388 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1643 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 388 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1643 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 388 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1644
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 389 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1644 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 389 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1644 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 389 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1645
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 390 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1645 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 390 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1645 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 390 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1646
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 391 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1646 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 391 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1646 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 391 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1647
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 392 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1647 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 392 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1647 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 392 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1648
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 393 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1648 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 393 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1648 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 393 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1649
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 394 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1649 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 394 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1649 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 394 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1650
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 395 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1650 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 395 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1650 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 395 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1651
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 396 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1651 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 396 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1651 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 396 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1652
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 397 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1652 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 397 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1652 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 397 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1653
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 398 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1653 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 398 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1653 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 398 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1654
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 399 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1654 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 399 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1654 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 399 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1655
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 400 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1655 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 400 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1655 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 400 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1656
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 401 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1656 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 401 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1656 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 401 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1657
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 402 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1657 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 402 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1657 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 402 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1658
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 403 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1658 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 403 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1658 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 403 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1659
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 404 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1659 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 404 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1659 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 404 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1660
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 405 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1660 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 405 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1660 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 405 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1661
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 406 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1661 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 406 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1661 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 406 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1662
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 407 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1662 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 407 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1662 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 407 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1663
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 408 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1663 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 408 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1663 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 408 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1664
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 409 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1664 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 409 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1664 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 409 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1665
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 410 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1665 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 410 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1665 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 410 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1666
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 411 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1666 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 411 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1666 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 411 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1667
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 412 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1667 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 412 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1667 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 412 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1668
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 413 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1668 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 413 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1668 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 413 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1669
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 414 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1669 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 414 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1669 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 414 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1670
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 415 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1670 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 415 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1670 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 415 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1671
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 416 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1671 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 416 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1671 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 416 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1672
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 417 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1672 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 417 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1672 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 417 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1673
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 418 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1673 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 418 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1673 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 418 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1674
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 419 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1674 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 419 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1674 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 419 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1675
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 420 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1675 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 420 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1675 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 420 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1676
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 421 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1676 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 421 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1676 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 421 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1677
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 422 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1677 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 422 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1677 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 422 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1678
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 423 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1678 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 423 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1678 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 423 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1679
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 424 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1679 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 424 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1679 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 424 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1680
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 425 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1680 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 425 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1680 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 425 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1681
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 426 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1681 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 426 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1681 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 426 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1682
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 427 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1682 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 427 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1682 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 427 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1683
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 428 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1683 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 428 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1683 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 428 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1684
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 429 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1684 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 429 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1684 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 429 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1685
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 430 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1685 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 430 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1685 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 430 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1686
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 431 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1686 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 431 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1686 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 431 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1687
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 432 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1687 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 432 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1687 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 432 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1688
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 433 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1688 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 433 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1688 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 433 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1689
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 434 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1689 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 434 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1689 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 434 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1690
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 435 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1690 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 435 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1690 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 435 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1691
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 436 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1691 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 436 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1691 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 436 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1692
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 437 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1692 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 437 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1692 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 437 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1693
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 438 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1693 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 438 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1693 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 438 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1694
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 439 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1694 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 439 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1694 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 439 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1695
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 440 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1695 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 440 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1695 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 440 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1696
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 441 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1696 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 441 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1696 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 441 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1697
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 442 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1697 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 442 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1697 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 442 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1698
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 443 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1698 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 443 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1698 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 443 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1699
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 444 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1699 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 444 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1699 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 444 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1700
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 445 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1700 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 445 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1700 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 445 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1701
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 446 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1701 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 446 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1701 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 446 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1702
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 447 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1702 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 447 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1702 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 447 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1703
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 448 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1703 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 448 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1703 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 448 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1704
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 449 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1704 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 449 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1704 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 449 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1705
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 450 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1705 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 450 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1705 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 450 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1706
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 451 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1706 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 451 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1706 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 451 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1707
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 452 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1707 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 452 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1707 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 452 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1708
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 453 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1708 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 453 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1708 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 453 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1709
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 454 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1709 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 454 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1709 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 454 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1710
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 455 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1710 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 455 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1710 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 455 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1711
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 456 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1711 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 456 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1711 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 456 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1712
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 457 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1712 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 457 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1712 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 457 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1713
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 458 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1713 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 458 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1713 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 458 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1714
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 459 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1714 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 459 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1714 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 459 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1715
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 460 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1715 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 460 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1715 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 460 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1716
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 461 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1716 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 461 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1716 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 461 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1717
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 462 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1717 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 462 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1717 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 462 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1718
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 463 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1718 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 463 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1718 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 463 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1719
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 464 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1719 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 464 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1719 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 464 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1720
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 465 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1720 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 465 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1720 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 465 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1721
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 466 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1721 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 466 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1721 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 466 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1722
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 467 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1722 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 467 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1722 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 467 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1723
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 468 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1723 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 468 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1723 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 468 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1724
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 469 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1724 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 469 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1724 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 469 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1725
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 470 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1725 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 470 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1725 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 470 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1726
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 471 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1726 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 471 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1726 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 471 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1727
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 472 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1727 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 472 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1727 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 472 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1728
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 473 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1728 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 473 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1728 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 473 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1729
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 474 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1729 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 474 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1729 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 474 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1730
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 475 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1730 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 475 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1730 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 475 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1731
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 476 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1731 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 476 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1731 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 476 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1732
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 477 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1732 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 477 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1732 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 477 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1733
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 478 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1733 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 478 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1733 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 478 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1734
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 479 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1734 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 479 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1734 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 479 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1735
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 480 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1735 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 480 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1735 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 480 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1736
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 481 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1736 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 481 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1736 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 481 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1737
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 482 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1737 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 482 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1737 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 482 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1738
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 483 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1738 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 483 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1738 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 483 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1739
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 484 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1739 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 484 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1739 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 484 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1740
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 485 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1740 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 485 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1740 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 485 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1741
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 486 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1741 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 486 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1741 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 486 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1742
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 487 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1742 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 487 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1742 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 487 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1743
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 488 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1743 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 488 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1743 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 488 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1744
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 489 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1744 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 489 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1744 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 489 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1745
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 490 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1745 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 490 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1745 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 490 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1746
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 491 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1746 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 491 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1746 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 491 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1747
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 492 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1747 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 492 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1747 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 492 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1748
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 493 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1748 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 493 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1748 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 493 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1749
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 494 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1749 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 494 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1749 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 494 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1750
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 495 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1750 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 495 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1750 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 495 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1751
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 496 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1751 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 496 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1751 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 496 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1752
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 497 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1752 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 497 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1752 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 497 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1753
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 498 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1753 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 498 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1753 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 498 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1754
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 499 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1754 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 499 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1754 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 499 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1755
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 500 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1755 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 500 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1755 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 500 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1756
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 501 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1756 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 501 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1756 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 501 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1757
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 502 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1757 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 502 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1757 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 502 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1758
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 503 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1758 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 503 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1758 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 503 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1759
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 504 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1759 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 504 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1759 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 504 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1760
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 505 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1760 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 505 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1760 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 505 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1761
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 506 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1761 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 506 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1761 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 506 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1762
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 507 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1762 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 507 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1762 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 507 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1763
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 508 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1763 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 508 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1763 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 508 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1764
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 509 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1764 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 509 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1764 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 509 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1765
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 510 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1765 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 510 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1765 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 510 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1766
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 511 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1766 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 511 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1766 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 511 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1767
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 512 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1767 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 512 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1767 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 512 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1768
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 513 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1768 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 513 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1768 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 513 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1769
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 514 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1769 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 514 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1769 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 514 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1770
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 515 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1770 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 515 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1770 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 515 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1771
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 516 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1771 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 516 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1771 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 516 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1772
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 517 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1772 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 517 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1772 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 517 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1773
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 518 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1773 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 518 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1773 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 518 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1774
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 519 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1774 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 519 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1774 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 519 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1775
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 520 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1775 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 520 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1775 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 520 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1776
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 521 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1776 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 521 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1776 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 521 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1777
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 522 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1777 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 522 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1777 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 522 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1778
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 523 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1778 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 523 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1778 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 523 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1779
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 524 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1779 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 524 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1779 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 524 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1780
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 525 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1780 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 525 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1780 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 525 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1781
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 526 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1781 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 526 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1781 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 526 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1782
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 527 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1782 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 527 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1782 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 527 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1783
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 528 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1783 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 528 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1783 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 528 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1784
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 529 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1784 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 529 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1784 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 529 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1785
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 530 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1785 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 530 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1785 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 530 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1786
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 531 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1786 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 531 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1786 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 531 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1787
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 532 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1787 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 532 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1787 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 532 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1788
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 533 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1788 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 533 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1788 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 533 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1789
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 534 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1789 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 534 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1789 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 534 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1790
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 535 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1790 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 535 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1790 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 535 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1791
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 536 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1791 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 536 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1791 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 536 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1792
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 537 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1792 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 537 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1792 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 537 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1793
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 538 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1793 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 538 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1793 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 538 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1794
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 539 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1794 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 539 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1794 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 539 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1795
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 540 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1795 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 540 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1795 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 540 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1796
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 541 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1796 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 541 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1796 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 541 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1797
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 542 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1797 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 542 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1797 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 542 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1798
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 543 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1798 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 543 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1798 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 543 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1799
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 544 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1799 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 544 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1799 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 544 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1800
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 545 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1800 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 545 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1800 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 545 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1801
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 546 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1801 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 546 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1801 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 546 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1802
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 547 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1802 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 547 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1802 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 547 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1803
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 548 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1803 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 548 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1803 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 548 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1804
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 549 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1804 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 549 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1804 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 549 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1805
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 550 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1805 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 550 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1805 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 550 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1806
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 551 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1806 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 551 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1806 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 551 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1807
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 552 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1807 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 552 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1807 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 552 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1808
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 553 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1808 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 553 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1808 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 553 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1809
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 554 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1809 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 554 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1809 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 554 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1810
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 555 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1810 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 555 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1810 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 555 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1811
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 556 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1811 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 556 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1811 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 556 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1812
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 557 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1812 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 557 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1812 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 557 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1813
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 558 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1813 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 558 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1813 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 558 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1814
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 559 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1814 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 559 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1814 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 559 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1815
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 560 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1815 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 560 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1815 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 560 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1816
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 561 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1816 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 561 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1816 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 561 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1817
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 562 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1817 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 562 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1817 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 562 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1818
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 563 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1818 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 563 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1818 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 563 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1819
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 564 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1819 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 564 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1819 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 564 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1820
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 565 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1820 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 565 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1820 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 565 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1821
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 566 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1821 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 566 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1821 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 566 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1822
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 567 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1822 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 567 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1822 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 567 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1823
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 568 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1823 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 568 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1823 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 568 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1824
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 569 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1824 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 569 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1824 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 569 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1825
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 570 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1825 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 570 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1825 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 570 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1826
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 571 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1826 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 571 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1826 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 571 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1827
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 572 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1827 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 572 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1827 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 572 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1828
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 573 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1828 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 573 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1828 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 573 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1829
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 574 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1829 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 574 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1829 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 574 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1830
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 575 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1830 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 575 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1830 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 575 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1831
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 576 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1831 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 576 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1831 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 576 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1832
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 577 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1832 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 577 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1832 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 577 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1833
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 578 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1833 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 578 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1833 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 578 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1834
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 579 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1834 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 579 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1834 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 579 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1835
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 580 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1835 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 580 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1835 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 580 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1836
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 581 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1836 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 581 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1836 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 581 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1837
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 582 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1837 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 582 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1837 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 582 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1838
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 583 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1838 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 583 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1838 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 583 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1839
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 584 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1839 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 584 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1839 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 584 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1840
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 585 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1840 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 585 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1840 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 585 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1841
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 586 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1841 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 586 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1841 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 586 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1842
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 587 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1842 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 587 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1842 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 587 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1843
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 588 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1843 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 588 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1843 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 588 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1844
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 589 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1844 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 589 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1844 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 589 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1845
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 590 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1845 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 590 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1845 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 590 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1846
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 591 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1846 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 591 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1846 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 591 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1847
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 592 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1847 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 592 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1847 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 592 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1848
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 593 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1848 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 593 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1848 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 593 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1849
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 594 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1849 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 594 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1849 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 594 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1850
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 595 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1850 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 595 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1850 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 595 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1851
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 596 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1851 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 596 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1851 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 596 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1852
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 597 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1852 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 597 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1852 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 597 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1853
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 598 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1853 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 598 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1853 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 598 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1854
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 599 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1854 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 599 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1854 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 599 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1855
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 600 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1855 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 600 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1855 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 600 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1856
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 601 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1856 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 601 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1856 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 601 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1857
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 602 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1857 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 602 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1857 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 602 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1858
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 603 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1858 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 603 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1858 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 603 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1859
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 604 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1859 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 604 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1859 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 604 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1860
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 605 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1860 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 605 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1860 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 605 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1861
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 606 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1861 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 606 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1861 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 606 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1862
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 607 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1862 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 607 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1862 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 607 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1863
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 608 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1863 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 608 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1863 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 608 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1864
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 609 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1864 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 609 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1864 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 609 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1865
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 610 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1865 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 610 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1865 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 610 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1866
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 611 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1866 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 611 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1866 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 611 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1867
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 612 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1867 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 612 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1867 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 612 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1868
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 613 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1868 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 613 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1868 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 613 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1869
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 614 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1869 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 614 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1869 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 614 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1870
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 615 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1870 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 615 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1870 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 615 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1871
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 616 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1871 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 616 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1871 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 616 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1872
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 617 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1872 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 617 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1872 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 617 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1873
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 618 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1873 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 618 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1873 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 618 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1874
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 619 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1874 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 619 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1874 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 619 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1875
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 620 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1875 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 620 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1875 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 620 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1876
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 621 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1876 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 621 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1876 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 621 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1877
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 622 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1877 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 622 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1877 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 622 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1878
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 623 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1878 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 623 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1878 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 623 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1879
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 624 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1879 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 624 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1879 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 624 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1880
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 625 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1880 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 625 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1880 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 625 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1881
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 626 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1881 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 626 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1881 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 626 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1882
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 627 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1882 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 627 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1882 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 627 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1883
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 628 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1883 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 628 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1883 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 628 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1884
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 629 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1884 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 629 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1884 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 629 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1885
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 630 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1885 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 630 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1885 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 630 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1886
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 631 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1886 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 631 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1886 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 631 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1887
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 632 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1887 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 632 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1887 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 632 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1888
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 633 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1888 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 633 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1888 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 633 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1889
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 634 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1889 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 634 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1889 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 634 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1890
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 635 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1890 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 635 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1890 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 635 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1891
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 636 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1891 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 636 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1891 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 636 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1892
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 637 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1892 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 637 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1892 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 637 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1893
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 638 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1893 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 638 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1893 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 638 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1894
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 639 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1894 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 639 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1894 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 639 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1895
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 640 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1895 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 640 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1895 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 640 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1896
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 641 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1896 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 641 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1896 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 641 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1897
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 642 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1897 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 642 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1897 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 642 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1898
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 643 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1898 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 643 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1898 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 643 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1899
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 644 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1899 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 644 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1899 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 644 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1900
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 645 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1900 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 645 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1900 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 645 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1901
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 646 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1901 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 646 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1901 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 646 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1902
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 647 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1902 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 647 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1902 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 647 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1903
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 648 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1903 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 648 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1903 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 648 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1904
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 649 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1904 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 649 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1904 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 649 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1905
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 650 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1905 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 650 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1905 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 650 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1906
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 651 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1906 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 651 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1906 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 651 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1907
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 652 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1907 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 652 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1907 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 652 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1908
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 653 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1908 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 653 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1908 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 653 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1909
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 654 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1909 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 654 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1909 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 654 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1910
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 655 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1910 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 655 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1910 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 655 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1911
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 656 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1911 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 656 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1911 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 656 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1912
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 657 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1912 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 657 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1912 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 657 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1913
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 658 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1913 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 658 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1913 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 658 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1914
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 659 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1914 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 659 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1914 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 659 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1915
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 660 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1915 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 660 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1915 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 660 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1916
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 661 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1916 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 661 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1916 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 661 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1917
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 662 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1917 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 662 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1917 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 662 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1918
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 663 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1918 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 663 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1918 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 663 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1919
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 664 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1919 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 664 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1919 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 664 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1920
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 665 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1920 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 665 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1920 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 665 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1921
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 666 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1921 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 666 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1921 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 666 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1922
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 667 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1922 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 667 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1922 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 667 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1923
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 668 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1923 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 668 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1923 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 668 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1924
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 669 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1924 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 669 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1924 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 669 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1925
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 670 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1925 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 670 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1925 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 670 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1926
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 671 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1926 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 671 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1926 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 671 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1927
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 672 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1927 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 672 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1927 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 672 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1928
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 673 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1928 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 673 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1928 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 673 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1929
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 674 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1929 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 674 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1929 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 674 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1930
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 675 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1930 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 675 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1930 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 675 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1931
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 676 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1931 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 676 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1931 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 676 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1932
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 677 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1932 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 677 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1932 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 677 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1933
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 678 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1933 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 678 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1933 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 678 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1934
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 679 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1934 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 679 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1934 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 679 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1935
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 680 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1935 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 680 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1935 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 680 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1936
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 681 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1936 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 681 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1936 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 681 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1937
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 682 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1937 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 682 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1937 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 682 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1938
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 683 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1938 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 683 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1938 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 683 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1939
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 684 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1939 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 684 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1939 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 684 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1940
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 685 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1940 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 685 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1940 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 685 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1941
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 686 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1941 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 686 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1941 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 686 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1942
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 687 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1942 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 687 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1942 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 687 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1943
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 688 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1943 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 688 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1943 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 688 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1944
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 689 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1944 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 689 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1944 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 689 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1945
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 690 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1945 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 690 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1945 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 690 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1946
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 691 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1946 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 691 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1946 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 691 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1947
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 692 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1947 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 692 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1947 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 692 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1948
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 693 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1948 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 693 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1948 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 693 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1949
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 694 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1949 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 694 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1949 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 694 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1950
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 695 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1950 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 695 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1950 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 695 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1951
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 696 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1951 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 696 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1951 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 696 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1952
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 697 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1952 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 697 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1952 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 697 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1953
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 698 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1953 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 698 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1953 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 698 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1954
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 699 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1954 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 699 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1954 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 699 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1955
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 700 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1955 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 700 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1955 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 700 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1956
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 701 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1956 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 701 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1956 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 701 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1957
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 702 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1957 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 702 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1957 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 702 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1958
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 703 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1958 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 703 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1958 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 703 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1959
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 704 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1959 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 704 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1959 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 704 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1960
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 705 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1960 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 705 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1960 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 705 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1961
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 706 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1961 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 706 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1961 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 706 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1962
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 707 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1962 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 707 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1962 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 707 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1963
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 708 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1963 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 708 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1963 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 708 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1964
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 709 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1964 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 709 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1964 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 709 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1965
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 710 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1965 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 710 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1965 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 710 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1966
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 711 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1966 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 711 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1966 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 711 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1967
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 712 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1967 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 712 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1967 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 712 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1968
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 713 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1968 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 713 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1968 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 713 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1969
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 714 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1969 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 714 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1969 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 714 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1970
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 715 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1970 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 715 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1970 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 715 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1971
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 716 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1971 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 716 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1971 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 716 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1972
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 717 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1972 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 717 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1972 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 717 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1973
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 718 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1973 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 718 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1973 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 718 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1974
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 719 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1974 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 719 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1974 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 719 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1975
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 720 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1975 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 720 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1975 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 720 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1976
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 721 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1976 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 721 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1976 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 721 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1977
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 722 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1977 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 722 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1977 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 722 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1978
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 723 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1978 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 723 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1978 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 723 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1979
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 724 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1979 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 724 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1979 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 724 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1980
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 725 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1980 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 725 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1980 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 725 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1981
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 726 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1981 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 726 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1981 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 726 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1982
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 727 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1982 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 727 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1982 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 727 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1983
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 728 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1983 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 728 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1983 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 728 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1984
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 729 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1984 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 729 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1984 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 729 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1985
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 730 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1985 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 730 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1985 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 730 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1986
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 731 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1986 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 731 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1986 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 731 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1987
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 732 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1987 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 732 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1987 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 732 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1988
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 733 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1988 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 733 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1988 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 733 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1989
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 734 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1989 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 734 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1989 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 734 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1990
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 735 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1990 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 735 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1990 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 735 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1991
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 736 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1991 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 736 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1991 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 736 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1992
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 737 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1992 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 737 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1992 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 737 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1993
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 738 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1993 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 738 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1993 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 738 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1994
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 739 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1994 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 739 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1994 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 739 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1995
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 740 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1995 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 740 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1995 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 740 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1996
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 741 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1996 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 741 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1996 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 741 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1997
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 742 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1997 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 742 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1997 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 742 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1998
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 743 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1998 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 743 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1998 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 743 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#1999
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 744 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#1999 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 744 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#1999 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 744 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2000
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 745 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2000 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 745 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2000 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 745 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2001
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 746 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2001 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 746 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2001 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 746 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2002
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 747 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2002 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 747 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2002 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 747 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2003
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 748 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2003 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 748 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2003 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 748 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2004
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 749 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2004 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 749 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2004 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 749 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2005
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 750 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2005 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 750 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2005 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 750 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2006
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 751 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2006 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 751 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2006 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 751 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2007
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 752 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2007 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 752 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2007 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 752 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2008
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 753 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2008 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 753 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2008 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 753 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2009
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 754 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2009 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 754 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2009 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 754 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2010
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 755 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2010 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 755 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2010 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 755 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2011
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 756 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2011 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 756 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2011 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 756 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2012
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 757 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2012 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 757 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2012 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 757 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2013
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 758 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2013 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 758 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2013 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 758 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2014
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 759 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2014 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 759 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2014 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 759 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2015
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 760 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2015 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 760 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2015 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 760 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2016
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 761 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2016 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 761 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2016 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 761 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2017
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 762 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2017 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 762 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2017 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 762 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2018
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 763 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2018 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 763 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2018 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 763 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2019
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 764 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2019 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 764 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2019 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 764 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2020
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 765 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2020 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 765 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2020 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 765 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2021
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 766 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2021 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 766 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2021 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 766 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2022
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 767 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2022 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 767 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2022 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 767 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2023
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 768 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2023 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 768 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2023 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 768 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2024
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 769 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2024 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 769 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2024 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 769 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2025
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 770 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2025 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 770 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2025 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 770 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2026
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 771 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2026 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 771 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2026 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 771 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2027
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 772 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2027 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 772 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2027 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 772 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2028
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 773 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2028 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 773 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2028 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 773 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2029
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 774 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2029 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 774 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2029 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 774 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2030
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 775 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2030 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 775 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2030 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 775 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2031
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 776 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2031 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 776 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2031 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 776 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2032
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 777 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2032 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 777 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2032 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 777 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2033
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 778 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2033 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 778 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2033 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 778 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2034
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 779 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2034 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 779 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2034 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 779 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2035
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 780 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2035 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 780 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2035 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 780 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2036
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 781 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2036 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 781 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2036 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 781 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2037
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 782 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2037 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 782 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2037 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 782 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2038
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 783 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2038 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 783 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2038 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 783 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2039
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 784 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2039 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 784 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2039 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 784 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2040
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 785 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2040 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 785 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2040 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 785 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2041
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 786 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2041 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 786 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2041 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 786 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2042
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 787 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2042 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 787 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2042 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 787 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2043
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 788 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2043 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 788 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2043 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 788 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2044
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 789 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2044 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 789 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2044 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 789 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2045
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 790 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2045 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 790 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2045 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 790 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2046
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 791 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2046 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 791 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2046 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 791 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2047
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 792 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2047 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 792 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2047 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 792 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2048
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 793 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2048 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 793 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2048 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 793 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2049
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 794 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2049 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 794 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2049 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 794 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2050
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 795 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2050 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 795 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2050 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 795 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2051
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 796 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2051 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 796 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2051 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 796 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2052
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 797 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2052 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 797 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2052 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 797 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2053
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 798 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2053 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 798 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2053 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 798 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2054
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 799 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2054 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 799 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2054 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 799 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2055
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 800 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2055 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 800 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2055 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 800 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2056
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 801 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2056 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 801 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2056 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 801 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2057
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 802 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2057 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 802 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2057 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 802 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2058
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 803 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2058 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 803 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2058 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 803 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2059
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 804 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2059 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 804 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2059 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 804 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2060
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 805 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2060 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 805 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2060 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 805 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2061
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 806 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2061 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 806 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2061 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 806 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2062
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 807 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2062 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 807 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2062 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 807 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2063
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 808 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2063 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 808 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2063 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 808 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2064
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 809 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2064 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 809 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2064 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 809 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2065
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 810 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2065 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 810 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2065 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 810 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2066
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 811 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2066 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 811 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2066 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 811 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2067
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 812 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2067 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 812 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2067 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 812 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2068
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 813 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2068 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 813 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2068 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 813 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2069
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 814 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2069 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 814 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2069 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 814 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2070
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 815 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2070 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 815 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2070 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 815 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2071
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 816 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2071 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 816 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2071 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 816 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2072
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 817 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2072 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 817 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2072 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 817 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2073
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 818 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2073 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 818 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2073 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 818 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2074
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 819 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2074 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 819 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2074 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 819 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2075
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 820 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2075 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 820 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2075 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 820 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2076
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 821 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2076 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 821 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2076 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 821 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2077
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 822 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2077 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 822 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2077 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 822 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2078
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 823 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2078 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 823 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2078 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 823 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2079
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 824 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2079 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 824 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2079 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 824 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2080
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 825 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2080 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 825 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2080 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 825 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2081
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 826 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2081 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 826 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2081 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 826 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2082
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 827 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2082 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 827 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2082 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 827 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2083
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 828 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2083 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 828 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2083 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 828 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2084
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 829 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2084 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 829 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2084 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 829 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2085
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 830 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2085 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 830 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2085 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 830 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2086
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 831 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2086 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 831 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2086 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 831 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2087
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 832 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2087 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 832 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2087 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 832 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2088
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 833 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2088 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 833 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2088 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 833 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2089
stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 834 -e 4 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2089 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 834 -e 4 -l 1 -t 1 : FAIL 负责人: chengchen.liu" >> /map/stl_fail_result.txt
else
    echo "#2089 stl_service_tool -F 1 -f 19 -m 376 -e 2 -c 834 -e 4 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2090
stl_service_tool -F 1 -m 422 -f 21 -c 90 -e 53 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2090 stl_service_tool -F 1 -m 422 -f 21 -c 90 -e 53 -l 1 -t 1 : FAIL 负责人: 李平" >> /map/stl_fail_result.txt
else
    echo "#2090 stl_service_tool -F 1 -m 422 -f 21 -c 90 -e 53 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2091
stl_service_tool -F 1 -m 421 -f 21 -c 92 -e 53 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2091 stl_service_tool -F 1 -m 421 -f 21 -c 92 -e 53 -l 1 -t 1 : FAIL 负责人: 李平" >> /map/stl_fail_result.txt
else
    echo "#2091 stl_service_tool -F 1 -m 421 -f 21 -c 92 -e 53 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2092
stl_service_tool -F 1 -m 420 -f 21 -c 116 -e 53 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2092 stl_service_tool -F 1 -m 420 -f 21 -c 116 -e 53 -l 1 -t 1 : FAIL 负责人: 李平" >> /map/stl_fail_result.txt
else
    echo "#2092 stl_service_tool -F 1 -m 420 -f 21 -c 116 -e 53 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2093
stl_service_tool -F 1 -m 419 -f 21 -c 118 -e 53 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2093 stl_service_tool -F 1 -m 419 -f 21 -c 118 -e 53 -l 1 -t 1 : FAIL 负责人: 李平" >> /map/stl_fail_result.txt
else
    echo "#2093 stl_service_tool -F 1 -m 419 -f 21 -c 118 -e 53 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2094
stl_service_tool -F 1 -m 424 -f 22 -c 86 -e 53 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2094 stl_service_tool -F 1 -m 424 -f 22 -c 86 -e 53 -l 1 -t 1 : FAIL 负责人: 李平" >> /map/stl_fail_result.txt
else
    echo "#2094 stl_service_tool -F 1 -m 424 -f 22 -c 86 -e 53 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

#2095
stl_service_tool -F 1 -m 423 -f 22 -c 88 -e 53 -l 1 -t 1
if [ $? -ne 0 ]; then
    echo "#2095 stl_service_tool -F 1 -m 423 -f 22 -c 88 -e 53 -l 1 -t 1 : FAIL 负责人: 李平" >> /map/stl_fail_result.txt
else
    echo "#2095 stl_service_tool -F 1 -m 423 -f 22 -c 88 -e 53 -l 1 -t 1 : PASS" >> /map/stl_pass_result.txt
fi

sleep 0.1

ls /map/stl_fail_result.txt && cat /map/stl_fail_result.txt && exit 1
exit 0
