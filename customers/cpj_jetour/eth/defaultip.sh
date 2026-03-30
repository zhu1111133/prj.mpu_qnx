#!/bin/bash

#---for  cpj_jetour proj---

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
    netcard=$1
    id=$2
    pcpprio=$3
    ##1. Create vlan interface with parent emac0
    ifconfig vlan$id create
    if_up -p vlan$id
    ifconfig vlan$id vlan $id vlandev $netcard
    ifconfig vlan$id vlanpcp $pcpprio
    ifconfig vlan$id 192.168.$id.11/24 up
    ifconfig vlan$id -arp
}

 
netcard0="eth0"
netcard1="eth1"
netcard0_ip="10.44.0.28"
netcard1_ip="10.43.0.28"
base_vlan="vlan72"
netcard0_ip_OK=0
netcard1_ip_OK=0
netcard1_vlan_OK=0
count=5

##=======disable ipv6 auto config====
sysctl -w net.inet6.ip6.auto_linklocal=0
##================================
while [ $count -gt 0 ]
do  
    eth_if=$(ifconfig $netcard0 | grep "inet " | awk '{print $2}')
    if [ "$eth_if"  != "$netcard0_ip" ]; then
        echo "<debug> time : $count. $netcard0"
        #ifconfig $netcard0 down
        #ifconfig $netcard0 ether 02:50:51:00:00:02
        ifconfig $netcard0 inet 10.44.0.28 netmask 255.255.255.0 up     
        netcard0_ip_OK=1	
    else
        netcard0_ip_OK=1	
    fi
	
    eth_if=$(ifconfig $netcard1 | grep "inet " | awk '{print $2}')   
    if [ "$eth_if" != "$netcard1_ip" ]; then
        #ifconfig $netcard1 down
        #ifconfig $netcard1 ether 02:50:51:00:00:0B
        ifconfig $netcard1 inet 10.43.0.28 netmask 255.255.255.0 up	
        ifconfig $netcard1  inet6 fe80::51:52ff:fe00:b -alias
        netcard1_ip_OK=1
     else
        netcard1_ip_OK=1
    fi 
    eth_if=$(ifconfig $base_vlan | grep "inet " | awk '{print $2}')
    if [ -z $eth_if ]; then
        vlan_cfg $netcard1 54 5
        vlan_cfg $netcard1 55 4
        vlan_cfg $netcard1 56 6
        vlan_cfg $netcard1 57 0
        vlan_cfg $netcard1 61 7
        vlan_cfg $netcard1 62 6
        vlan_cfg $netcard1 65 5
        vlan_cfg $netcard1 69 4
        vlan_cfg $netcard1 71 0
        vlan_cfg $netcard1 72 0
        #==enable arp for diag vlan69
        ifconfig vlan69 arp
        #===static arp
        #----1. Tbox
        arp -s  192.168.57.1 02:51:52:00:00:01
        arp -s  192.168.61.1 02:51:52:00:00:01
        arp -s  192.168.62.1 02:51:52:00:00:01
        arp -s  192.168.71.1 02:51:52:00:00:01
        arp -s  192.168.72.1 02:51:52:00:00:01
        #---2. ICC android
        arp -s  192.168.54.31 02:51:52:00:00:1F
        arp -s  192.168.55.31 02:51:52:00:00:1F
        arp -s  192.168.56.31 02:51:52:00:00:1F
        arp -s  192.168.61.31 02:51:52:00:00:1F
        arp -s  192.168.62.31 02:51:52:00:00:1F
        arp -s  192.168.69.31 02:51:52:00:00:1F
        #---3. ICC qnx
        arp -s  192.168.54.32 02:51:52:00:00:20
        arp -s  192.168.55.32 02:51:52:00:00:20
        arp -s  192.168.56.32 02:51:52:00:00:20
        arp -s  192.168.61.32 02:51:52:00:00:20
        arp -s  192.168.62.32 02:51:52:00:00:20
        arp -s  192.168.69.32 02:51:52:00:00:20
        #---4. DVR
        arp -s  192.168.65.39 02:51:52:00:00:27
        #---5. internal mcu
        arp -s  10.43.0.147 02:50:51:00:00:01
        
        netcard1_vlan_OK=1
    else
        netcard1_vlan_OK=1
    fi  
    echo "netcard0_ip_OK=$netcard0_ip_OK , netcard1_ip_OK =$netcard1_ip_OK ,netcard1_vlan_OK=$netcard1_vlan_OK"
    if [ "$netcard0_ip_OK" -eq 1 ] && [ "$netcard1_ip_OK" -eq 1 ] && [ "$netcard1_vlan_OK" -eq 1 ]; then
         echo "config successfully!">/tmp/network_ready
         break
    else
        echo "config failed ,retry!">/tmp/network_ready
        sleep 1
        let count-=1
    fi
done

##===set synack retran times to 6
sysctl -w net.inet.tcp.syncache.rexmtlimit=6

##===set default ttl to 1, vlan72 need to set to 64 by pfctl====
sysctl -w net.inet.ip.ttl=1

##==keepalive 
sysctl -w net.inet.tcp.keepcnt=9 

##==disable fragment
sysctl -w net.inet.ip.maxfrags=0
sysctl -w net.inet.ip.maxfragpackets=0
sysctl -w net.inet.ip.maxfragsperpacket=0

##==disable the icmp unreach show when the sockets are for asw applications
sysctl -w net.inet.icmp.icmplim_output=0

##==add shadow mode route
route add -net 10.4.0.0/24  192.168.57.1
##==add tbox as default route
route add default 192.168.72.1

exit 0

