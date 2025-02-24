#!/bin/bash


echo "begin test J6 tx vlan insert"

#清空内核打印
dmesg -C

# 使用ifconfig命令获取网卡0.3的状态
ifconfig_output=$(ifconfig eth0.3)

# 判断网卡0.3是否已经up
if [[ $ifconfig_output == *"UP"* ]]; then
    echo "eth0.3 was ok"
else
    # 添加vlan和设置IP地址
    echo "eth0.3 was not up, config up"
    ip link add link eth0 name eth0.3 type vlan id 3
    ifconfig eth0.3 172.31.3.55 netmask 255.255.255.0
fi

#打开tx vlan insert
ethtool -K eth0 txvlan on

#打开debug打印
echo "func check_vlan_insert +p" >/sys/kernel/debug/dynamic_debug/control

ping 172.31.3.66 -c 3

if dmesg | grep -q "check_vlan_insert, tag:"; then
	echo "test tx vlan insert success"
else
    exit 1
fi

#关闭tx vlan insert
ethtool -K eth0 txvlan off

#清空内核打印
dmesg -C

ping 172.31.3.66 -c 3

if dmesg | grep -q "check_vlan_insert, have no vlan tag"; then
	#清空内核打印
	dmesg -C

	#打开tx vlan insert
	ethtool -K eth0 txvlan on

	#关闭debug打印
	echo "func check_vlan_insert -p" >/sys/kernel/debug/dynamic_debug/control
	echo "test tx vlan insert success"
    exit 0
else
    exit 1
fi


