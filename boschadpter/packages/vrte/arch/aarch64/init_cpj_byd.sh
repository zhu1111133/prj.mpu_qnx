#!/bin/ksh
board_id_file="/sys/class/boardinfo/adc_boardid"
default_board_id="unknown"

ota_mode_sign_file="/ota/ota_mode_signature.txt"
default_ota_mode_sign="0000"

asw_start_script="/asw/target_dir/start.sh"
asw_start_log="/asw/target_dir/start.log"

vrte_start_script="/opt/vrte/etc/startup.sh"
vrte_start_log="/opt/vrte/etc/start.log"

#assign default values
board_id="$default_board_id"
ota_mode_sign="$default_ota_mode_sign"

# Get the board_id
if [ -r "$board_id_file" ]; then
    tmp=$(tr -d ' \n' < "$board_id_file")
    if [ -n "$tmp" ]; then
        board_id="$tmp"
    fi
fi
echo "board_id: $board_id"

# Get the ota_mode_sign
if [ -r "$ota_mode_sign_file" ]; then
    tmp=$(tr -d ' \n' < "$ota_mode_sign_file")
    if [ -n "$tmp" ]; then
        ota_mode_sign="$tmp"
    fi
fi
echo "ota_mode_sign: $ota_mode_sign"

# Decide the system mode
if [ "$ota_mode_sign" = "ABFC" ]; then
    echo "FOTA SOFTWARE MODE, skipping ASW"
    # Acknowledge OTA_MODE
    if ! echo "FDE8" > "$ota_mode_sign_file" 2>/dev/null; then
        echo "Warning: cannot write to $ota_mode_sign_file"
    fi
else
    echo "DEFAULT SOFTWARE MODE"

    # reset to default mode   
    if ! echo "$default_ota_mode_sign" > "$ota_mode_sign_file" 2>/dev/null; then
        echo "Warning: cannot write to $ota_mode_sign_file"
    fi

    # start ASW
    if [ -x "$asw_start_script" ]; then
		echo "ASW: startup found, executing..."
        nohup "$asw_start_script" -3 >/dev/null 2>&1 &
    else
        echo "ASW startup not found: $asw_start_script"
    fi
fi

SOMEIP_IF="dwceqos0"
SOMEIP_CLIENT_IP="192.168.195.3"
SOMEIP_SERVER_IP="192.168.195.2"
SOMEIP_SERVER_MAC="00:80:0F:11:70:00"
SOMEIP_NETMASK="255.255.255.0"

ensure_someip_alias_ip()
{
	if ifconfig "$SOMEIP_IF" | grep -q "$SOMEIP_CLIENT_IP"; then
		echo "SOME/IP: alias IP $SOMEIP_CLIENT_IP already exists on $SOMEIP_IF"
	else
		echo "SOME/IP: adding alias IP $SOMEIP_CLIENT_IP/24 on $SOMEIP_IF, server IP $SOMEIP_SERVER_IP"
		ifconfig "$SOMEIP_IF" alias "$SOMEIP_CLIENT_IP" netmask "$SOMEIP_NETMASK"
	fi
}

ensure_someip_server_mac()
{
	if arp -an | grep -E "\($SOMEIP_SERVER_IP\).*${SOMEIP_SERVER_MAC}" >/dev/null 2>&1; then
		echo "SOME/IP: static ARP $SOMEIP_SERVER_IP -> $SOMEIP_SERVER_MAC already exists"
	else
		echo "SOME/IP: adding static ARP $SOMEIP_SERVER_IP -> $SOMEIP_SERVER_MAC"
		arp -d "$SOMEIP_SERVER_IP" >/dev/null 2>&1
		arp -s "$SOMEIP_SERVER_IP" "$SOMEIP_SERVER_MAC"
	fi
}

ensure_someip_alias_ip
ensure_someip_server_mac

echo "BSW: App initialization"

# Temporary remount to rw : to be fixed
mount -o remount,rw /opt/ /opt/

# Key inject APP
if [ -x /opt/app/secmanager/bin/keyinject_app ]; then
 	echo "KEYINJECT_APP: Found and executable, starting..."
 	nohup /opt/app/secmanager/bin/keyinject_app > /dev/slog2/stdout 2>&1 &
else
 	echo "KEYINJECT_APP: Not found or not executable, skipping."
fi

if [ -x "$vrte_start_script" ]; then
	echo "VRTE startup found, executing..."
	nohup "$vrte_start_script" -3 > "$vrte_start_log" 2>&1 &
else
	echo "VRTE start not found: $vrte_start_script"
fi
