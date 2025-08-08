#!/bin/ksh

if [ $# -ne 2 ]; then
    echo "Usage: $0 <check_interval> <memory_threshold>"
    exit 1
fi

CHECK_INTERVAL=$1
MEMORY_THRESHOLD=$2

while true; do
    VMEM_AVAIL=$(cat /proc/vm/stats | grep vmem_avail)
    MEMORY_AVAIL=$(echo $VMEM_AVAIL | awk -F '[()]' '{print $2}' | sed 's/GB//;s/MB//')
    UNIT=$(echo $VMEM_AVAIL | awk -F '[()]' '{print $2}' | grep -oE 'GB|MB')

    if [ "$UNIT" == "MB" ]; then
        MEMORY_AVAIL_MB=$(echo $MEMORY_AVAIL | awk '{print int($1)}')
        if [ $MEMORY_AVAIL_MB -lt $MEMORY_THRESHOLD ]; then
            echo "Low memory detected: $MEMORY_AVAIL_MB MB"
			ps -el > /log/lowmem.ps.txt
			pidin pmem  > /log/lowmem.pidin.txt
			dmesg > /log/lowmem.dmesg.txt
			sync
			hogs -s 1 -i 1 -m etsp -S m -l 30 > /log/lowmem.hogs.txt
			sync
        fi
    fi

    sleep $CHECK_INTERVAL
done
