#!/bin/ksh

export PATH=/proc/boot:/bin:/usr/bin:/sbin:/usr/sbin:/usr/local/bin:/system/bin:/system/sbin:/system/usr/bin:/system/usr/sbin:/app/bin

echo "/etc/init.d/pre_shutdown.sh"
stl_service_tool -F 10 -o 2

BOARD_NAME_FILE="/sys/class/boardinfo/board_name"
TARGET_BOARD="J6B_EVM_PLUS_V1.0"

if [ -f "$BOARD_NAME_FILE" ]; then
	current_board=$(cat "$BOARD_NAME_FILE" | tr -d ' \n')

	if [ "$current_board" = "$TARGET_BOARD" ]; then
		ifconfig dwceqos0 down
	else
		ifconfig dwceqos0 down
		ifconfig dwceqos1 down
	fi
else
	echo "boardname $BOARD_NAME_FILE not exist"
fi

# close safety_check when reboot
for line in $(pidin ar | grep safety_check | awk '{print $1}')
do
	kill -9 $line 2>/dev/null
done

killall -s SIGKILL -f dumper

if [ -x /app/deinit.sh ];then
	timeout 15 /app/deinit.sh
	if [[ $? -eq 124 ]]; then
		echo "/app/deinit.sh timeout"
	fi
fi

for line in $(pidin ar | grep hobot-log-start | awk '{print $1}')
do
	kill -9 $line 2>/dev/null
done

for line in $(pidin ar | grep hobot-log | awk '{print $1}')
do
	kill -9 $line 2>/dev/null
done

for line in $(pidin ar | grep hobot-qnx-log.sh | awk '{print $1}')
do
	kill -9 $line 2>/dev/null
done

for line in $(pidin ar | grep hsm_log | awk '{print $1}')
do
	kill -9 $line 2>/dev/null
done

for line in $(pidin ar | grep optee_log | awk '{print $1}')
do
	kill -9 $line 2>/dev/null
done

for line in $(pidin ar | grep hrut_remoteproc_log | awk '{print $1}')
do
	kill -9 $line 2>/dev/null
done

for line in $(pidin ar | grep slog2info | awk '{print $1}')
do
	kill -9 $line 2>/dev/null
done

if [ "`cat /sys/class/remoteproc/remoteproc1/state`" == "running" ]; then
    echo stop > /sys/class/remoteproc/remoteproc1/state
fi

echo "/etc/init.d/pre_shutdown.sh end"
