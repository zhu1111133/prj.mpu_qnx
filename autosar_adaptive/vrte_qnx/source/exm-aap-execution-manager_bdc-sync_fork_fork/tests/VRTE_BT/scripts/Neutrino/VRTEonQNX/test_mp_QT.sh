#bin/sh

cd /opt/vrte/tests/VRTE_BT/mp

#export LD_LIBRARY_PATH for the mp QTs
export LD_LIBRARY_PATH=/lib:/opt/vrte/lib:/usr/lib:/proc/boot:/opt/vrte/exm-aap-execution-manager/lib/default_config

echo -e "Starting QT: $QT\n"

#run mp QT
/opt/vrte/tests/VRTE_BT/mp/$QT/$(ls /opt/vrte/tests/VRTE_BT/mp/$QT) > /opt/vrte/tests/VRTE_BT/mp/$QT/$QT.log

#print the log file of the QT(not necessary, but in this way we can check the logs directly in the console after generation)
cat /opt/vrte/tests/VRTE_BT/mp/$QT/$QT.log

echo -e "Finishing QT: $QT\n"
