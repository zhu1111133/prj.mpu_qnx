#!/bin/sh
#set -x
export LD_LIBRARY_PATH_ORIG=$LD_LIBRARY_PATH

# Linux settings as required by ara::com
# increase the POSIX Message Queue size to 50M.
ulimit -q 52428800
# to enable core dump
ulimit -c unlimited

ulimit -a
# Set maximum message size as required by ara::com
sysctl fs.mqueue.msgsize_max=131072
# Set max number of messages allowed in queue
sysctl fs.mqueue.msg_max=256

### Currently not used. Placeholder as per blueprint repo  ###
# start fc-blueprint-daemon
#export LD_LIBRARY_PATH=$LD_LIBRARY_PATH_ORIG
#export PROCESSIDENTIFIER=fc-blueprint
#export EXECUTABLE_VERSION=1.0.0-0
# Linux uses systemd, start the last command in the foreground
#/opt/vrte/bin/fc-blueprint-daemon.sh > /tmp/fc-blueprint-daemon.log 2>&1
#unset PROCESSIDENTIFIER
#unset EXECUTABLE_VERSION
#unset LD_LIBRARY_PATH
