#!/bin/ksh

export PATH=/proc/boot:/bin:/usr/bin:/sbin:/usr/sbin:/usr/local/bin:/system/bin:/system/sbin:/system/usr/bin:/system/usr/sbin:/app/bin

echo "/etc/init.d/pre_shutdown.sh"
stl_service_tool -F 10 -o 2
sync

killall -s SIGKILL -f wdtkick
killall -s SIGKILL -f dumper

if [ -x /app/deinit.sh ];then
	/app/deinit.sh
fi

for line in $(ps -ef | grep hobot-log-start | awk '{print $2}')
do
	kill -9 $line 2>/dev/null
done

for line in $(ps -ef | grep hobot-log | awk '{print $2}')
do
	kill -9 $line 2>/dev/null
done

for line in $(ps -ef | grep hobot-qnx-log.sh | awk '{print $2}')
do
	kill -9 $line 2>/dev/null
done

for line in $(ps -ef | grep hsm_log | awk '{print $2}')
do
	kill -9 $line 2>/dev/null
done

for line in $(ps -ef | grep optee_log | awk '{print $2}')
do
	kill -9 $line 2>/dev/null
done

for line in $(ps -ef | grep hrut_remoteproc_log | awk '{print $2}')
do
	kill -9 $line 2>/dev/null
done

if [ "`cat /sys/class/remoteproc/remoteproc1/state`" == "running" ]; then
    echo stop > /sys/class/remoteproc/remoteproc1/state
fi
