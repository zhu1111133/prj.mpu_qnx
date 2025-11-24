#!/bin/bash

if [ -f /userdata/init.sh ]; then
	grep -wq debug /etc/version && bash -x /userdata/init.sh &
fi

if [ -f /app/init.sh ]; then
	bash -x /app/init.sh
fi

# Initialize and run DVR module
if [ -x /opt/app/dvr/bin/Exe_DVR_App ]; then
	echo "Starting DVR application..."
	/opt/app/dvr/bin/Exe_DVR_App &
else
	echo "DVR application not found or not executable"
fi
