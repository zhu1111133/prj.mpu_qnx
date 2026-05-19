#!/bin/ksh

record_timestamp app

if [ -f /userdata/init.sh ]; then
	grep -wq debug /etc/version && /userdata/init.sh &
fi

# BSP trigger BSW script
if [ -f /opt/etc/init.sh ]; then
	/opt/etc/init.sh
fi
