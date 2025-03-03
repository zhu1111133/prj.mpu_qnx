#!/bin/bash
export LOGLEVEL=15

killall timesync_sample
systemctl stop systemd-timesyncd
ifconfig eth0 up
cd /app/sample/S83_Sample/S83E10_Timesync/timesync_sample/bin
/app/sample/S83_Sample/S83E10_Timesync/timesync_sample/bin/timesync_sample -b -p 0 -s 1 -w 200000 > /log/timesync1.log &

time=60
if [ "$#" -gt 0 ]; then
  time=$1
fi
echo "run time:$time seconds"
sleep $time
echo "test end"

killall timesync_sample

if [ ! -f /log/timesync1.log ]; then
    echo "No file timesync1.log"
    exit 1
fi
count=$(grep -o "warning" /log/timesync1.log | wc -l)
echo "timeysnc sample warning count: $count"
if [ $count -gt 4 ]; then
    echo "timesync test failed"
    exit 1
fi

count=$(grep -o "failed" /log/timesync1.log | wc -l)
echo "timeysnc sample error count: $count"
if [ $count -gt 0 ]; then
    echo "timesync test failed"
    exit 1
fi

echo "timesync test succeed!"
exit 0

