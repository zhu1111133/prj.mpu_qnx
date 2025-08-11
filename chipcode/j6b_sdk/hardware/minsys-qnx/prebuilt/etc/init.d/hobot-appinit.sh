#!/bin/ksh

record_timestamp app

if [ -f /userdata/init.sh ]; then
	grep -wq debug /etc/version && /userdata/init.sh &
fi

if [ -f /app/init.sh ]; then
	/app/init.sh
fi
