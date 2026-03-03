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
touch system/bin/trial.txt
if [ -f system/bin/trial.txt ]; then
    echo "VRTE: trial.txt was successfully created"
else
    echo "VRTE: ERROR - trial.txt was NOT created"
fi

mount -o remount,rw /opt/ /opt/

#if [ -f /opt/vrte/etc/startup.sh ]; then
#	echo "VRTE: startup found, executing..."
#	/opt/vrte/etc/startup.sh
#else
#	echo "VRTE: startup not found"
#fi
