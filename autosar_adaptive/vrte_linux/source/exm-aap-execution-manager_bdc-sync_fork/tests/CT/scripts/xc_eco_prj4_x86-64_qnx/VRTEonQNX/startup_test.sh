#!/bin/sh
#set -x
export LD_LIBRARY_PATH_ORIG=$LD_LIBRARY_PATH

# start qconn
qconn &

# Remove size limit for core files.
ulimit -c unlimited
# Ensure core files are created after coredump.
dumper -w -n -d /opt/vrte/share/test &
