#bin/sh
cd /opt/vrte/tests/VRTE_QT

echo -e "Starting QT: $QT\n"

#check if the QT has a custom ExMConfig and use that if exist
if [ -d "/opt/vrte/tests/VRTE_QT/$QT/ExMConfig" ] 
then
echo -e "Custom ExMConfig found for $QT (LD_LIBRARY_PATH=/lib:/opt/vrte/lib:/usr/lib:/proc/boot:/opt/vrte/tests/VRTE_QT/$QT/ExMConfig)\n"
export LD_LIBRARY_PATH=/lib:/opt/vrte/lib:/usr/lib:/proc/boot:/opt/vrte/tests/VRTE_QT/$QT/ExMConfig
else
echo -e "Custom ExMConfig not found for $QT (LD_LIBRARY_PATH=/lib:/opt/vrte/lib:/usr/lib:/proc/boot:/opt/vrte/exm-aap-execution-manager/lib/empty_config)\n"
export LD_LIBRARY_PATH=/lib:/opt/vrte/lib:/usr/lib:/proc/boot:/opt/vrte/exm-aap-execution-manager/lib/empty_config
fi

#start dlt
ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/tests/VRTE_QT/$QT/daemons/dlt/etc/ecu-cfg/ar-21-11 /opt/vrte/dev-aap-dlt/bin/rb-dltd > /dev/null 2>&1 &

#save dlt pid
echo $! > /tmp/dltpid

#start QT
ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/tests/VRTE_QT/$QT/daemons/exm/etc/ecu-cfg/ar-21-11/ PROCESSIDENTIFIER=rb_exmd /opt/vrte/exm-aap-execution-manager/bin/rb-exmd -t 50000 > /dev/null 2>&1 &

# #save exm daemon pid
echo $! > /tmp/exmpid
