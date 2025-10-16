#!/bin/ksh

largefile="/ota/largefile"

# Run fio test
if [ -f "$largefile" ]; then
	echo "Start fio test"
	chmod 755 /userdata/target_test_scripts/io/fio
	/userdata/target_test_scripts/io/fio -filename=/ota/largefile -iodepth 1 -thread -rw=write -ioengine=psync -bs=1024k -size=10G -numjobs=1 -runtime=5 -group_reporting -name=seq_100write_1024k > /userdata/target_test_scripts/io/fio.log &
else
	echo "Error: Failed to start fio test!"
fi
