#!/bin/ksh

export PATH=/proc/boot:/bin:/usr/bin:/sbin:/usr/sbin:/usr/local/bin:/system/bin:/system/sbin:/system/usr/bin:/system/usr/sbin:/app/bin

echo "/etc/init.d/secure_pre_shutdown.sh"

for line in $(ps -ef | grep hb_st_server | awk '{print $2}')
do
	kill -9 $line 2>/dev/null
done

for line in $(ps -ef | grep tee-supplicant | awk '{print $2}')
do
	kill -9 $line 2>/dev/null
done
