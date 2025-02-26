#bin/sh

cd /opt/vrte/tests/VRTE_QT/mp

#export LD_LIBRARY_PATH for the mp QTs
export LD_LIBRARY_PATH=/lib:/opt/vrte/lib:/usr/lib:/proc/boot:/opt/vrte/exm-aap-execution-manager/lib/empty_config

echo -e "Starting QT: $QT\n"

#run mp QT
/opt/vrte/tests/VRTE_QT/mp/$QT/$(ls /opt/vrte/tests/VRTE_QT/mp/$QT)
# /opt/vrte/tests/VRTE_QT/mp/$QT/$(ls /opt/vrte/tests/VRTE_QT/mp/$QT) > /opt/vrte/tests/VRTE_QT/mp/$QT/$QT.log

echo -e "Finishing QT: $QT\n"
