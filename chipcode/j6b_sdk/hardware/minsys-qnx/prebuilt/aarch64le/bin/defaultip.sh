#!/bin/ksh

echo "Starting IP config ..."

board_id=$(cat /sys/class/boardinfo/adc_boardid | tr -d ' \n')
## Checking only byte3 of board_id to determine if it's customer or platform project, as byte3 is 0x02 for platform.
board_id_byte3=$(((16#${board_id#0x} >> 24) & 0xFF))

echo "Detected board_id = $board_id"

## Add customer interface
if [ -f /opt/eth/defaultip.sh ] && [ "$board_id_byte3" -ne 2 ]; then
	echo "Customer specific defaultip"
	/opt/eth/defaultip.sh
else

	## PF default configuration

	echo "Platform specific defaultip"
	board_mac_addrss=02:50:51:00:00:0B
	debug_mac_addrss=02:50:51:00:00:02
	board_ip_addrss=10.44.0.28
	debug_ip_addrss=10.43.0.28
	board_netmask=255.255.255.0
	debug_netmask=255.255.255.0

	ifconfig dwceqos0 down
	if [ -f /opt/eth/mac_addr_dwceqos0 ];then
		MAC_0=`cat /opt/eth/mac_addr_dwceqos0`
		ifconfig dwceqos0 ether $MAC_0
	else
		ifconfig dwceqos0 ether $board_mac_addrss
	fi

	if [ -f /opt/eth/ip_mask_dwceqos0 ];then
		MASK_0=`cat /opt/eth/ip_mask_dwceqos0`
	else
		MASK_0=$board_netmask
	fi

	if [ -f /opt/eth/ip_dwceqos0 ];then
		IP_0=`cat /opt/eth/ip_dwceqos0`
		ifconfig dwceqos0 $IP_0 netmask $MASK_0
	else
		ifconfig dwceqos0 $board_ip_addrss netmask $board_netmask
	fi

	if [ -f /opt/eth/vlan0 ];then
		while IFS=',' read -r IP VLANID PCP MASK MAC || [ -n "$IP" ]
		do
		#ignore # line
		case "$IP" in ""|\#*) continue ;; esac

		#delete CR
		IP=$(echo "$IP" | tr -d '\r')
		VLANID=$(echo "$VLANID" | tr -d '\r')
		PCP=$(echo "$PCP" | tr -d '\r')
		MASK=$(echo "$MASK" | tr -d '\r')
		MAC=$(echo "$MAC" | tr -d '\r')

		echo "IP=$IP VLANID=$VLANID PCP=$PCP MASK=$MASK MAC=$MAC"

		ifconfig vlan$VLANID create
		ifconfig vlan$VLANID vlan $VLANID vlandev dwceqos0
		ifconfig vlan$VLANID ether $MAC
		ifconfig vlan$VLANID vlanpcp $PCP
		ifconfig vlan$VLANID $IP netmask $MASK up
		done < /opt/eth/vlan0
	else
		echo "No vlan0"
	fi

	ifconfig dwceqos0 up
	# ifconfig dwceqos0 tso
	ifconfig dwceqos0 promisc

	DEBUG_ETH_NODE="/dev/io-sock/devs-dwceqos.so/dwceqos1"

	if [ -e "$DEBUG_ETH_NODE" ]; then
		ifconfig dwceqos1 down
		if [ -f /opt/eth/mac_addr_dwceqos1 ];then
			MAC_1=`cat /opt/eth/mac_addr_dwceqos1`
			ifconfig dwceqos1 ether $MAC_1
		else
			ifconfig dwceqos1 ether $debug_mac_addrss
		fi
		
		if [ -f /opt/eth/ip_mask_dwceqos1 ];then
			MASK_1=`cat /opt/eth/ip_mask_dwceqos1`
		else
			MASK_1=$debug_netmask
		fi
		
		if [ -f /opt/eth/ip_dwceqos1 ];then
			IP_1=`cat /opt/eth/ip_dwceqos1`
			ifconfig dwceqos1 $IP_1 netmask $MASK_1
		else
			ifconfig dwceqos1 $debug_ip_addrss netmask $debug_netmask
		fi

		if [ -f /opt/eth/vlan1 ];then
			while IFS=',' read -r IP VLANID PCP MASK MAC || [ -n "$IP" ]
			do
				#ignore # line
				case "$IP" in ""|\#*) continue ;; esac

				#delete CR
				IP=$(echo "$IP" | tr -d '\r')
				VLANID=$(echo "$VLANID" | tr -d '\r')
				PCP=$(echo "$PCP" | tr -d '\r')
				MASK=$(echo "$MASK" | tr -d '\r')
				MAC=$(echo "$MAC" | tr -d '\r')

				echo "IP=$IP VLANID=$VLANID PCP=$PCP MASK=$MASK MAC=$MAC"

				ifconfig vlan$VLANID create
				ifconfig vlan$VLANID vlan $VLANID vlandev dwceqos1
				ifconfig vlan$VLANID ether $MAC
				ifconfig vlan$VLANID vlanpcp $PCP
				ifconfig vlan$VLANID $IP netmask $MASK up
			done < /opt/eth/vlan1
		else
			echo "No vlan1"
		fi

		ifconfig dwceqos1 up
		ifconfig dwceqos1 tso
	fi

fi

exit 0
