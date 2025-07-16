#!/bin/bash

###--zeekr proj--------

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

vlan_cfg_param1()
{
    netcard=$1
    id=$2
    pcpprio=$3
    ##1. Create vlan interface with parent emac0
    ifconfig vlan$id create
    if_up -p vlan$id
    ifconfig vlan$id vlan $id vlandev $netcard
    ifconfig vlan$id vlanpcp $pcpprio
    ifconfig vlan$id 198.18.36.3/16 up
}

vlan_cfg()
{
    netcard=$1
    id=$2
    pcpprio=$3
    ipaddr=$4
    macaddr=$5
    echo "===Jarvis:netcard=$netcard,ipaddr=$ipaddr,macaddr=$macaddr,vlanid=$id,pcpprio=$pcpprio ==="
    ##1. Create vlan interface with parent emac0
    ifconfig vlan$id create
    if_up -p vlan$id
    ifconfig vlan$id vlan $id vlandev $netcard
    ifconfig vlan$id vlanpcp $pcpprio
    ifconfig vlan$id  ${ipaddr}/16 up
    if [ -n "$5" ]; then
        ifconfig vlan$id ether $macaddr
    fi
}
 


value=$(cat /sys/class/boardinfo/adc_boardid)
echo "board id is: $value"
if [ "$value" == "0x52" ] || [ "$value" == "0x55" ]; then
    netcard0="eth0"
    netcard1="eth1"
    netcard1_ip="198.18.36.1"
    netcard0_ip="10.44.0.28"
    base_vlan="vlan2"
    netcard0_ip_OK=0
    netcard1_ip_OK=0
    netcard0_vlan_OK=0
    count=5
    while [ $count -gt 0 ]
    do  
    #==========1.config mac0    
        #eth_if=$(ifconfig $netcard0 | grep "inet " | awk '{print $2}')
        #if [ "$eth_if"  != "$netcard1_ip" ]; then
        echo "<debug> time : $count. $netcard0"
		#====1. config mac0
        ifconfig $netcard0 down
        ifconfig $netcard0 ether 02:50:51:00:00:02                    
        ifconfig $netcard0 inet 10.44.0.28 netmask 255.255.255.0 up 
  
        netcard0_ip_OK=1    
 
        #====2. config mac1    
  
        ifconfig $netcard1 down                   
        ifconfig $netcard1 ether 02:00:00:00:14:01  
        ifconfig $netcard1 up 

        ifconfig $netcard1 inet 192.168.0.28 netmask 255.255.255.0 up 
        ifconfig $netcard1 alias 10.43.0.28 netmask 255.255.255.0 up
		ifconfig $netcard1 alias 198.18.36.1 netmask 255.255.0.0 up
		
		netcard1_ip_OK=1 

        
        echo "netcard0_ip_OK=$netcard0_ip_OK , netcard1_ip_OK =$netcard1_ip_OK"
        if [ "$netcard0_ip_OK" -eq 1 ] && [ "$netcard1_ip_OK" -eq 1 ] ; then
             echo "config Network successfully!">/tmp/network_ready
             break
        else
            echo "config Network failed ,retry!">/tmp/network_ready
            sleep 1
            let count-=1
        fi
    done
else
    netcard0="eth0"
    netcard1="eth1"
    netcard0_ip="198.18.36.1"
    base_vlan="vlan2"
    netcard0_ip_OK=0
    netcard1_ip_OK=0
    netcard0_vlan_OK=0
    count=5
    while [ $count -gt 0 ]
    do  
    #==========1.config mac1 --switch    
        echo "<debug> time : $count. $netcard1"
        ifconfig $netcard1 down
        ifconfig $netcard1 ether 02:50:51:00:00:02
        #---1.1 config mac1        
        ifconfig $netcard1 inet 10.43.0.28 netmask 255.255.255.0 up 
 
        netcard1_ip_OK=1    
        
        #====2. config mac0    

        ifconfig $netcard0 down       
        ifconfig $netcard0 ether 02:00:00:00:14:01
        ifconfig $netcard0 up 
		ifconfig $netcard0 inet 192.168.0.28 netmask 255.255.255.0 up 
        ifconfig $netcard0 alias 10.44.0.28 netmask 255.255.255.0 up
		ifconfig $netcard0 alias 198.18.36.1 netmask 255.255.0.0 up
        netcard0_ip_OK=1
        

        echo "netcard0_ip_OK=$netcard0_ip_OK , netcard1_ip_OK =$netcard1_ip_OK"
        if [ "$netcard0_ip_OK" -eq 1 ] && [ "$netcard1_ip_OK" -eq 1 ]; then
             echo "config Network successfully!">/tmp/network_ready
             break
        else
            echo "config Network failed ,retry!">/tmp/network_ready
            sleep 1
            let count-=1
        fi
    done     
fi

## static arp
  ##---internal
  arp -s 10.43.0.147  02:50:51:00:00:01
  arp -s 10.43.0.148  02:50:51:00:00:03
  ##---external
  

##==disable the icmp unreach show when the sockets are for asw applications
sysctl -w net.inet.icmp.icmplim_output=0

##==set port range and port reserved
sysctl net.inet.ip.portrange.first=52000 
sysctl net.inet.ip.portrange.last=60999
sysctl net.inet.ip.portrange.hifirst=52000
sysctl net.inet.ip.portrange.hilast=60999
sysctl net.inet.ip.portrange.reservedlow=58500
sysctl net.inet.ip.portrange.reservedhigh=58500

##===sync retry counter
sysctl -w net.inet.tcp.syncache.rexmtlimit=5

##==keepalive parameters setting
sysctl -w net.inet.tcp.keepidle=120000
sysctl -w net.inet.tcp.keepintvl=15000
sysctl -w net.inet.tcp.keepcnt=5

##===arp parameter setting
sysctl -w net.link.ether.inet.max_age=1800
sysctl -w net.link.ether.inet.maxhold=30

exit 0

