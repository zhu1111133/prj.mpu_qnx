#!/bin/sh
#set -x
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/lib:/opt/vrte/_bin/lib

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

echo "startup script finished"
