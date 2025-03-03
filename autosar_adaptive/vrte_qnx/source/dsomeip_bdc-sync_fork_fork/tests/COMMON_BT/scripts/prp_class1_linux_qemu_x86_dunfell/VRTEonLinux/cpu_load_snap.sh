#!/bin/sh
set -x
EVENT=${1:-noname_event}
FILE=${2:-/tmp/cpu_load.dat}    

echo "#[$(date): ${EVENT}]" >> "${FILE}"
top -b -n 1 | grep -e 'CPU:' -e 'Load average:' -e 'Mem:' | grep -v grep 2>&1 >> "${FILE}"