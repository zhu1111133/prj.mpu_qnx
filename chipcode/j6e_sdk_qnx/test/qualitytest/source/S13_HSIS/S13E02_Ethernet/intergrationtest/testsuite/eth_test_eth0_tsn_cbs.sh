#!/bin/bash


#设置cbs
/usr/hobot/bin/tc.iproute2 qdisc add dev eth0 parent root handle 6666 mqprio num_tc 2 map 0 1 0 0 0 0 1 0 0 0 0 0 0 0 0 0 queues 1@0 1@1 hw 0;tc.iproute2 qdisc replace dev eth0 parent 6666:2 cbs idleslope 500 sendslope -99500 hicredit 7 locredit -1492 offload 1

tperf eth0 1000 1 > eth0_prio_1.log
sleep 4

result_1=$(cat eth0_prio_1.log | grep "Mbps" | awk -F'.' '{print $1}')
echo $result_1
if (( $result_1 < 6 )); then
    echo "queue 1 返回值小于6 Mbps"
else
    echo "queue 1 返回值大于6 Mbps，cbs test failed"
	exit 1
fi

tperf eth0 1000 2 > eth0_prio_2.log
sleep 1
result_2=$(cat eth0_prio_2.log | grep "Mbps" | awk -F'.' '{print $1}')
if (( $result_2 < 6 )); then
    echo "queue 2 返回值小于6 Mbps, cbs test failed"
	exit 1
else
    echo "queue 2 返回值大于6 Mbps, cbs test success"
fi


#删除tc配置
tc.iproute2 qdisc del dev eth0 root
exit 0







