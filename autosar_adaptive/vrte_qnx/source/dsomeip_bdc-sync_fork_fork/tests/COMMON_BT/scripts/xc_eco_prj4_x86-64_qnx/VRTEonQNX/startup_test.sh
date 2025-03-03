#!/bin/sh
#set -x
export LD_LIBRARY_PATH_ORIG=$LD_LIBRARY_PATH

# start qconn
qconn &

mkdir -p /opt/vrte/core_dumps/
dumper -w -n -d /opt/vrte/core_dumps/ &
