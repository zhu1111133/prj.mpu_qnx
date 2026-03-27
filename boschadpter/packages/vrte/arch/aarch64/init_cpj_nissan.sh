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
	echo "INFO: PK2C support board_name: $board_name" >&2
	
else
	echo "ERROR: PK2C unsupported board_name: $board_name" >&2
	exit 1
fi

vlan_cfg()
{
    ifnetcard=$1
    vlanid=$2
	vlanip=$3
	vlanmac=$4
    vlanpcp=$5
	ifname="vlan${vlanid}"
    echo "Configuring $ifname (MAC $vlanmac, VLAN $vlanid, IP $vlanip, PCP $vlanpcp)..."
	ifconfig $ifname create
	ifconfig $ifname vlan $vlanid vlandev $ifnetcard
	ifconfig $ifname ether $vlanmac
	ifconfig $ifname vlanpcp $vlanpcp
	ifconfig $ifname $vlanip netmask 255.255.255.0 up
}

vlan_cfg dwceqos0 120 192.168.12.7 AA:BB:CC:DD:00:07 1
vlan_cfg dwceqos0 180 192.168.18.7 AA:BB:CC:DD:00:07 1
vlan_cfg dwceqos0 110 172.31.11.7  AA:BB:CC:DD:00:07 1
vlan_cfg dwceqos0 140 172.31.14.7  AA:BB:CC:DD:00:07 1

ifconfig dwceqos0 up
ifconfig dwceqos0 promisc

pfctl -d
