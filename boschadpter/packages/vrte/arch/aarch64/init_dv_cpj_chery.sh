gpio_debug -g 456 0 1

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

if [ -f /opt/vrte/etc/startup.sh ]; then
	echo "VRTE: startup found, executing..."
	/opt/vrte/etc/startup.sh
else
	echo "VRTE: startup not found"
fi

# Camera DV Test SW 

board_id=$(cat /sys/class/boardinfo/adc_boardid | tr -d ' \n')


case "$board_id" in
    0x02890A28|0x48890AA8)
		sleep 1
		echo "start camera_dv_test"
		chmod -R +x /opt/camera_dv_test/
		/opt/camera_dv_test/camera_test.sh &
		sleep 1

		i2ctransfer -y -f 2 w3@0x42 0x00 0x10 0x21
		sleep 1
		i2ctransfer -y -f 2 w3@0x42 0x00 0x02 0x03

		i2ctransfer -y -f 2 w3@0x42 0x00 0x02 0x43


		i2ctransfer -y -f 2 w3@0x40 0x00 0x10 0x21
		sleep 1
		i2ctransfer -y -f 2 w3@0x40 0x00 0x02 0x03

		i2ctransfer -y -f 2 w3@0x40 0x00 0x02 0x43


		unset ENV
		sleep 1
		/system/sbin/pfctl -d
        ;;
esac
		