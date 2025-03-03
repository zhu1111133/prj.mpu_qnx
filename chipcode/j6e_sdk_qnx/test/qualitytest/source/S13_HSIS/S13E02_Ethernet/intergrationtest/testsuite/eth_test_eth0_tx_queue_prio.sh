#!/bin/bash

#清空内核打印
dmesg -C
#删除tc配置
tc.iproute2 qdisc del dev eth0 root
#打开网卡驱动发送函数打印
echo "func hobot_netdev_select_queue +p" >/sys/kernel/debug/dynamic_debug/control

#确保eth0 up
ifconfig eth0 192.168.0.66 netmask 255.255.255.0
sleep 0.5

#将优先级1,2,3,4,5,6,7的报文依次映射到队列1,2,3,4,5,6,7上:
tc.iproute2 qdisc add dev eth0 parent root handle 6666 mqprio num_tc 8 map 0 1 2 3 4 5 6 7 queues 1@0 1@1 1@2 1@3 1@4 1@5 1@6 1@7 hw 0

#测试优先级7
tperf eth0 500 7 
sleep 0.5
dmesg | grep skb_prio=7 > tx_prio_7.log

cat tx_prio_7.log | grep queue=7 | tail -5
prio_7=$?
#判断队列7发送prio7是否发送成功
if [ "$prio_7" -eq 0 ]; then
    echo "test tx prio 7 at queue 7 success"
else
    echo "test tx prio 7 at queue 7 failed"
    exit 1
fi

#测试优先级6
tperf eth0 500 6 
sleep 0.5
dmesg | grep skb_prio=6 > tx_prio_6.log

cat tx_prio_6.log | grep queue=6 | tail -5
prio_6=$?
#判断队列6发送prio6是否发送成功
if [ "$prio_6" -eq 0 ]; then
    echo "test tx prio 6 at queue 6 success"
else
    echo "test tx prio 6 at queue 6 failed"
    exit 1
fi

#测试优先级5
tperf eth0 500 5 
sleep 0.5
dmesg | grep skb_prio=5 > tx_prio_5.log

cat tx_prio_5.log | grep queue=5 | tail -5
prio_5=$?
#判断队列5发送prio5是否发送成功
if [ "$prio_5" -eq 0 ]; then
    echo "test tx prio 5 at queue 5 success"
else
    echo "test tx prio 5 at queue 5 failed"
    exit 1
fi


#测试优先级4
tperf eth0 500 4 
sleep 0.5
dmesg | grep skb_prio=4 > tx_prio_4.log

cat tx_prio_4.log | grep queue=4 | tail -5
prio_4=$?
#判断队列4发送prio4是否发送成功
if [ "$prio_4" -eq 0 ]; then
    echo "test tx prio 4 at queue 4 success"
else
    echo "test tx prio 4 at queue 4 failed"
    exit 1
fi



#测试优先级3
tperf eth0 500 3 
sleep 0.5
dmesg | grep skb_prio=3 > tx_prio_3.log

cat tx_prio_3.log | grep queue=3 | tail -5
prio_3=$?
#判断队列3发送prio3是否发送成功
if [ "$prio_3" -eq 0 ]; then
    echo "test tx prio 3 at queue 3 success"
else
    echo "test tx prio 3 at queue 3 failed"
    exit 1
fi



#测试优先级2
tperf eth0 500 2 
sleep 0.5
dmesg | grep skb_prio=2 > tx_prio_2.log

cat tx_prio_2.log | grep queue=2 | tail -5
prio_2=$?
#判断队列2发送prio2是否发送成功
if [ "$prio_2" -eq 0 ]; then
    echo "test tx prio 2 at queue 2 success"
else
    echo "test tx prio 2 at queue 2 failed"
    exit 1
fi



#测试优先级1
tperf eth0 500 1 
sleep 0.5
dmesg | grep skb_prio=1 > tx_prio_1.log

cat tx_prio_1.log | grep queue=1 | tail -5
prio_1=$?
#判断队列1发送prio1是否发送成功
if [ "$prio_1" -eq 0 ]; then
    echo "test tx prio 1 at queue 1 success"
else
    echo "test tx prio 1 at queue 1 failed"
    exit 1
fi

#删除tc配置
tc.iproute2 qdisc del dev eth0 root
#清空内核打印
dmesg -C
#关闭网卡驱动发送函数打印
echo "func hobot_netdev_select_queue -p" >/sys/kernel/debug/dynamic_debug/control
exit 0







