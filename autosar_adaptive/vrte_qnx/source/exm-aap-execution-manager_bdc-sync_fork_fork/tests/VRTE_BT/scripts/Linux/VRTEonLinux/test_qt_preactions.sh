#bin/sh



# function perform_pre_actions()
# input argument: current QT name
#
# Some QTs need special treatment before starting the exm daemon, like setting some configuration in the Qemu.
# 
# E.g. QNX security policy related tests, UID-GID-suplementary groups related tests, ResourceGroups related tests, etc.
#
perform_pre_actions() {

    local QTname=$1

    
    echo "No pre actions needed as for QT: " $QTname

}


cd /opt/vrte/tests/VRTE_BT

echo -e "Starting QT preactions check: $QT\n"

#perform special pre-actions
perform_pre_actions $QT
