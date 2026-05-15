#!/bin/ksh
waitfor etc/pf_bosch.conf 3

# if [ -e "etc/pf_bosch.conf" ]; then
#     pfctl -F all -ef etc/pf_bosch.conf &
#     echo "Intended firewall configuration pf_bosch.conf is enabled"
# else
#     echo "firewall configuration does not exist and firewall is not enabled"
# fi

if [ -e "etc/pf_bosch.conf" ]; then
    pfctl -F all -ef etc/pf_bosch.conf &
    if [ $? -eq 0 ]; then
        echo "Intended firewall configuration pf_bosch.conf is enabled"
        exit 0
    else
        echo "Failed to load and enable pf_bosch.conf firewall configuration" >&2
        exit 1
    fi
else
    echo "pf_bosch.conf firewall configuration does not exist and firewall is not enabled"
    exit 2
fi