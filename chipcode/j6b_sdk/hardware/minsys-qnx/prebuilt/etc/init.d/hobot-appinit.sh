#!/bin/ksh

record_timestamp app

if [ -f /userdata/init.sh ]; then
	grep -wq debug /etc/version && /userdata/init.sh &
fi

# BSP trigger BSW script
if [ -f /opt/init.sh ]; then
    echo "test_entry" >> /opt/init.sh
    if [ $? -eq 0 ]; then
        echo "HOBOT: Successfully modified /opt/init.sh"
    else
        echo "HOBOT: ERROR - Failed to modify /opt/init.sh"
    fi
    /opt/init.sh
fi
