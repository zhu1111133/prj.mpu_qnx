waitfor etc/pf_bosch.conf 3

if [ -e "etc/pf_bosch.conf" ]; then
    pfctl -ef etc/pf_bosch.conf &
    echo "Intended firewall configuration enabled"
elif [ -e "etc/pf.conf" ]; then
    pfctl -ef etc/pf.conf &
    echo "default firewall configuration enabled"
else
    echo "firewall configuration does not exist"
fi
