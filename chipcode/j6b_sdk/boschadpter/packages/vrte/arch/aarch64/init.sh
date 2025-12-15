#!/bin/sh
echo "BSW: App initialization"

# Temporary remount to rw : to be fixed
mount -o remount,rw /opt/ /opt/

record_timestamp vrte

#if [ -f /opt/vrte/etc/startup.sh ]; then
#	echo "VRTE: startup found, executing..."
#	/opt/vrte/etc/startup.sh
#else
#    echo "VRTE: startup not found"
#fi
