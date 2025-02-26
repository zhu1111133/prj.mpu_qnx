#!/bin/sh
export LD_LIBRARY_PATH_ORIG=$LD_LIBRARY_PATH

# to enable core dump
ulimit -c unlimited

# start arapipcd
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH_ORIG:/opt/vrte/lib
/opt/vrte/rb-com/bin/arapipcd > /tmp/arapipcd.log 2>&1 &
unset LD_LIBRARY_PATH
sleep 1

# start rb-dm
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH_ORIG:/opt/vrte/lib:/opt/vrte/dia-diagnostic-manager/lib
export PROCESSIDENTIFIER=rb_dm
export EXECUTABLE_VERSION=1.0.0-0
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/dia-diagnostic-manager/etc/ecu-cfg
# start rb-dm with loglevel "debug"
/opt/vrte/dia-diagnostic-manager/bin/rb-dm -c /opt/vrte/dia-diagnostic-manager/etc/dm_config.bin -logmode on -loglevel debug -log2file /tmp/rb_dm2.log -gfros > /tmp/rb_dm1.log 2>&1
unset LD_LIBRARY_PATH
unset PROCESSIDENTIFIER
unset EXECUTABLE_VERSION
unset ECUCFG_ENV_VAR_ROOTFOLDER
