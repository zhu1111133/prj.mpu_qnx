#!/bin/sh
echo "BSW: App initialization"

# Temporary remount to rw : to be fixed
mount -o remount,rw /opt/ /opt/

if [ -f /ota/target_dir/start.sh ]; then
	echo "APP: start found, executing..."
	nohup /ota/target_dir/start.sh -1 > /ota/target_dir/start.log 2>&1 &
else
    echo "APP: start not found"
fi

if [ -f /opt/vrte/etc/startup.sh ]; then
	echo "VRTE: startup found, executing..."
	/opt/vrte/etc/startup.sh
else
    echo "VRTE: startup not found"
fi
