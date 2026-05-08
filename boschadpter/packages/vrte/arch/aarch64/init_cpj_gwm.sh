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

ifconfig vlan2 create
if_up -p vlan2
ifconfig vlan2 vlan 2 vlandev dwceqos0
ifconfig vlan2 vlanpcp 5
ifconfig vlan2 172.16.2.60 netmask 255.255.255.0 up

# Enable PF with the minimal DoIP-broadcast redirect ruleset.
# This rewrites UDP dst=255.255.255.255:13400 (and 172.16.2.255:13400)
# to 172.16.2.60:13400 so the DoIP server (bound on vlan2) can answer
# Vehicle Identification Requests, replying with src=172.16.2.60.
DOIP_BCAST_CONF="/etc/pf_doip_bcast.conf"
if [ -f "$DOIP_BCAST_CONF" ]; then
	if /system/sbin/pfctl -f "$DOIP_BCAST_CONF" >/dev/null 2>&1; then
		/system/sbin/pfctl -e >/dev/null 2>&1
		echo "PF: loaded $DOIP_BCAST_CONF and enabled pfctl"
	else
		echo "PF: failed to load $DOIP_BCAST_CONF, disabling pfctl"
		/system/sbin/pfctl -d
	fi
else
	echo "PF: $DOIP_BCAST_CONF not found, disabling pfctl"
	/system/sbin/pfctl -d
fi

#echo "BSW: App initialization"

# Temporary remount to rw : to be fixed
mount -o remount,rw /opt/ /opt/

# Key inject APP
if [ -x /opt/app/secmanager/bin/keyinject_app ]; then
 	echo "KEYINJECT_APP: Found and executable, starting..."
 	nohup /opt/app/secmanager/bin/keyinject_app > /dev/slog2/stdout 2>&1 &
else
 	echo "KEYINJECT_APP: Not found or not executable, skipping."
fi

REBOOT_GAP_FILE="/ota/bsw/persist/reboot_gap"
if [ ! -f "$REBOOT_GAP_FILE" ]; then
	echo "0" > "$REBOOT_GAP_FILE"
	echo "REBOOT_GAP: created $REBOOT_GAP_FILE with 0"
fi
GAP_VAL=$(cat "$REBOOT_GAP_FILE")
if [ "$GAP_VAL" != "0" ]; then
	GAP_VAL=$((GAP_VAL + 1))
	echo "$GAP_VAL" > "$REBOOT_GAP_FILE"
	echo "REBOOT_GAP: incremented to $GAP_VAL"
fi

if [ "$GAP_VAL" -eq 2 ]; then
	echo "REBOOT_GAP: GAP_VAL=2, vlan2 down"
	ifconfig vlan2 destroy
fi

if [ -f /opt/vrte/etc/startup.sh ]; then
	echo "VRTE: startup found, executing..."
	/opt/vrte/etc/startup.sh
else
	echo "VRTE: startup not found"
fi
