#!/bin/bash

systemctl start systemd-timesyncd
if [ $? -eq 0 ]; then
    echo "systemctl success"
else
    echo "systemctl failed"
    exit 1
fi

output=$(uname -a)

if [[ $output == *"rt"* ]]; then
	echo  "linux rt success"
else
	echo  "linux rt failed"
	exit 1
fi


touch a.c
useradd -m hobot

setfacl -m u:hobot:rx a.c
if [ $? -eq 0 ]; then
    echo "setfacl success"
else
    echo "setfacl failed"
    exit 1
fi

output=$(getfacl a.c)
if [[ $output == *"hobot"* ]]; then
	echo  "getfacl success"
else
	echo  "getfacl failed"
	exit 1
fi


find -iname "libjsoncpp.so.1.9.0"
if [ $? -eq 0 ]; then
    echo "find jsoncpp success"
else
    echo "find jsoncpp failed"
    exit 1
fi

mount | grep devtmpfs
if [ $? -eq 0 ]; then
    echo "mount devtmpfs success"
else
    echo "mount devtmpfs failed"
    exit 1
fi

mount | grep proc
if [ $? -eq 0 ]; then
    echo "mount proc success"
else
    echo "mount proc failed"
    exit 1
fi

mount | grep debugfs
if [ $? -eq 0 ]; then
    echo "mount debugfs success"
else
    echo "mount debugfs failed"
    exit 1
fi

mount | grep sysfs
if [ $? -eq 0 ]; then
    echo "mount sysfs success"
else
    echo "mount sysfs failed"
    exit 1
fi

mount | grep tmpfs
if [ $? -eq 0 ]; then
    echo "mount tmpfs success"
else
    echo "mount tmpfs failed"
    exit 1
fi

mount | grep devpts
if [ $? -eq 0 ]; then
    echo "mount devpts success"
else
    echo "mount devpts failed"
    exit 1
fi


apt update
if [ $? -eq 0 ]; then
    echo "apt update success"
else
    echo "apt update failed"
    exit 1
fi

cpu_cores=$(grep -c '^processor' /proc/cpuinfo)

if [ "$cpu_cores" -eq 6 ]; then
    echo "success, cpu core num:6"
else
    echo "failed, cpu core num: $cpu_cores"
    exit 1
fi

release_build=$(grep release /etc/version)
if [ ! -z "$release_build" ];then
	mod_keys=$(dmesg | grep -i "X.509 certificates")
	if [ ! -z "$mod_keys" ]; then
		echo "success, module sig keys add ."
	else
		echo "failed, module sig keys not add ."
		exit 1
	fi
	SCRIPT_PATH="$(dirname $(realpath "$0"))"
	insmod ${SCRIPT_PATH}/../bin/module_sig_test.ko_nosig
	if [ $? -ne 0 ]; then
		echo "module nosig test success"
	else
		echo "module nosig test failed"
		exit 1
	fi
	insmod ${SCRIPT_PATH}/../bin/module_sig_test.ko
	if [ $? -eq 0 ]; then
		echo "module sig test success"
	else
		echo "module sig test failed"
		exit 1
	fi
	rmmod module_sig_test
fi

