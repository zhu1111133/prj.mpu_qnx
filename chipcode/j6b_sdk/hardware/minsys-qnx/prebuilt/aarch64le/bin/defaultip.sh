#!/bin/ksh

dec2hex(){
	printf "0x%x" $1
}


# set_eth0_default_ip(){
# 	IP_default=$(cat /tmp/ip_ip_eth0)
# 	if [ x"$IP_default" == x"default" ]; then
# 		IP_default=
# 	fi
# 	netmask_default=255.255.255.0
# 	echo "set eth0 default ipaddr"

# 	ifconfig dwceqos0 inet $IP_default netmask $netmask_default
# }



# set_eth1_default_ip(){
# 	IP_default=$(cat /tmp/ip_ip_eth1)
# 	if [ x"$IP_default" == x"default" ]; then
# 		IP_default=
# 	fi
# 	netmask_default=255.255.255.0

# 	echo "set eth1 default ipaddr"
# 	ifconfig dwceqos1 inet $IP_default netmask $netmask_default
# }


# set_default_ip(){
# 	echo $1
# 	if [ "eth0" = "$1" ];then
# 		set_eth0_default_ip
# 	else
# 		set_eth1_default_ip
# 	fi
# }

# BOARD_NAME_FILE="/sys/class/boardinfo/board_name"
# TARGET_BOARD="J6B_EVM_PLUS_V1.0"
# current_board=$(cat "$BOARD_NAME_FILE" | tr -d ' \n')

# if [ "$current_board" = "J6B_EVM_PLUS_V1.0" ]; then
#     netlist="eth0"
# else
#     netlist="eth0 eth1"
# fi

# for net in $netlist; do
# 	macaddr=`hrut_mac g $net`
# 	if [ "$macaddr" == "ff:ff:ff:ff:ff:ff" ];then
# 		hrut_mac c $net
# 	fi

# 	macaddr=`hrut_mac g $net`
# 	tddr=$(hrut_mac g eth0 | awk 'NR==3 {print $0}')
# 	if [ "$macaddr" == "00:00:00:00:00:00" ];then
# 		addr=$(dd if=/dev/urandom bs=1024 count=1 2>/dev/null|md5sum|sed 's/^\(..\)\(..\)\(..\)\(..\)\(..\).*$/\1:\2:\3:\4:\5/')
# 		addr_0=$(dd if=/dev/urandom bs=1024 count=1 2>/dev/null|md5sum|sed 's/^\(..\).*$/\1/')
# 		addr_0=`printf '%d\n' 0x$addr_0`
# 		addr_0=$((addr_0|0x2))
# 		addr_0=$((addr_0&0xfe))
# 		addr_0=`printf '%x\n' $addr_0`
# 		macaddr="$addr_0:$addr"
# 		hrut_mac  s $net $macaddr
# 	fi
# 	echo $macaddr
# 	if [ "$net" == "eth0" ]; then
# 		ifconfig dwceqos0 down
# 		ifconfig dwceqos0 ether $macaddr
# 	elif [ "$net" == "eth1" ]; then
# 		ifconfig dwceqos1 down
# 		ifconfig dwceqos1 ether $macaddr
# 	fi
# 	hrut_ipfull g $net
# 	if [ -f /tmp/ip_mask_$net ];then
# 		MASK=`cat /tmp/ip_mask_$net`
# 	else
# 		MASK="255.255.255.0"
# 	fi

# 	if [ -f /tmp/ip_ip_$net ];then
# 		IP=`cat /tmp/ip_ip_$net`
# 		if [ "$net" == "eth0" ]; then
# 			ifconfig dwceqos0 inet $IP netmask $MASK
# 		elif [ "$net" == "eth1" ]; then
# 			ifconfig dwceqos1 inet $IP netmask $MASK
# 		fi
# 	fi
# 	if [ -f /tmp/ip_gw_$net ];then
# 		GATEWAY=`cat /tmp/ip_gw_$net`
# 		route add default $GATEWAY
# 	fi
# done
echo "Starting IP config ..."
ifconfig dwceqos0 down
ifconfig dwceqos0 ether 02:50:51:00:00:0B
ifconfig dwceqos0 10.44.0.28 netmask 255.255.255.0
ifconfig dwceqos0 up

DEBUG_ETH_NODE="/dev/io-sock/devs-dwceqos.so/dwceqos1"

if [ -e "$DEBUG_ETH_NODE" ]; then
	ifconfig dwceqos1 down
	ifconfig dwceqos1 ether 02:50:51:00:00:02
	ifconfig dwceqos1 10.43.0.28 netmask 255.255.255.0
	ifconfig dwceqos1 up
fi


exit 0
