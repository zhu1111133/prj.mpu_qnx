#!/bin/ksh

if [ -e "etc/pf_plant.conf" ]; then
    pfctl -F all -ef etc/pf_plant.conf
    echo "plant firewall configuration pf_plant.conf is enabled"
    echo "SSH is open for plant use case"
else
    echo "plant firewall configuration does not exist and plant firewall is not enabled"
    echo "SSH is closed for plant use case"
fi