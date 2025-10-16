#!/bin/ksh

timesync_sample="/userdata/target_test_scripts/timesync/timesync_sample"

# Run timesync sample
if [ -f "$timesync_sample" ]; then
	chmod 755 "$timesync_sample"
	export LOGLEVEL=15
	echo "Start timesync sample"
	"$timesync_sample" > /userdata/target_test_scripts/timesync/timesync.log &
else
	echo "Error: Failed to start timesync sample!"
fi
