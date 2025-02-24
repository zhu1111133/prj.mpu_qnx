#!/bin/bash


#tso是默认开启的
# 获取iperf3执行前的tx_tso_frames值
before=$(ethtool -S eth1 | grep tx_tso_frames | awk '{print $2}')
#close tso
ethtool -K eth1 tso off

# 执行iperf3
iperf3 -c 10.106.32.23 -b 200M -p 5005 -t 5
sleep 1

# 获取iperf3执行后的tx_tso_frames值
after=$(ethtool -S eth1 | grep tx_tso_frames | awk '{print $2}')

# 计算差值
difference=$((after - before))


# 判断差值是否大于0
if [ $difference -eq 0 ]; then
	echo "close tso success, reopen tso"
	ethtool -K eth1 tso on
else
	echo "close tso failed"
    exit 1
fi


# 读取寄存器的值
register_value=$(devmem 0x33100000)
sleep 1
# 提取第27位的值
bit27=$(($register_value >> 27 & 1))

# 判断第27位是否为1
if [ $bit27 -eq 1 ]; then
    echo "rx checksum is open, now test close"
	ethtool -K eth1 off
	# 读取寄存器的值
	register_value=$(devmem 0x33100000)
	sleep 1
	# 提取第27位的值
	bit27=$(($register_value >> 27 & 1))
	# 判断第27位是否为0
	if [ $bit27 -eq 0 ]; then
		echo "test rx checksum close success, reopen"
		ethtool -K eth1 on
		exit 0
	fi
fi





