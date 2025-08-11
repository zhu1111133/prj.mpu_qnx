#!/bin/sh
bin=act-server
if [ -d "/dev/dri" ]; then
	#linux
	eth_list="eth0 eth1"
else
	#qnx
	eth_list="dwceqos0 dwceqos1"
fi

for eth_id in $eth_list; do
	ip_id=`ifconfig ${eth_id} | grep inet\ | awk  '{print $2}'`
	if [ -n "$ip_id" ]; then
		break
	fi
done
echo ${eth_id} ${ip_id}

./${bin} --http-address=${ip_id} --http-port=8000 --fw-acc=stream --fw-channel=chardev --fw-dev=/dev/ac_isp --hw-acc=stream --hw-buf-size=1024 --hw-channel=devmem --hw-dev=/dev/mem --hw-mem-offset=0x37440000 --hw-mem-size=0x400000 --log=3 &
