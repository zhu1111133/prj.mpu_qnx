#!/bin/sh
if_up -p -r 20 vtnet0
if_up -p -r 20 vtnet1
. /proc/boot/build/options
ifconfig vtnet0 172.168.0.4 netmask 255.255.255.0 up
ifconfig vtnet0 alias 10.43.0.28 netmask 255.255.255.0 up
ifconfig vtnet1 192.168.115.15 netmask 255.255.255.0 up
sysctl -w net.inet.icmp.bmcastecho=1 > /dev/null
sysctl -w qnx.sec.droproot=33:33 > /dev/null

exit 0
