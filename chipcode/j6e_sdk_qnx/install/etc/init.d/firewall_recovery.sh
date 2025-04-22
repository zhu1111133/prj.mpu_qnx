#!/bin/bash

waitfor /etc/pf_bosch.conf 3

if [ -e "/etc/pf_bosch.conf" ]; then
    pfctl -ef /etc/pf_bosch.conf &
else
    echo "firewall configuration are not exists"
fi
