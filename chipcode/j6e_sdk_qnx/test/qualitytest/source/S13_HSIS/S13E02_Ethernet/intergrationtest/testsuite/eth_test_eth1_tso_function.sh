#!/bin/bash

# 获取iperf3执行前的tx_tso_frames值
before=$(ethtool -S eth1 | grep tx_tso_frames | awk '{print $2}')

# 执行iperf3
iperf3 -c 10.106.32.23 -b 200M -p 5005 -t 5
sleep 1

# 获取iperf3执行后的tx_tso_frames值
after=$(ethtool -S eth1 | grep tx_tso_frames | awk '{print $2}')

# 计算差值
difference=$((after - before))

# 判断差值是否大于0
if [ $difference -gt 0 ]; then
	echo "test tso function success"
    exit 0
else
	echo "test tso function failed"
    exit 1
fi
