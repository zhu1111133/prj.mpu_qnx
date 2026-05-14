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

ifconfig dwceqos0 delete 10.44.0.28
ifconfig dwceqos0 0.0.0.0 netmask 255.255.255.0 up
ifconfig vlan2 create
if_up -p vlan2
ifconfig vlan2 vlan 2 vlandev dwceqos0
ifconfig vlan2 vlanpcp 5
ifconfig vlan2 172.16.2.60 netmask 255.255.255.0 up
pfctl -d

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
