#!/bin/ksh

largefile="/ota/largefile"

# Run fio test
if [ -f "$largefile" ]; then
	echo "Start fio test"
	chmod 755 /userdata/target_test_scripts/io/fio
	/userdata/target_test_scripts/io/fio -filename=/ota/largefile -iodepth 1 -thread -rw=randwrite -ioengine=psync -bs=1024k -size=0.5G -numjobs=1 -runtime=5 -group_reporting -name=random_write_4k > /userdata/target_test_scripts/io/Random_Write_fio.log &
else
	echo "Error: Failed to start fio test!"
fi
