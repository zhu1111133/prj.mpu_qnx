#!/bin/ksh
waitfor etc/pf_bosch.conf 3

if [ -e "etc/pf_bosch.conf" ]; then
    pfctl -F all -ef etc/pf_bosch.conf &
    echo "Intended firewall configuration pf_bosch.conf is enabled"
else
    echo "firewall configuration does not exist and firewall is not enabled"
fi