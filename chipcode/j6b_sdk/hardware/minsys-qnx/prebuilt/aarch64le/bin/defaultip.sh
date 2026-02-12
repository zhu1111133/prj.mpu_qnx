#!/bin/ksh

echo "Starting IP config ..."

board_id=$(cat /sys/class/boardinfo/adc_boardid | tr -d ' \n')

echo "Detected board_id = $board_id"

board_mac_addrss=02:47:57:4D:00:60
debug_mac_addrss=02:50:51:00:00:02
board_ip_addrss=172.16.2.60
debug_ip_addrss=10.43.0.28
board_netmask=255.255.255.0
debug_netmask=255.255.255.0

ifconfig dwceqos0 down
if [ -f /opt/mac_addr_dwceqos0 ];then
	MAC_0=`cat /opt/mac_addr_dwceqos0`
	ifconfig dwceqos0 ether $MAC_0
else
	ifconfig dwceqos0 ether $board_mac_addrss
fi

if [ -f /opt/ip_mask_dwceqos0 ];then
	MASK_0=`cat /opt/ip_mask_dwceqos0`
else
	MASK_0=$board_netmask
fi

if [ -f /opt/ip_dwceqos0 ];then
	IP_0=`cat /opt/ip_dwceqos0`
	ifconfig dwceqos0 $IP_0 netmask $MASK_0
else
	ifconfig dwceqos0 $board_ip_addrss netmask $board_netmask
fi
ifconfig dwceqos0 up
ifconfig dwceqos0 tso

# --- 创建 VLAN 2 on dwceqos0 ---# 检查 vlan 模块是否已加载（QNX 通常默认支持）# 创建虚拟接口：dwceqos0.2
ifconfig dwceqos0.2 create
# 配置 VLAN 接口 IP
ifconfig dwceqos0.2 172.16.2.60 netmask 255.255.255.0 up

# >>> 在这里添加 ARP 静态绑定 <<<
#arp -s 172.16.2.99 02:47:57:4d:00:99
#echo "Static ARP entry added for 172.16.2.99"

DEBUG_ETH_NODE="/dev/io-sock/devs-dwceqos.so/dwceqos1"

if [ -e "$DEBUG_ETH_NODE" ]; then
	ifconfig dwceqos1 down
	if [ -f /opt/mac_addr_dwceqos1 ];then
		MAC_1=`cat /opt/mac_addr_dwceqos1`
		ifconfig dwceqos1 ether $MAC_1
	else
		ifconfig dwceqos1 ether $debug_mac_addrss
	fi
	
	if [ -f /opt/ip_mask_dwceqos1 ];then
		MASK_1=`cat /opt/ip_mask_dwceqos1`
	else
		MASK_1=$debug_netmask
	fi
	
	if [ -f /opt/ip_dwceqos1 ];then
		IP_1=`cat /opt/ip_dwceqos1`
		ifconfig dwceqos1 $IP_1 netmask $MASK_1
	else
		ifconfig dwceqos1 $debug_ip_addrss netmask $debug_netmask
	fi
	ifconfig dwceqos1 up
	ifconfig dwceqos1 tso
fi

exit 0
