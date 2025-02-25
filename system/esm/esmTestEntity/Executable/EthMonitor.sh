#!/bin/bash
timestamp=`date +%Y-%m-%d_%H%M%S`

LogFile=/log/BSW/EthMonitor.log

logSize=`du $LogFile | awk '{print $1}'`

echo $logSize >> /tmp/logSizeFile

if [ $logSize -gt  40960 ]; then
    rm -f $LogFile
fi

echo "\n*************************************************************************************************" >> $LogFile
echo "\nLogRecordTime=$timestamp\n" >> $LogFile
ifconfig >> $LogFile
arp -an >> $LogFile
route -n >> $LogFile
netstat -nlpu >> $LogFile
netstat -npt >> $LogFile
ethtool eth0 >> $LogFile
ethtool eth1 >> $LogFile

