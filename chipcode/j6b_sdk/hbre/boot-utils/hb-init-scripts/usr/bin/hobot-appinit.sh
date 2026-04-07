#!/bin/hbsh

if [ -f /userdata/init.sh ]; then
	grep -wq debug /etc/version && bash -x /userdata/init.sh &
fi

if [ -f /app/init.sh ]; then
	bash -x /app/init.sh
fi
