#!/bin/bash

echo 'RUN TEST BINARY IN REMOTE TARGET (YOCTO LINUX)' &&
ssh -o StrictHostKeyChecking=no root@127.0.0.1 -p 2210 /bin/sh -c "'echo RUNNING TEST BINARY WITH GDBSERVER' && 
            export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/lib &&
            export ECUCFG_ENV_VAR_ROOTFOLDER=${CFG_TARGET} &&
            export PROCESSIDENTIFIER=${PROC_ID_TARGET} &&
            gdbserver --wrapper env LD_PRELOAD=${PRELOAD_LIBRARIES} -- :1234  ${BINARY_FULLPATH_TARGET}" &&
echo ==========================================================
