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

# Set core dumps path
mkdir -p /opt/vrte/core_dumps/
echo "/opt/vrte/core_dumps/%e.%p.core" > /proc/sys/kernel/core_pattern
