#bin/sh


cd /opt/vrte/tests/VRTE_BT

rm -f /dev/shm/*
rm -rf /tmp/dev-aap-dlt/data/dlt-sockets/*
rm -f /tmp/dlt*

echo -e "Starting QT: $QT\n"

#export LD_LIBRARY_PATH with ExMConfig library location needed for the current QT
ld_library_path_template=/lib:/opt/vrte/lib:/usr/lib:/proc/boot:/opt/vrte/exm-aap-execution-manager/lib
echo "INFO  export LD_LIBRARY_PATH="$ld_library_path_template/$ExMConfig
export LD_LIBRARY_PATH=$ld_library_path_template/$ExMConfig

#start dlt
ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/tests/VRTE_BT/$QT/daemons/dlt/etc/ecu-cfg/ar-21-11 /opt/vrte/dev-aap-dlt/bin/rb-dltd > /dev/null 2>&1 &

#save dlt pid
#echo $! > /tmp/dltpid

#start QT
rm /tmp/exmpid
rm /tmp/exm-stdout

opkg install /opt/vrte/valgrind_3.15.0-r0_core2-64.ipk
if [[ "$DHAT" = "True" ]]; then
     ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/tests/VRTE_BT/$QT/daemons/exm/etc/ecu-cfg/ar-21-11/ PROCESSIDENTIFIER=rb_exmd valgrind --tool=dhat --dhat-out-file=/home/root/090070_EXM_limit_max_processes_QT.out /opt/vrte/exm-aap-execution-manager/bin/rb-exmd -t 50000 > /tmp/exm-stdout 2>&1 &
else
     ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/tests/VRTE_BT/$QT/daemons/exm/etc/ecu-cfg/ar-21-11/ PROCESSIDENTIFIER=rb_exmd /opt/vrte/exm-aap-execution-manager/bin/rb-exmd -t 50000 > /tmp/exm-stdout 2>&1 &
fi

#save exm daemon pid
echo $! > /tmp/exmpid
