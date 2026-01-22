#!/bin/ksh

## Create the ssh keys if they do not exist
if [ ! -f /etc/ssh/ssh_host_rsa_key ]
then
    ssh-keygen -q -t rsa -N "" -f /etc/ssh/ssh_host_rsa_key
fi

## Start SSH daemon
    echo "Starting SSH daemon ..."
    /system/usr/sbin/sshd

    record_timestamp ssh
## Start IP config
    # echo "Starting IP config ..."
    # ifconfig dwceqos0 inet 10.43.0.28 netmask 255.255.255.0
    # route add default 10.43.0.1
    # ifconfig dwceqos1 inet 10.44.0.28 netmask 255.255.255.0
