#!/bin/ksh

if [ -f /userdata/init.sh ]; then
	grep -wq debug /etc/version && /userdata/init.sh &
fi

if [ -f /app/init.sh ]; then
	/app/init.sh
fi

(
    if_up -p eth0
    if_up -p eth1
    VRTE_SCRIPT=/opt/vrte/etc/startup.sh
    waitfor $VRTE_SCRIPT 10
    waitfor /tmp/network_ready 10
    bash -x $VRTE_SCRIPT
) &
 
if [ -f /opt/rbmt/bin/Exe_rbMT ]; then
    /opt/rbmt/bin/Exe_rbMT -g &
fi

