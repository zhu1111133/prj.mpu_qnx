#!/bin/sh

waitfor /system/etc/pf.conf 3

if [ ! -e "/system/etc/pf.conf" ]; then
    echo "pf.conf are not exists"
fi
pfctl -ef /system/etc/pf.conf &