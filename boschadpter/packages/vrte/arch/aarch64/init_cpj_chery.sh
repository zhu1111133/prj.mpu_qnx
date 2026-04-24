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

# VLAN list
vlans="
69 192.168.69.11 4
62 192.168.62.11 4
"

echo "$vlans" | while read vlanid ip pcp; do
  [ -z "$vlanid" ] && continue

  iface="vlan${vlanid}"

  echo "Configuring $iface (VLAN $vlanid, IP $ip, PCP $pcp)..."
  ifconfig $iface create
  ifconfig $iface vlan $vlanid vlandev dwceqos0
  ifconfig $iface vlanpcp $pcp
  ifconfig $iface $ip/24 up
done

arp -s 192.168.62.31 02:51:52:00:00:1F
arp -s 192.168.62.32 02:51:52:00:00:20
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
