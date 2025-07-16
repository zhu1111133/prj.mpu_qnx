#!/bin/sh
cd /opt/vrte/rb-com/etc/flat-cfg 
PROCESSES_DIR=`ls -d */` 
for PROCESS_DIR in $PROCESSES_DIR 
do 
    cp log_generic_process__SWCL_flatcfg.bin $PROCESS_DIR 
done