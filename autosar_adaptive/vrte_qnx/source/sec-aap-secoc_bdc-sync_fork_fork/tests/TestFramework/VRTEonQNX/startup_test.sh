#!/bin/sh
#set -x
export LD_LIBRARY_PATH_ORIG=$LD_LIBRARY_PATH

# start qconn
qconn &

### Currently not used. Placeholder as per blueprint repo  ###
# start fc-blueprint-daemon
#export LD_LIBRARY_PATH=$LD_LIBRARY_PATH_ORIG
#export PROCESSIDENTIFIER=fc-blueprint
#export EXECUTABLE_VERSION=1.0.0-0
#/opt/vrte/bin/fc-blueprint-daemon.sh > /tmp/fc-blueprint-daemon.log 2>&1 &
#unset PROCESSIDENTIFIER
#unset EXECUTABLE_VERSION
#unset LD_LIBRARY_PATH
