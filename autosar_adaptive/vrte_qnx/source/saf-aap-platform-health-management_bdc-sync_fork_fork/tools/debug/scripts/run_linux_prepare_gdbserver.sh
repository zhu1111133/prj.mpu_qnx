#!/bin/bash

echo ========================================================== &&
echo 'PREPARING FOR SSH CONNECTION' &&
ssh-keygen -f "${HOME}/.ssh/known_hosts" -R "[127.0.0.1]:2210" &&
echo ========================================================== &&
echo 'PREPARE GDBSERVER IN REMOTE TARGET (YOCTO LINUX)' &&
# Hints:
# GDBSERVER is installed only if it is not installed.
ssh -o StrictHostKeyChecking=no root@127.0.0.1 -p 2210 /bin/sh -c "'echo CHECKING GDBSERVER' && 
            (((gdbserver --version 2>/dev/null) && echo 'GDBSERVER IS ALREADY INSTALLED') ||
            (echo 'INSTALLING GDBSERVER' && cd /opt/vrte/debug_apps/ && opkg install *.ipk))" &&
# Delete existing shared memory from previous run (if any)
ssh -o StrictHostKeyChecking=no root@127.0.0.1 -p 2210 /bin/sh -c "'echo DELETING EXISTING SHARED MEMORY' &&
            rm -f /dev/shm/phm_phm_*" &&
echo ==========================================================
