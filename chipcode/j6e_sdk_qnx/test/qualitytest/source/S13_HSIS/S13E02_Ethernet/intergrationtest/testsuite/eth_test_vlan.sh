#!/bin/bash

ssh root@192.168.0.55 /userdata/j6_cicd.sh
echo "config J5 vlan success"

ip link add link eth0 name eth0.3 type vlan id 3
ifconfig eth0.3 172.31.3.55 netmask 255.255.255.0


ping_result=$(ping 172.31.3.66 -c 3 > /dev/null 2>&1 && echo "0" || echo "1")

echo $ping_result
