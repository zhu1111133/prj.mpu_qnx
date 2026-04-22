#!/bin/sh
echo "ASW: App initialization"

if [ -f /asw/target_dir/start.sh ]; then
	echo "APP: startup found, executing..."
	# -3 hidden feature of ESME to start all run groups without external input.
	# Necessary to run on read-only partitions.
	nohup /asw/target_dir/start.sh -3 > /asw/target_dir/start.log 2>&1 &
else
	echo "APP: start not found"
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
pfctl -d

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

if [ -f /opt/vrte/etc/startup.sh ]; then
	echo "VRTE: startup found, executing..."
	/opt/vrte/etc/startup.sh
else
	echo "VRTE: startup not found"
fi
