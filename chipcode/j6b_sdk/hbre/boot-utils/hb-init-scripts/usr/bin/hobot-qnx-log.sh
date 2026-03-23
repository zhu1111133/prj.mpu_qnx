#!/bin/ksh

TARGET_FILE="/dev/tty"
ROTATESIZE=16
ROTATESIZE_BYTES=$((${ROTATESIZE} * 1024))
ROTATEGENS=4
ROTATETYPE="all"

function help
{
	echo "Usage: log_kernel.sh [options]"
	echo "options include:"
	echo "  -f <filename>   Log to file. default /dev/tty"
	echo "  -r <kbytes>     Rotate log every kbytes. default 16"
	echo "  -n <count>      Sets max number of rotated logs to <count>. default 4"
	echo "  -h              Print help info"
}

# write log and rotate
function write_log
{
	local rotate_num=1

	if [ $ROTATETYPE == "kernel" ]; then
		slog2info -w -S | grep -v ALOG > $TARGET_FILE &
		ORI_LOG_PID=$!
		while true; do
			if [ -f "$TARGET_FILE" ]; then
				size=$(stat -c %s "$TARGET_FILE")
				if [ "$size" -gt "$ROTATESIZE_BYTES" ]; then
					mv $TARGET_FILE ${TARGET_FILE}.${rotate_num}
					let rotate_num+=1
					if [ ${rotate_num} -ge ${ROTATEGENS} ]; then
						rotate_num=1
					fi
					slog2info -W -S | grep -v ALOG > $TARGET_FILE &
					NEW_LOG_PID=$!
					kill -9 $ORI_LOG_PID
					ORI_LOG_PID=$NEW_LOG_PID
				fi
			fi
			sleep 2
		done
	elif [ $ROTATETYPE == "app" ]; then
		slog2info -w -S | grep ALOG > $TARGET_FILE &
		ORI_LOG_PID=$!
		while true; do
			if [ -f "$TARGET_FILE" ]; then
				size=$(stat -c %s "$TARGET_FILE")
				if [ "$size" -gt "$ROTATESIZE_BYTES" ]; then
					mv $TARGET_FILE ${TARGET_FILE}.${rotate_num}
					let rotate_num+=1
					if [ ${rotate_num} -ge ${ROTATEGENS} ]; then
						rotate_num=1
					fi
					slog2info -W -S | grep ALOG > $TARGET_FILE &
					NEW_LOG_PID=$!
					kill -9 $ORI_LOG_PID
					ORI_LOG_PID=$NEW_LOG_PID
				fi
			fi
			sleep 2
		done
	else
		slog2info -w -S > $TARGET_FILE &
		ORI_LOG_PID=$!
		while true; do
			if [ -f "$TARGET_FILE" ]; then
				size=$(stat -c %s "$TARGET_FILE")
				if [ "$size" -gt "$ROTATESIZE_BYTES" ]; then
					mv $TARGET_FILE ${TARGET_FILE}.${rotate_num}
					let rotate_num+=1
					if [ ${rotate_num} -ge ${ROTATEGENS} ]; then
						rotate_num=1
					fi
					slog2info -W -S > $TARGET_FILE &
					NEW_LOG_PID=$!
					kill -9 $ORI_LOG_PID
					ORI_LOG_PID=$NEW_LOG_PID
				fi
			fi
			sleep 2
		done
	fi
	echo "$LOG_CMD"

}

while getopts "f:r:n:t:h" opt
do
	case $opt in
		f)
			TARGET_FILE="$OPTARG"
			;;
		r)
			ROTATESIZE="$OPTARG"
			ROTATESIZE_BYTES=$((${ROTATESIZE} * 1024))
			;;
		n)
			ROTATEGENS="$OPTARG"
			;;
		h)
			help
			exit 0
			;;
		t)
			ROTATETYPE="$OPTARG"
			;;
		?)
			exit 1
			;;
	esac
done

if [ -z "$TARGET_FILE" ] || [ "$ROTATESIZE" -le 0 ] || [ "$ROTATEGENS" -le 0 ]; then
	echo "Error: invalid argument: $*"
	help
	exit 1
fi

write_log
