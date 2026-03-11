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

# Temporary remount to rw : to be fixed
mount -o remount,rw /opt/ /opt/
# if [ -x /opt/bin/keyinject_app ]; then
# 	echo "KEYINJECT_APP: Found and executable, starting..."
# 	nohup /opt/bin/keyinject_app > /dev/slog2/stdout 2>&1 &
# else
# 	echo "KEYINJECT_APP: Not found or not executable, skipping."
# fi

echo "BSW: App initialization"

# Change PTP clock to system clock
echo 0 > /sys/devices/platform/soc/soc:globaltime/globaltime

# Get the boardid
board_id=$(cat /sys/class/boardinfo/adc_boardid | tr -d ' \n')
echo "board id: $board_id"

case "$board_id" in
    0x7|0x17)
		echo "1-Box configuration, Enable vRTE"
		if [ -f /opt/vrte/etc/startup.sh ]; then
			echo "VRTE: startup found, auto executing ..."
			nohup /opt/vrte/etc/startup.sh > /opt/vrte/etc/start.log 2>&1 &
		else
			echo "VRTE: startup not found"
		fi
		;;
	*)
        echo "2-Box configuration, Do Not Enable vRTE"
		;;
esac
