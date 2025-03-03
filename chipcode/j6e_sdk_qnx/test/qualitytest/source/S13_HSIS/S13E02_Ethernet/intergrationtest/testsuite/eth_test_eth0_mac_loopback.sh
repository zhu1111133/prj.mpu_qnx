#!/bin/bash

ethtool -t eth0 offline > eth0_mac_loopback.log
sleep 0.5
if cat eth0_mac_loopback.log | grep -q PASS; then
	echo "test eth0 mac loopback success"
    exit 0
else
	echo "test eth0 mac loopback failed"
    exit 1
fi

