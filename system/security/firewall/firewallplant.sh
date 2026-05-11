#!/bin/ksh

case "$1" in
    enable)
        if [ -e "etc/pf_plant.conf" ]; then
            pfctl -F all -f etc/pf_plant.conf
            if [ $? -eq 0 ]; then
                echo "plant firewall configuration is enabled"
                echo "SSH is open for plant use case"
                exit 0
            else
                echo "Failed to apply plant firewall configuration" >&2
                exit 1
            fi
        else
            echo "plant firewall configuration does not exist and plant firewall is not enabled"
            echo "SSH is closed, does not work for plant use case"
            exit 2
        fi
        ;;
    disable)
        if [ -e "etc/pf_bosch.conf" ]; then
            pfctl -F all -f etc/pf_bosch.conf
            if [ $? -eq 0 ]; then
                echo "bosch firewall configuration enabled, plant configuration disabled"
                echo "SSH is closed"
                exit 0
            else
                echo "Failed to apply bosch firewall configuration" >&2
                exit 5
            fi
        else
            echo "bosch firewall configuration does not exist, nothing to disable"
            exit 6
        fi
        ;;
esac