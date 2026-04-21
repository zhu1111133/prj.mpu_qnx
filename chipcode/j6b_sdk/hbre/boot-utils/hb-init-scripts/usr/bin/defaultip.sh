#!/bin/ksh

dec2hex(){
	printf "0x%x" $1
}

update-alternatives --set iptables /usr/sbin/iptables-legacy

netlist="eth0 eth1 eth2 eth3 eth4 eth5"
for net in $netlist; do
	if [ -e /sys/class/net/$net ]; then
		echo 1 > /sys/class/net/$net/threaded
		macaddr=`hrut_mac g $net`
		if [[ "$macaddr" == "ff:ff:ff:ff:ff:ff" ]];then
			hrut_mac c $net
			macaddr=`hrut_mac g $net`
		fi
		if [[ "$macaddr" == "00:00:00:00:00:00" ]];then
			addr=$(dd if=/dev/urandom bs=1024 count=1 2>/dev/null|md5sum|sed 's/^\(..\)\(..\)\(..\)\(..\)\(..\).*$/\1:\2:\3:\4:\5/')
			addr_0=$(dd if=/dev/urandom bs=1024 count=1 2>/dev/null|md5sum|sed 's/^\(..\).*$/\1/')
			addr_0=`printf '%d\n' 0x$addr_0`
			addr_0=$((addr_0|0x2))
			addr_0=$((addr_0&0xfe))
			addr_0=`printf '%x\n' $addr_0`
			macaddr="$addr_0:$addr"
			hrut_mac  s $net $macaddr
		fi
		echo $macaddr
		ifconfig $net down
		ifconfig $net hw ether $macaddr
		ifconfig $net up
		hrut_ipfull g $net
		if [ -f /tmp/ip_mask_$net ];then
			MASK=`cat /tmp/ip_mask_$net`
		else
			MASK="255.255.255.0"
		fi

		if [ -f /tmp/ip_ip_$net ];then
			IP=`cat /tmp/ip_ip_$net`
			ifconfig $net $IP netmask $MASK
		fi
		if [ -f /tmp/ip_gw_$net ];then
			GATEWAY=`cat /tmp/ip_gw_$net`
			route add default gw $GATEWAY
		fi
	fi
done

# 检查是否为J6P
if [ "$(cat /sys/class/boardinfo/soc_name 2>/dev/null)" = "J6P" ]; then
	# 检查globaltime是否为phc
	if [ "$(cat /sys/devices/platform/soc/3b02002c.globaltime/globaltime 2>/dev/null)" -eq 1 ]; then
		# 获取phcindex对应的eth
		index=$(cat /sys/devices/platform/soc/3b02002c.globaltime/phcindex 2>/dev/null)
		interface="eth${index}"
		ethtool hobot_gmac --set-flex-pps $interface index 0 fpps on interval 1000000000
		echo "J6P config $interface pps source"
	fi

	# close hdc366a0,hdc366b0 xgmac1 fusa
	if [ "$(cat /sys/class/boardinfo/board_name 2>/dev/null)" = "J6P_HDC366_A_V0.00" ]; then
		stl_service_tool -F 7 -f 19 -c 132 -o 2
	fi
	if [ "$(cat /sys/class/boardinfo/board_name 2>/dev/null)" = "J6P_HDC366_B_V0.00" ]; then
		stl_service_tool -F 7 -f 19 -c 132 -o 2
	fi
fi
exit 0
