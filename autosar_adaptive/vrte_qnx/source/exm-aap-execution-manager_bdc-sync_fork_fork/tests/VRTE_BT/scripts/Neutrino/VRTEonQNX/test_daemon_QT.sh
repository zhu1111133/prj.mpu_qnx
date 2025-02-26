#bin/sh

cd /opt/vrte/tests/VRTE_BT

rm -f /dev/shmem/*
rm -rf /tmp/dev-aap-dlt/data/dlt-sockets/*
rm -f /tmp/dlt*

echo -e "Starting QT: $QT\n"

#export LD_LIBRARY_PATH with ExMConfig library location needed for the current QT
ld_library_path_template=/lib:/opt/vrte/lib:/usr/lib:/proc/boot:/opt/vrte/exm-aap-execution-manager/lib
echo "INFO  export LD_LIBRARY_PATH="$ld_library_path_template/$ExMConfig
export LD_LIBRARY_PATH=$ld_library_path_template/$ExMConfig

#start dlt
echo "About to start the DLT daemon ..."
ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/tests/VRTE_BT/$QT/daemons/dlt/etc/ecu-cfg/ar-21-11 /opt/vrte/dev-aap-dlt/bin/rb-dltd > /dev/null 2>&1 &

#save dlt pid
# echo $! > /tmp/dltpid



# TEMPORARY TEST!!!!
# if the secpol.bin is pushed before the dlt daemon is started, there is a critical error and the dlt socket connecion is broken!
if [[ ! -x "/opt/vrte/lib/secpol" ]]; then
    echo "pre-action found for QT: " $QT
    preaction_found=1

    # secpol has to be executable
    echo "making secpol executable...\n"
    chmod a+x /opt/vrte/lib/secpol
    ls -l /opt/vrte/lib/ | grep secpol

    # validate secpol.bin
    echo "validating secpol.bin ...\n"
    /opt/vrte/lib/secpol -i /opt/vrte/exm-aap-execution-manager/lib/qnx_security_policy/secpol/secpol.bin  -v

    # pushing secpol.bin
    echo "pushing secpol.bin ...\n"
    /opt/vrte/lib/secpol -i /opt/vrte/exm-aap-execution-manager/lib/qnx_security_policy/secpol/secpol.bin  -p
fi


#start QT
echo "About to start the EXM daemon ..."
rm /tmp/exmpid
rm /tmp/exm-stdout
ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/tests/VRTE_BT/$QT/daemons/exm/etc/ecu-cfg/ar-21-11/ PROCESSIDENTIFIER=rb_exmd /opt/vrte/exm-aap-execution-manager/bin/rb-exmd -t 50000 > /tmp/exm-stdout 2>&1 &

# #save exm daemon pid
echo $! > /tmp/exmpid
