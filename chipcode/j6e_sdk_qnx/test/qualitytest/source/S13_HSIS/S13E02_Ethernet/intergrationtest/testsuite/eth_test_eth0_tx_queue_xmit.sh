#!/bin/bash

#清空内核打印
dmesg -C
#删除tc配置
tc qdisc del dev eth0 root
#打开网卡驱动发送函数打印
echo "func hobot_netdev_start_xmit +p" >/sys/kernel/debug/dynamic_debug/control


#将优先级0的报文映射到队列7上:
tc qdisc add dev eth0 parent root handle 6666 mqprio num_tc 8 map 7 1 1 0 0 0 2 0 0 0 0 0 0 0 0 0 queues 1@0 1@1 1@2 1@3 1@4 1@5 1@6 1@7 hw 0

iperf3 -c 192.168.0.55 -b 10M -u -l 8k -t 3
sleep 0.5
dmesg | grep "tx queue:7" > tx_queue_7.log
queue_7=$?
#判断队列7是否发送成功
if [ "$queue_7" -eq 0 ]; then
    echo "test tx queue 7 success"
else
    echo "test tx queue 7 failed"
    exit 1
fi

#删除tc配置
tc qdisc del dev eth0 root
#清空内核打印
dmesg -C


#将优先级0的报文映射到队列6上:
tc qdisc add dev eth0 parent root handle 6666 mqprio num_tc 7 map 6 1 1 0 0 0 2 0 0 0 0 0 0 0 0 0 queues 1@0 1@1 1@2 1@3 1@4 1@5 1@6 hw 0

iperf3 -c 192.168.0.55 -b 10M -u -l 8k -t 3
sleep 0.5
dmesg | grep "tx queue:6" > tx_queue_6.log
queue_6=$?
#判断队列6是否发送成功
if [ "$queue_6" -eq 0 ]; then
    echo "test tx queue 6 success"
else
    echo "test tx queue 6 failed"
    exit 1
fi

#删除tc配置
tc qdisc del dev eth0 root
#清空内核打印
dmesg -C


#将优先级0的报文映射到队列5上:
tc qdisc add dev eth0 parent root handle 6666 mqprio num_tc 6 map 5 1 1 0 0 0 2 0 0 0 0 0 0 0 0 0 queues 1@0 1@1 1@2 1@3 1@4 1@5 hw 0

iperf3 -c 192.168.0.55 -b 10M -u -l 8k -t 3
sleep 0.5
dmesg | grep "tx queue:5" > tx_queue_5.log
queue_5=$?
#判断队列5是否发送成功
if [ "$queue_5" -eq 0 ]; then
    echo "test tx queue 5 success"
else
    echo "test tx queue 5 failed"
    exit 1
fi

#删除tc配置
tc qdisc del dev eth0 root
#清空内核打印
dmesg -C


#将优先级0的报文映射到队列4上:
tc qdisc add dev eth0 parent root handle 6666 mqprio num_tc 5 map 4 1 1 0 0 0 2 0 0 0 0 0 0 0 0 0 queues 1@0 1@1 1@2 1@3 1@4 hw 0

iperf3 -c 192.168.0.55 -b 10M -u -l 8k -t 3
sleep 0.5
dmesg | grep "tx queue:4" > tx_queue_4.log
queue_4=$?
#判断队列4是否发送成功
if [ "$queue_4" -eq 0 ]; then
    echo "test tx queue 4 success"
else
    echo "test tx queue 4 failed"
    exit 1
fi

#删除tc配置
tc qdisc del dev eth0 root
#清空内核打印
dmesg -C



#将优先级0的报文映射到队列3上:
tc qdisc add dev eth0 parent root handle 6666 mqprio num_tc 4 map 3 1 1 0 0 0 2 0 0 0 0 0 0 0 0 0 queues 1@0 1@1 1@2 1@3 hw 0

iperf3 -c 192.168.0.55 -b 10M -u -l 8k -t 3
sleep 0.5
dmesg | grep "tx queue:3" > tx_queue_3.log
queue_3=$?
#判断队列3是否发送成功
if [ "$queue_3" -eq 0 ]; then
    echo "test tx queue 3 success"
else
    echo "test tx queue 3 failed"
    exit 1
fi

#删除tc配置
tc qdisc del dev eth0 root
#清空内核打印
dmesg -C




#将优先级0的报文映射到队列2上:
tc qdisc add dev eth0 parent root handle 6666 mqprio num_tc 3 map 2 1 1 0 0 0 2 0 0 0 0 0 0 0 0 0 queues 1@0 1@1 1@2 hw 0

iperf3 -c 192.168.0.55 -b 10M -u -l 8k -t 3
sleep 0.5
dmesg | grep "tx queue:2" > tx_queue_2.log
queue_2=$?
#判断队列2是否发送成功
if [ "$queue_2" -eq 0 ]; then
    echo "test tx queue 2 success"
else
    echo "test tx queue 2 failed"
    exit 1
fi

#删除tc配置
tc qdisc del dev eth0 root
#清空内核打印
dmesg -C



#将优先级0的报文映射到队列1上:
tc qdisc add dev eth0 parent root handle 6666 mqprio num_tc 2 map 1 1 1 0 0 0 0 0 0 0 0 0 0 0 0 0 queues 1@0 1@1 hw 0

iperf3 -c 192.168.0.55 -b 10M -u -l 8k -t 3
sleep 0.5
dmesg | grep "tx queue:1" > tx_queue_1.log
queue_1=$?
#判断队列1是否发送成功
if [ "$queue_1" -eq 0 ]; then
    echo "test tx queue 1 success"
else
    echo "test tx queue 1 failed"
    exit 1
fi

#删除tc配置
tc qdisc del dev eth0 root
#清空内核打印
dmesg -C
#关闭网卡驱动发送函数打印
echo "func hobot_netdev_start_xmit -p" >/sys/kernel/debug/dynamic_debug/control
exit 0







