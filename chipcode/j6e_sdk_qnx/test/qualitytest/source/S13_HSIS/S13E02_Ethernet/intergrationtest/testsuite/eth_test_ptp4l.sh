#!/bin/bash

ptp4l -i eth0  -f /usr/hobot/lib/pkgconfig/automotive-slave.cfg -m -l 7 > /root/ptp4l.log &
sleep 10
killall ptp4l
sleep 1
if cat /root/ptp4l.log | grep "freq" > /dev/null
then
       	echo "grep found: return 0"
       	exit 0
else
	echo "grep not found: return 1"
	exit 1
fi

