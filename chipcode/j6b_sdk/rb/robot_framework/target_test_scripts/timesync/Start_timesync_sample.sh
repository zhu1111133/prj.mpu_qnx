#!/bin/ksh

timesync_sample="/asw/sample/S83_Sample/S83E10_Timesync/timesync_sample/bin/timesync_sample"

# Run timesync sample
if [ -f "$timesync_sample" ]; then
	echo "Start timesync sample"
	"$timesync_sample" > /userdata/target_test_scripts/timesync/timesync.log &
else
	echo "Error: Failed to start timesync sample!"
fi
