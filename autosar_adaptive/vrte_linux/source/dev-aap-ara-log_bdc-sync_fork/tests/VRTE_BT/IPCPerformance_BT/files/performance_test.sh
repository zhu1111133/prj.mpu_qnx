#!/bin/sh
set -eu

export LD_LIBRARY_PATH="/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/lib:/opt/vrte/test/lib"
export ECUCFG_ENV_VAR_ROOTFOLDER=/tmp/etc/dltd/IPCPerformance_BT
/opt/vrte/dev-aap-dlt/bin/rb-dltd > /dev/null &
export ECUCFG_ENV_VAR_ROOTFOLDER=/tmp/etc/process/IPCPerformance_BT

for i in 1 10 100 1000
do
    for j in 1000 2000 3000 4000 5000 6000 7000 8000
    do
        cat /tmp/dev-aap-dlt/data/dlt-sockets/dlt > /dev/null &
        sleep 1
        echo -ne "$i batch\t$j loops"
        time /opt/vrte/test/bin/IPCPerformance_BT $i $j > /dev/null 2> /dev/null
    done
done
