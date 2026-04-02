#!/bin/ksh

record_timestamp app

if [ -f /userdata/init.sh ]; then
	grep -wq debug /etc/version && /userdata/init.sh &
fi

# BSP trigger BSW script
if [ -f /asw/target_dir/start.sh ]; then
	/asw/target_dir/start.sh > /asw/target_dir/start.log 2>&1
fi
