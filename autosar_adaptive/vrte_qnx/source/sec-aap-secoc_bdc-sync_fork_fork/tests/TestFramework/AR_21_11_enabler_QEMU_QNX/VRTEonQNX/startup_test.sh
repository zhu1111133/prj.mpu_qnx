#!/bin/sh
set -x
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/lib:/opt/vrte/_bin/lib
logdir = "/opt/vrte/crypto_daemon/swe_log"

# start qconn
qconn &

echo "startup script finished"
