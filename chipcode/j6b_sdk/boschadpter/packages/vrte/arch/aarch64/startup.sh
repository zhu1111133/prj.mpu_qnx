#!/bin/sh
echo "VRTE: user startup running"
touch system/bin/trial.txt
if [ -f system/bin/trial.txt ]; then
    echo "VRTE: trial.txt was successfully created"
else
    echo "VRTE: ERROR - trial.txt was NOT created"
fi


export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/lib:/opt/vrte/usr/lib:/opt/vrte/exm-aap-execution-manager/config
export PROCESSIDENTIFIER=rb_exmd
export ECUCFG_ENV_VAR_ROOTFOLDER="/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg"
echo "VRTE: EXM: PROCESSIDENTIFIER=$PROCESSIDENTIFIER ECUCFG_ENV_VAR_ROOTFOLDER=$ECUCFG_ENV_VAR_ROOTFOLDER"
export DLT_PIPE_DIR=/data/

echo "VRTE: PATH=${PATH}"
echo "VRTE: LD_LIBRARY_PATH=${LD_LIBRARY_PATH}"

echo "VRTE: setting multicast route"
#route add -net 224.0.0.0/4 192.168.115.20

#echo "VRTE: cleaning up /dev/shmem and dlt fifos"
#rm -f /dev/shmem/roudi.pid
#rm -f /dev/shmem/vsomeip
#rm -rf /tmp/dev-aap-dlt/data/dlt-sockets/*

rm -f /data/dlt*

if [ -f /opt/vrte/etc/startup_test.sh ]; then
	echo "VRTE: startup_test.sh found, executing..."
	/opt/vrte/etc/startup_test.sh
else
    echo "VRTE: starting execution manager"
    /opt/vrte/exm-aap-execution-manager/bin/rb-exmd -t 60000 2> /tmp/exm-err.log > /dev/null &
    #/opt/vrte/exm-aap-execution-manager/bin/rb-exmd -t 60000 2> /tmp/exm-err.log > /tmp/exm.log &
    # /opt/vrte/exm-aap-execution-manager/bin/rb-exmd -t 60000 > /dev/slog2/stdout 2> /dev/slog2/stderr
    # /opt/vrte/exm-aap-execution-manager/bin/rb-exmd -t 60000 > /dev/null 2> /dev/null
fi