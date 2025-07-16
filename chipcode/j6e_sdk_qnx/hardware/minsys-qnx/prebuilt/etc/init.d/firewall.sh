#!/bin/bash

waitfor /system/etc/pf_bosch.conf 3

if [ -e "/system/etc/pf_bosch.conf" ]; then
    pfctl -ef /system/etc/pf_bosch.conf &
else
    echo "firewall configuration are not exists"
fi
