#!/bin/ksh

## Create the ssh keys if they do not exist
if [ ! -f /etc/ssh/ssh_host_rsa_key ]
then
    ssh-keygen -q -t rsa -N "" -f /etc/ssh/ssh_host_rsa_key
fi

## Start SSH daemon
    echo "Starting SSH daemon ..."
    /system/usr/sbin/sshd

## Start IP config
    echo "Starting IP config ..."
    ifconfig dwceqos0 192.168.2.2 netmask 255.255.255.0 up
    ifconfig dwceqos1 192.168.2.3 netmask 255.255.255.0 up
