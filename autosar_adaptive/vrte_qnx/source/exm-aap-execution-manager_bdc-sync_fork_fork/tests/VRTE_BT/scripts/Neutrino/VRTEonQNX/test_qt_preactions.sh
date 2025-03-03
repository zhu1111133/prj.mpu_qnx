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

    echo "Checking pre-actions for QT: " $QTname

    preaction_found=0

    if [[ "$QTname" == "090030_EXM_QNX_security_policy_QT" ]]; then

        echo "pre-action found for QT: " $QTname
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

    if [ $preaction_found -eq 0 ]; then
        echo "No pre-action found for QT: " $QTname
    fi

}


cd /opt/vrte/tests/VRTE_BT

echo -e "Starting QT preactions check: $QT\n"

#perform special pre-actions
perform_pre_actions $QT
