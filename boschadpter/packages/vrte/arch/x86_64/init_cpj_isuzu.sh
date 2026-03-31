
#!/bin/ksh
echo "BSW: App initialization"

# Change PTP clock to system clock
echo 0 > /sys/devices/platform/soc/soc:globaltime/globaltime
 
# Temporary remount to rw : to be fixed
mount -o remount,rw /opt/ /opt/

START_FILE_FOLDER="/asw/target_dir"
START_FILE="$START_FILE_FOLDER/start.sh"
 
if [ -f "$START_FILE" ]; then
	echo "APP: start found, executing..."
	# -3 hidden feature of ESME to start all run groups without external input.
	# Necessary to run on read-only partitions.
	nohup "$START_FILE" -3 > "$START_FILE_FOLDER/start.log" 2>&1 &
else
    echo "APP: start not found"
fi

# VRTE not used currently. 
#if [ -f /opt/vrte/etc/startup.sh ]; then
#	echo "VRTE: startup found, executing..."
#	/opt/vrte/etc/startup.sh
#else
#    echo "VRTE: startup not found"
#fi
