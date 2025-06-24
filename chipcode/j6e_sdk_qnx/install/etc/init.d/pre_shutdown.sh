#!/bin/ksh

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

killall hsm_log 2>/dev/null

killall -s SIGKILL -f hrut_remoteproc_log

killall -s SIGKILL -f tee-supplicant-emu-rpmb

