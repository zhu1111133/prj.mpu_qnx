#!/bin/ksh

#---for  cpj_byd proj---

board_mac_addrss=02:50:51:00:00:0B
debug_mac_addrss=02:50:51:00:00:02
board_ip_addrss=10.44.0.28
debug_ip_addrss=10.43.0.28
board_netmask=255.255.255.0
debug_netmask=255.255.255.0

# BYD SOMEIP/DOIP additions
someip_client_ip=192.168.195.9
someip_server_ip=192.168.195.2
someip_server_mac=00:80:0F:11:70:00

# Configure board-side Ethernet (dwceqos0)
ifconfig dwceqos0 down
ifconfig dwceqos0 ether $board_mac_addrss
ifconfig dwceqos0 $board_ip_addrss netmask $board_netmask

ifconfig dwceqos0 up
ifconfig dwceqos0 promisc

# Add BYD SOMEIP alias on board-side Ethernet
if ifconfig dwceqos0 | grep -q "$someip_client_ip"; then
    echo "SOMEIP alias $someip_client_ip already exists on dwceqos0"
else
    ifconfig dwceqos0 alias $someip_client_ip netmask $board_netmask
fi

# Configure debug-side Ethernet (dwceqos1) if available
DEBUG_ETH_NODE="/dev/io-sock/devs-dwceqos.so/dwceqos1"
if [ -e "$DEBUG_ETH_NODE" ]; then
    ifconfig dwceqos1 down
    ifconfig dwceqos1 ether $debug_mac_addrss
    ifconfig dwceqos1 $debug_ip_addrss netmask $debug_netmask
    ifconfig dwceqos1 up
    ifconfig dwceqos1 tso
else
    echo "dwceqos1 not found, skip debug interface config"
fi

# SOMEIP/DOIP static ARP mapping
arp -d "$someip_server_ip" >/dev/null 2>&1
arp -s "$someip_server_ip" "$someip_server_mac"

echo "config successfully!" > /tmp/network_ready

exit 0

