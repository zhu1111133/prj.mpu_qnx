#!/bin/bash

echo "/etc/init.d/pre_shudown.sh"

sync

# shut leds process
slay leds

sync

# stop process managed by slm
arr=($(slmctl "active -v" | sort -k 5 -n | awk '{ print $1 }'))
id=${#arr[@]}

while [ $id -gt 0 ]
do
	((id-=1))
	#echo ${arr[$id]}
	if [ "${arr[$id]}" = "eth" ]; then
		continue
	fi

	pid=$(slmctl "active -v" | grep ${arr[$id]} | awk '{ print $5 }')

	slmctl "stop ${arr[$id]}"

	if [ "$pid" == "" ]; then
		continue
	fi

	ps | grep $pid > /dev/null
	if [ $? -eq 0 ];then
		kill -9 $pid
	fi
done

sync

umount /shadowdata
umount /userdata
umount /ota
umount /map
umount /log
umount /asw
umount /opt
umount /parameter
umount /firmware
umount /persist
umount /calib
umount /hpa
umount /backup
umount /usr/hobot/
umount /certificate
# umount /system # libshutdown.a/libhb_shutdown.so in this partition
