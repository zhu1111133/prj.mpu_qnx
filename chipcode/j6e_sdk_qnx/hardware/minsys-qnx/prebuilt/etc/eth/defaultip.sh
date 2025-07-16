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
        ifconfig $netcard0 down
        ifconfig $netcard0 ether 02:50:51:00:00:02            
        #---1.1 config mac1        
        ifconfig $netcard0 inet 10.44.0.28 netmask 255.255.255.0 up 
        #---1.2 config vlan     
        vlan_cfg $netcard0 99 4 198.99.36.3 02:00:00:00:14:03
            
        netcard0_ip_OK=1    
        #else
        #    netcard1_ip_OK=1    
        #fi
        #---1.3 set mac1 promisc mode 
        ifconfig $netcard0 promisc
        #====2. config mac1    
        #eth_if=$(ifconfig $netcard1 | grep "inet " | awk '{print $2}')   
       # if echo "$eth_if"|grep -wq "$netcard1_ip"; then
        #---2.1 config mac0 
        ifconfig $netcard1 down                   
        ifconfig $netcard1 ether 02:00:00:00:14:01  
        ifconfig $netcard1 up 
        #ifconfig $netcard1 inet 198.18.36.1 netmask 255.255.0.0 up 
        #ifconfig $netcard1 alias 10.43.0.28 netmask 255.255.255.0 up

        ##--add bridge
        ifconfig bridge0 create
        ifconfig bridge0 inet 198.18.36.3/16
        ifconfig bridge0 ether 02:00:00:00:14:03
        ifconfig bridge0 up
        ifconfig bridge0 addm $netcard1 up
        
        route add default 198.18.32.17

        ##--add vlan6
        vlan_cfg $netcard1 6  7 198.18.36.1  
        
        eth_if=$(ifconfig $base_vlan | grep "inet " | awk '{print $2}')
        if [ -z $eth_if ]; then
        #---2.2. vlan config
            vlan_cfg bridge0 2  0 198.18.36.3  
            vlan_cfg bridge0 11 1 198.18.36.3      
                    
            netcard1_vlan_OK=1
        else
            netcard1_vlan_OK=1
        fi 
		
        ifconfig $netcard1 inet 198.18.36.1 netmask 255.255.0.0 up 
        ifconfig $netcard1 alias 10.43.0.28 netmask 255.255.255.0 up
		netcard1_ip_OK=1 
        #===4.add route config:delete  198.18.0.0/16 route of eth1,add route for bridge0
        ## route delete 198.18.0.0/16
        #---4.1 add untag route 
        route add 198.18.32.1 -iface $netcard1

        #===4.2.for the same ip,use route（dest ip) to choose the different interface( vlan interface)
        
        #--for 198.18.36.1 vlan6
        route add 198.18.255.255 -iface vlan6
        #--for 198.18.0.0/16 route is bridge0
        ##route add 198.18.0.0/16 -iface vlan11
        #--for 198.18.36.3 vlan 2
        #route add 198.18.32.17 -iface vlan2
       # route add 198.18.34.15 -iface  bridge0
        #route add 198.18.32.17 -iface  bridge0
        route add 198.18.0.0/16 -iface bridge0
       
        #====5. set netcard promisc mode
        ifconfig $netcard1 promisc
        
        echo "netcard0_ip_OK=$netcard0_ip_OK , netcard1_ip_OK =$netcard1_ip_OK ,netcard1_vlan_OK=$netcard1_vlan_OK"
        if [ "$netcard0_ip_OK" -eq 1 ] && [ "$netcard1_ip_OK" -eq 1 ] && [ "$netcard1_vlan_OK" -eq 1 ]; then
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
        #---1.2 config vlan     
        vlan_cfg $netcard1 99 4 198.99.36.3 02:00:00:00:14:03
        
        netcard1_ip_OK=1    
 
        #---1.3 set mac1 promisc mode 
        ifconfig $netcard1 promisc
        
        #====2. config mac0    
        #eth_if=$(ifconfig $netcard0 | grep "inet " | awk '{print $2}')   
        #if echo "$eth_if"|grep -wq "$netcard0_ip"; then
        #---2.1 config mac0 
        ifconfig $netcard0 down       
        ifconfig $netcard0 ether 02:00:00:00:14:01
        ifconfig $netcard0 up 
        netcard0_ip_OK=1
        
        ##--add bridge
        ifconfig bridge0 create
        ifconfig bridge0 inet 198.18.36.3/16
        ifconfig bridge0 ether 02:00:00:00:14:03
        ifconfig bridge0 up
        ifconfig bridge0 addm $netcard0 up
        ## add route for cloud communication
        route add default 198.18.32.17

        ##--add vlan6
        vlan_cfg $netcard0 6  7 198.18.36.1  

        eth_if=$(ifconfig $base_vlan | grep "inet " | awk '{print $2}')
        if [ -z $eth_if ]; then
        #---2.2. vlan config
            vlan_cfg bridge0 2  0 198.18.36.3  
            vlan_cfg bridge0 11 1 198.18.36.3      
                    
            netcard0_vlan_OK=1
        else
            netcard0_vlan_OK=1
        fi 
        ifconfig $netcard0 inet 198.18.36.1 netmask 255.255.0.0 up 
        ifconfig $netcard0 alias 10.44.0.28 netmask 255.255.255.0 up
        #===4.add route config:delete  198.18.0.0/16 route of eth1,add route for bridge0
        ## route delete 198.18.0.0/16
        #---4.1 add untag route 
        route add 198.18.32.1 -iface $netcard0

        #===4.2.for the same ip,use route（dest ip) to choose the different interface( vlan interface)
        
        #--for 198.18.36.1 vlan6
        route add 198.18.255.255 -iface vlan6
        #--for 198.18.0.0/16 route is bridge0
        ##route add 198.18.0.0/16 -iface vlan11
        #--for 198.18.36.3 vlan 2
        #route add 198.18.32.17 -iface vlan2
        #route add 198.18.34.15 -iface  bridge0
        #route add 198.18.32.17 -iface  bridge0
        route add 198.18.0.0/16 -iface bridge0


        #====5. set netcard promisc mode
        ifconfig $netcard0 promisc
        
        echo "netcard0_ip_OK=$netcard0_ip_OK , netcard1_ip_OK =$netcard1_ip_OK ,netcard0_vlan_OK=$netcard0_vlan_OK"
        if [ "$netcard0_ip_OK" -eq 1 ] && [ "$netcard1_ip_OK" -eq 1 ] && [ "$netcard0_vlan_OK" -eq 1 ]; then
             echo "config Network successfully at $(date +%s.%3N) !">/tmp/network_ready
             break
        else
            echo "config Network failed ,retry at $(date +%s.%3N) !">/tmp/network_ready
            sleep 1
            let count-=1
        fi
    done     
fi
##/data/ping_uptime.sh  -ip "198.18.0.66" &
## static arp
  ##---internal
  arp -s 10.43.0.147  02:50:51:00:00:01
  arp -s 10.43.0.148  02:50:51:00:00:03
  ##---external
  ##--cdm
  arp -s 198.18.32.1 02:00:00:00:10:01
  ##--dhu
  arp -s 198.18.34.15 02:00:00:00:12:15
  ##--dhu android
  arp -s 198.99.34.15 02:00:00:00:12:15
  ##--tcam
  arp -s 198.18.32.17 02:00:00:00:10:11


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

