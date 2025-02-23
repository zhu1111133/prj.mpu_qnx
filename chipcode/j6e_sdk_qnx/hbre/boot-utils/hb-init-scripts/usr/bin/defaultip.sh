#!/bin/bash

dec2hex(){
	printf "0x%x" $1
}


set_eth0_default_ip(){
	IP_default=$(cat /tmp/ip_ip_eth0)
	if [ x"$IP_default" == x"default" ]; then
		IP_default=
	fi
	netmask_default=255.255.255.0
	echo "set eth0 default ipaddr"

	ifconfig eth0 $IP_default netmask $netmask_default
}



set_eth1_default_ip(){
	IP_default=$(cat /tmp/ip_ip_eth1)
	if [ x"$IP_default" == x"default" ]; then
		IP_default=
	fi
	netmask_default=255.255.255.0

	echo "set eth1 default ipaddr"
	ifconfig eth1 $IP_default netmask $netmask_default
}


set_default_ip(){
	echo $1
	if [ "eth0" = "$1" ];then
		set_eth0_default_ip
	else
		set_eth1_default_ip
	fi
}


netlist="eth0 eth1"
for net in $netlist; do
	if [ -e /sys/class/net/$net ]; then
		echo 1 > /sys/class/net/$net/threaded
		macaddr=`hrut_mac g $net`
		if [ "$macaddr" == "ff:ff:ff:ff:ff:ff" ];then
			hrut_mac c $net
		fi

		macaddr=`hrut_mac g $net`
		tddr=$(hrut_mac g eth0 | awk 'NR==3 {print $0}')
		if [ "$macaddr" == "00:00:00:00:00:00" ];then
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
		hrut_ipfull g $net
		if [ -f /tmp/ip_mask_$net ];then
			MASK=`cat /tmp/ip_mask_$net`
		else
			MASK="255.255.255.0"
		fi

		if [ -f /tmp/ip_ip_$net ];then
			IP=`cat /tmp/ip_ip_$net`
			ifconfig $net $IP netmask $MASK
		else
			#if there is no default ip, setup it
			set_default_ip $net
		fi
		if [ -f /tmp/ip_gw_$net ];then
			GATEWAY=`cat /tmp/ip_gw_$net`
			route add default gw $GATEWAY
		fi
	fi
done
exit 0

