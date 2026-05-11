#!/bin/ksh

#################--------------- cpj_nissan  ---------------#################

####### Functions utilities
# Delay
arp_wait_for_if_ready() {
	local iface="$1"
	local sleep_interval=0.01
	local timeout=200
	local count=0

	while ! ifconfig "$iface" | grep -q "status: active"; do
		sleep "$sleep_interval"
		count=$((count + 1))
		if [ "$count" -ge "$timeout" ]; then
			echo "ERROR: $iface is not ready after $(awk "BEGIN{print $count * $sleep_interval}") seconds" >&2
			return 1
		fi
	done
	return 0
}

# Enable ARP on a specific interface if present
arp_enable() {
	iface="$1"

	if ifconfig "$iface" > /dev/null 2>&1; then
		# Ensure interface is up before enabling ARP
		if arp_wait_for_if_ready "$iface"; then
			if ! ifconfig "$iface" arp; then
				echo "[WARNING]ETH: Failed to enable ARP on $iface" >&2
			fi
		else
			echo "[WARNING]ETH: Interface $iface not ready" >&2
		fi
	else
		echo "[WARNING]ETH: Interface $iface not found" >&2
	fi
}

# Helper function to add static ARP entry
arp_s_entry() {
	local ip="$1"
	local mac="$2"
	local iface="$3"

	arp_enable "$iface"

	if ! arp -s "$ip" "$mac" > /dev/null 2>&1; then
		echo "[ERROR]ETH: failed to add ARP entry for $ip -> $mac" >&2
	fi
}

# Check MAC
is_valid_mac() {
    mac="$1"

    [ -z "$mac" ] && return 1

    mac=$(echo "$mac" | tr -d '\r')

    echo "$mac" | grep -E '^[0-9A-Fa-f]{2}(:[0-9A-Fa-f]{2}){5}$' >/dev/null 2>&1 || return 1

    # reject invalid special MAC
    [ "$mac" = "FF:FF:FF:FF:FF:FF" ] && return 1
    [ "$mac" = "00:00:00:00:00:00" ] && return 1

    return 0
}

####### ETH default config
board_mac_addrss=02:50:51:00:00:0B
debug_mac_addrss=02:50:51:00:00:02
board_ip_addrss=10.44.0.28
debug_ip_addrss=10.43.0.28
board_netmask=255.255.255.0
debug_netmask=255.255.255.0

####### ECU_ETH: dwceqos0 config
# PHY Setting
ifconfig dwceqos0 down
if [ -f /opt/eth/mac_addr_dwceqos0 ];then
    MAC_0="$(cat /opt/eth/mac_addr_dwceqos0)"
    ifconfig dwceqos0 ether "$MAC_0"
else
    ifconfig dwceqos0 ether "$board_mac_addrss"
fi

if [ -f /opt/eth/ip_mask_dwceqos0 ];then
    MASK_0="$(cat /opt/eth/ip_mask_dwceqos0)"
else
    MASK_0="$board_netmask"
fi

if [ -f /opt/eth/ip_dwceqos0 ];then
    IP_0="$(cat /opt/eth/ip_dwceqos0)"
    ifconfig dwceqos0 "$IP_0" netmask "$MASK_0"
else
    ifconfig dwceqos0 "$board_ip_addrss" netmask "$board_netmask"
fi

# VLAN Setting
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

        if ! is_valid_mac "$MAC"; then
            echo "IP=$IP VLANID=$VLANID PCP=$PCP MASK=$MASK"
        else
            echo "IP=$IP VLANID=$VLANID PCP=$PCP MASK=$MASK, MAC=$MAC"
        fi

        ifconfig "vlan$VLANID" create  2>/dev/null || true
        ifconfig "vlan$VLANID" vlan "$VLANID" vlandev dwceqos0
        if ! is_valid_mac "$MAC"; then
            ifconfig vlan$VLANID ether $MAC
        fi
        ifconfig "vlan$VLANID" vlanpcp "$PCP"
        ifconfig "vlan$VLANID" "$IP" netmask "$MASK" up

    done < /opt/eth/vlan0
else
    echo "[INFO]ETH: No vlan0"
fi

ifconfig dwceqos0 up
ifconfig dwceqos0 promisc

####### DEBUG_ETH:dwceqos1 config
DEBUG_ETH_NODE="/dev/io-sock/devs-dwceqos.so/dwceqos1"

if [ -e "$DEBUG_ETH_NODE" ]; then

    # PHY Setting
    ifconfig dwceqos1 down
    if [ -f /opt/eth/mac_addr_dwceqos1 ];then
        MAC_1="$(cat /opt/eth/mac_addr_dwceqos1)"
        ifconfig dwceqos1 ether "$MAC_1"
    else
        ifconfig dwceqos1 ether "$debug_mac_addrss"
    fi

    if [ -f /opt/eth/ip_mask_dwceqos1 ];then
        MASK_1="$(cat /opt/eth/ip_mask_dwceqos1)"
    else
        MASK_1="$debug_netmask"
    fi

    if [ -f /opt/eth/ip_dwceqos1 ];then
        IP_1="$(cat /opt/eth/ip_dwceqos1)"
        ifconfig dwceqos1 "$IP_1" netmask "$MASK_1"
    else
        ifconfig dwceqos1 "$debug_ip_addrss" netmask "$debug_netmask"
    fi

    # VLAN Setting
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

            if ! is_valid_mac "$MAC"; then
                echo "IP=$IP VLANID=$VLANID PCP=$PCP MASK=$MASK"
            else
                echo "IP=$IP VLANID=$VLANID PCP=$PCP MASK=$MASK, MAC=$MAC"
            fi

            ifconfig "vlan$VLANID" create  2>/dev/null || true
            ifconfig "vlan$VLANID" vlan "$VLANID" vlandev dwceqos1
            if ! is_valid_mac "$MAC"; then
                ifconfig vlan$VLANID ether $MAC
            fi
            ifconfig "vlan$VLANID" vlanpcp "$PCP"
            ifconfig "vlan$VLANID" "$IP" netmask "$MASK" up

        done < /opt/eth/vlan1
    else
        echo "[INFO]ETH: No vlan1"
    fi

    ifconfig dwceqos1 up
    ifconfig dwceqos1 tso
fi

####### ETH: ARP static setting
echo "[INFO]ETH: Setting up ARP static entries"
if [ -f /opt/eth/arps_enable ];then
    echo "[INFO]ETH: ARP enable"
    while IFS=',' read -r IP MAC IFACE || [ -n "$IP" ]
    do
        #ignore # line
        case "$IP" in ""|\#*) continue ;; esac

        #delete CR
        IP=$(echo "$IP" | tr -d '\r')
        MAC=$(echo "$MAC" | tr -d '\r')
        IFACE=$(echo "$IFACE" | tr -d '\r')

        arp_s_entry "$IP" "$MAC" "$IFACE"

    done < /opt/eth/arps_enable
else
    echo "[INFO]ETH: ARP disable"
fi
