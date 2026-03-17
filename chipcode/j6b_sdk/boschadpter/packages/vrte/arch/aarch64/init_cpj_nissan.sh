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

echo "BSW: App initialization"

# Temporary remount to rw : to be fixed
mount -o remount,rw /opt/ /opt/

if [ -f /opt/vrte/etc/startup.sh ]; then
	echo "VRTE: startup found, executing..."
	/opt/vrte/etc/startup.sh
else
	echo "VRTE: startup not found"
fi

# VLAN setup
board_name_file="/sys/class/boardinfo/board_name"
if [ ! -r "$board_name_file" ]; then
	echo "ERROR: cannot read $board_name_file" >&2
	exit 1
fi
board_name="$(cat "$board_name_file")"

if echo "$board_name" | grep -q "1B"; then
	# 1 box. Ex: PK2C
	vlanip="192.168.18.7"
	
elif echo "$board_name" | grep -q "2B"; then
	# 2 box. Ex: L42P
	vlanip="172.31.18.6"
else
	echo "ERROR: unsupported board_name: $board_name" >&2
	exit 1
fi
vlanid="180"
vlanpcp="3"
vlanmac="aa:bb:cc:dd:00:06"
ifname="vlan${vlanid}"
echo "Configuring $ifname (VLAN $vlanid, IP $vlanip, PCP $vlanpcp)..."
ifconfig $ifname create
ifconfig $ifname vlan $vlanid vlandev dwceqos0
ifconfig $ifname ether $vlanmac
ifconfig $ifname vlanpcp $vlanpcp
ifconfig $ifname $vlanip/24 up

ifconfig dwceqos0 up
ifconfig dwceqos0 promisc

pfctl -d
