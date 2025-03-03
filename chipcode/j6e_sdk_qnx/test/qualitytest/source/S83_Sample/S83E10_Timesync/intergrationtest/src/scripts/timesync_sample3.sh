#!/bin/bash
export LOGLEVEL=15

killall timesync_sample
killall phc2sys
#rtc-->sys
#sys-->phc
phc_ctl /dev/ptp1 set 31536000  #set to 1971 year for test

/app/sample/S83_Sample/S83E10_Timesync/timesync_sample/bin/timesync_sample -s 0 -w 200000 > /log/timesync1.log &
sleep 1
sleep 2
phc2sys -c CLOCK_REALTIME -s eth1 -O 0  -m > /log/timesync2.log &

time=60
if [ "$#" -gt 0 ]; then
  time=$1
fi
echo "run time:$time seconds"
sleep $time
echo "test end"

killall timesync_sample
killall phc2sys

if [ ! -f /log/timesync1.log ]; then
    echo "No file timesync1.log"
    exit 1
fi

count=$(grep -o "warning" /log/timesync1.log | wc -l)
echo "timeysnc sample warning count: $count"
if [ $count -gt 2 ]; then
    echo "timesync test failed"
    exit 1
fi

count=$(grep -o "failed" /log/timesync1.log | wc -l)
echo "timeysnc sample error count: $count"
if [ $count -gt 0 ]; then
    echo "timesync test failed"
    exit 1
fi

if [ ! -f /log/timesync2.log ]; then
    echo "No file timesync2.log"
    exit 1
fi

count=$(awk -v col=5 '{if ($col > 200000 || $col < -200000) {print $col}}' /log/timesync2.log | wc -l)
echo "phc2sys warning count:" $count
if [ $count -gt 2 ]; then
    echo "timesync test failed"
    exit 1
fi
echo "timesync test succeed!"
exit 0

