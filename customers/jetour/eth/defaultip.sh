#!/bin/bash

###===jetour linux  eth config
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


vlan_cfg()
{
    net=$1
    id=$2
    pcp=$3
    ip link add link $net name vlan$id type vlan id $id
    ip addr add 192.168.$id.11/24 dev vlan$id
    ip link set vlan$id up
    ip link set vlan$id type vlan egress 0:$pcp 1:$pcp 2:$pcp 3:$pcp 4:$pcp 5:$pcp 6:$pcp 7:$pcp

}
netlist="eth0 eth1"
for net in $netlist; do

     if [ "$net" == "eth0" ];then
        if [ -e /sys/class/net/$net ]; then
            macaddr=`hrut_mac g $net`
            if [ "$macaddr" != "02:50:51:00:00:02" ];then
                ip link set dev $net down
                ip link set dev $net address 02:50:51:00:00:02
                ip link set dev $net up
            fi
            
            ip addr add 10.44.0.28/24 dev $net
            ip link set dev $net up
        fi
    fi
    
    if [ "$net" == "eth1" ];then
        if [ -e /sys/class/net/$net ]; then
            macaddr=`hrut_mac g $net`
            if [ "$macaddr" != "02:51:52:00:00:0B" ];then
                ip link set dev $net down
                ip link set dev $net address 02:51:52:00:00:0B
                ip link set dev $net up
            fi
            
            # Add additional configuration here
            echo "Add EINC configuration for eth1..."
            ip addr add 10.43.0.28/24 dev $net
 
            echo "Configuring network interface eth1..."
            vlan_cfg $net 54 5
            vlan_cfg $net 55 4
            vlan_cfg $net 56 6
            vlan_cfg $net 57 0
            vlan_cfg $net 61 7
            vlan_cfg $net 62 6
            vlan_cfg $net 65 5
            vlan_cfg $net 69 4
            vlan_cfg $net 71 0
            vlan_cfg $net 72 0

            # config static ARP
            #==tbox
            ip neigh replace 192.168.57.1 lladdr 02:51:52:00:00:01 nud perm dev vlan57
            ip neigh replace 192.168.61.1 lladdr 02:51:52:00:00:01 nud perm dev vlan61
            ip neigh replace 192.168.62.1 lladdr 02:51:52:00:00:01 nud perm dev vlan62
            ip neigh replace 192.168.71.1 lladdr 02:51:52:00:00:01 nud perm dev vlan71
            ip neigh replace 192.168.72.1 lladdr 02:51:52:00:00:01 nud perm dev vlan72

            #==ICC Android
            ip neigh replace 192.168.54.31 lladdr 02:51:52:00:00:1F nud perm dev vlan54
            ip neigh replace 192.168.55.31 lladdr 02:51:52:00:00:1F nud perm dev vlan55
            ip neigh replace 192.168.56.31 lladdr 02:51:52:00:00:1F nud perm dev vlan56
            ip neigh replace 192.168.61.31 lladdr 02:51:52:00:00:1F nud perm dev vlan61
            ip neigh replace 192.168.62.31 lladdr 02:51:52:00:00:1F nud perm dev vlan62
            ip neigh replace 192.168.69.31 lladdr 02:51:52:00:00:1F nud perm dev vlan69
            
            #==ICC QNX
            ip neigh replace 192.168.54.32 lladdr 02:51:52:00:00:20 nud perm dev vlan54
            ip neigh replace 192.168.55.32 lladdr 02:51:52:00:00:20 nud perm dev vlan55
            ip neigh replace 192.168.56.32 lladdr 02:51:52:00:00:20 nud perm dev vlan56
            ip neigh replace 192.168.61.32 lladdr 02:51:52:00:00:20 nud perm dev vlan61
            ip neigh replace 192.168.62.32 lladdr 02:51:52:00:00:20 nud perm dev vlan62
            ip neigh replace 192.168.69.32 lladdr 02:51:52:00:00:20 nud perm dev vlan69

            #===DVR
            ip neigh replace 192.168.65.39 lladdr 02:51:52:00:00:27 nud perm dev vlan65
        fi
    fi

done

##====set port range===
echo "52000 60999" > /proc/sys/net/ipv4/ip_local_port_range

##====reserve ports used by project modules========
##echo "49999,55560,40000-43400,5001,51010,51011,51013,51020,51987" > /proc/sys/net/ipv4/ip_local_reserved_ports

##=====disable ipv6
sysctl -w net.ipv6.conf.all.disable_ipv6=1
sysctl -w net.ipv6.conf.default.disable_ipv6=1

##==== ignore ipv4 icmp multicast
sysctl -w net.ipv4.icmp_echo_ignore_broadcasts=1

##synack_retries 6
sysctl -w net.ipv4.tcp_synack_retries=6

##====set ttl to 1==========
sysctl -w net.ipv4.ip_default_ttl=1
##===disable IP fragmentation 
sysctl -w net.ipv4.ip_no_pmtu_disc=0
sysctl -w net.ipv4.ipfrag_low_thresh=0
sysctl -w net.ipv4.ipfrag_high_thresh=0
##===disable dhcp====
iptables -A INPUT -p udp --dport 67:68 -j DROP
iptables -A OUTPUT -p udp --sport 67:68 -j DROP
##====add nameserver

echo "nameserver 192.168.72.1" > /etc/resolv.conf
echo "nameserver 114.114.114.114" >> /etc/resolv.conf

##===add  tbox as default route  for web visit
iptables -t mangle -A OUTPUT -o vlan72 -j TTL --ttl-set 64
ip route add default via 192.168.72.1 dev vlan72

exit 0

