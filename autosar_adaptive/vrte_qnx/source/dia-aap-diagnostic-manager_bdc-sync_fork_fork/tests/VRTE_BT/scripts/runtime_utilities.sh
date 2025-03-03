#!/bin/sh

# @copyright 2024 ETAS GmbH. All rights reserved.

# **********************************************************************************************************************
# *
# *  \brief This script provides a collection of functions to handle application and daemon restarts
# *         and simulate powerloss via system signals.
# *
# **********************************************************************************************************************

################################################### HELPER FUNCTIONS ###################################################

# DM daemon and library log level
LOGMODE="on"
LOGLEVEL="warning"

if [[ $(uname) == "Linux" ]]
then
    KILL="killall"
    KILL_OPTS="-q"
elif [[ $(uname) == "QNX" ]]
then
    KILL="slay"
    KILL_OPTS="-f -Q" # kill all occurences quietly
else
    echo "Unsupported platform"
    exit
fi

check_processStopped(){
    echo "Checking if $1 is stopped"

    # For normal (graceful) restart give up to 10 seconds for shutdown procedure
    for i in 0 1 2 3 4 5 6 7 8 9
        do
        if [[ $(uname) == "Linux" ]]
        then
            if ! pidof $1  > /dev/null 2>&1
            then
                return
            fi
        elif [[ $(uname) == "QNX" ]]
        then
            if ! pidin -f n | grep $1 > /dev/null 2>&1
            then
                return
            fi
        fi
        sleep 1
    done

    # When reached here, the process was NOT stopped successfully. Restart not possible! Exit!
    echo "Unable to stop $1, exiting..."
    exit 1

}

#################################################### KILL FUNCTIONS ####################################################

kill_serviceValidationTestApp(){
    echo "$KILL ${KILL_OPTS} RbdiagServiceValidationTestApp"
    $KILL ${KILL_OPTS} RbdiagServiceValidationTestApp

    check_processStopped RbdiagServiceValidationTestApp

    # save log files
    LOG_DIR="/opt/vrte/dia-diagnostic-manager/logs/log_$(date +%s)"
    mkdir -p $LOG_DIR
    mv /tmp/RbdiagServiceValidationTestApp.log $LOG_DIR
}

kill_eventManagementTestApps(){
    echo "$KILL ${KILL_OPTS} RbdiagEventmanagementTestApp"
    $KILL ${KILL_OPTS} RbdiagEventmanagementTestApp

    check_processStopped RbdiagEventmanagementTestApp

    # save log files
    LOG_DIR="/opt/vrte/dia-diagnostic-manager/logs/log_$(date +%s)"
    mkdir -p $LOG_DIR
    mv /tmp/RbdiagEventmanagementTestApp.log $LOG_DIR
    mv /tmp/RbdiagEventmanagementTestApp_Conditions.log $LOG_DIR
    mv /tmp/RbdiagEventmanagementTestApp_EventInfo.log $LOG_DIR
}

kill_udsServicesTestApps(){
    echo "$KILL ${KILL_OPTS} RbdiagUdsservicesTestApp"
    $KILL ${KILL_OPTS} RbdiagUdsservicesTestApp

    check_processStopped RbdiagUdsservicesTestApp

    # save log files
    LOG_DIR="/opt/vrte/dia-diagnostic-manager/logs/log_$(date +%s)"
    mkdir -p $LOG_DIR
    mv /tmp/RbdiagUdsservicesTestApp.log $LOG_DIR
    mv /tmp/RbdiagUdsservicesTestApp_UCM.log $LOG_DIR
}

kill_daemon(){
    echo "$KILL ${KILL_OPTS} rb-dm"
    $KILL ${KILL_OPTS} rb-dm

    check_processStopped rb-dm

    # save log files
    LOG_DIR="/opt/vrte/dia-diagnostic-manager/logs/log_$(date +%s)"
    mkdir -p $LOG_DIR
    mv /tmp/rb_dm1.log $LOG_DIR
    mv /tmp/rb_dm2.log $LOG_DIR
}

################################################### STARTER FUNCTIONS ##################################################

start_serviceValidationTestApp(){
    echo "Start ServiceValidationTestApp"

    # setup env for ServiceValidationTestApp
    export LD_LIBRARY_PATH=$LD_LIBRARY_PATH_ORIG:/opt/vrte/lib
    export PROCESSIDENTIFIER="RbdiagServiceValidationTestApp_Process"
    export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/apps/RbdiagServiceValidationTestApp/etc/$PROCESSIDENTIFIER

    # start ServiceValidationTestApp
    cd /opt/vrte/apps/RbdiagServiceValidationTestApp/bin
    /opt/vrte/apps/RbdiagServiceValidationTestApp/bin/RbdiagServiceValidationTestApp > /tmp/RbdiagServiceValidationTestApp.log 2>&1 &

    # cleanup env
    unset LD_LIBRARY_PATH
    unset PROCESSIDENTIFIER
}

start_eventManagementTestApps(){
    echo "Start EventmanagementTestApp for EventInfo"

    # setup env for EventmanagementTestApp for EventInfo
    export LD_LIBRARY_PATH=$LD_LIBRARY_PATH_ORIG:/opt/vrte/lib
    export PROCESSIDENTIFIER="RbdiagEventmanagementTestApp_EventInfo_Process"
    export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/apps/RbdiagEventmanagementTestApp/etc/$PROCESSIDENTIFIER

    # start EventmanagementTestApp for EventInfo
    cd $ECUCFG_ENV_VAR_ROOTFOLDER; /opt/vrte/apps/RbdiagEventmanagementTestApp/bin/RbdiagEventmanagementTestApp -c $ECUCFG_ENV_VAR_ROOTFOLDER/EventmanagementTestAppConfig_EventInfo.bin -p 13041 > /tmp/RbdiagEventmanagementTestApp_EventInfo.log 2>&1 &

    echo "Start EventmanagementTestApp for Conditions"

    # setup env for EventmanagementTestApp for Conditions
    export PROCESSIDENTIFIER="RbdiagEventmanagementTestApp_Conditions_Process"
    export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/apps/RbdiagEventmanagementTestApp/etc/$PROCESSIDENTIFIER

    # start EventmanagementTestApp for Conditions
    cd $ECUCFG_ENV_VAR_ROOTFOLDER; /opt/vrte/apps/RbdiagEventmanagementTestApp/bin/RbdiagEventmanagementTestApp -c $ECUCFG_ENV_VAR_ROOTFOLDER/EventmanagementTestAppConfig_Conditions.bin -p 13042 > /tmp/RbdiagEventmanagementTestApp_Conditions.log 2>&1 &

    echo "Start EventmanagementTestApp"

    # setup env for EventmanagementTestApp
    export PROCESSIDENTIFIER="RbdiagEventmanagementTestApp_Process"
    export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/apps/RbdiagEventmanagementTestApp/etc/$PROCESSIDENTIFIER

    # start EventmanagementTestApp
    cd $ECUCFG_ENV_VAR_ROOTFOLDER; /opt/vrte/apps/RbdiagEventmanagementTestApp/bin/RbdiagEventmanagementTestApp -c $ECUCFG_ENV_VAR_ROOTFOLDER/EventmanagementTestAppConfig.bin > /tmp/RbdiagEventmanagementTestApp.log 2>&1 &

    # cleanup env
    unset LD_LIBRARY_PATH
    unset PROCESSIDENTIFIER
    unset ECUCFG_ENV_VAR_ROOTFOLDER
}

start_udsServicesTestApps(){
    echo "Start UdsservicesTestApp"

    # setup env for UdsservicesTestApp
    export LD_LIBRARY_PATH=$LD_LIBRARY_PATH_ORIG:/opt/vrte/lib
    export PROCESSIDENTIFIER="RbdiagUdsservicesTestApp_Process"
    export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/apps/RbdiagUdsservicesTestApp/etc/$PROCESSIDENTIFIER

    # start UdsservicesTestApp
    cd $ECUCFG_ENV_VAR_ROOTFOLDER; /opt/vrte/apps/RbdiagUdsservicesTestApp/bin/RbdiagUdsservicesTestApp > /tmp/RbdiagUdsservicesTestApp.log 2>&1 &

    echo "Start UdsservicesTestApp for ucm_aap_pkgmanager"

    # setup env for UdsservicesTestApp for UCM pkg manager
    export PROCESSIDENTIFIER="ucm_aap_pkgmanager"
    export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/apps/RbdiagUdsservicesTestApp/etc/$PROCESSIDENTIFIER

    # start UdsservicesTestApp for UCM pkg manager
    cd $ECUCFG_ENV_VAR_ROOTFOLDER; /opt/vrte/apps/RbdiagUdsservicesTestApp/bin/RbdiagUdsservicesTestApp -p 14001 > /tmp/RbdiagUdsservicesTestApp_UCM.log 2>&1 &

    # cleanup env
    unset LD_LIBRARY_PATH
    unset PROCESSIDENTIFIER
    unset ECUCFG_ENV_VAR_ROOTFOLDER
}

start_daemon(){
    echo "Start rb-dm daemon"

    # setup env for rb-dm daemon
    export LD_LIBRARY_PATH=$LD_LIBRARY_PATH_ORIG:/opt/vrte/lib:/opt/vrte/dia-diagnostic-manager/lib
    export PROCESSIDENTIFIER=rb_dm
    export EXECUTABLE_VERSION=1.0.0-0
    export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/dia-diagnostic-manager/etc/ecu-cfg

    # start rb-dm daemon
    /opt/vrte/dia-diagnostic-manager/bin/rb-dm -logmode $LOGMODE -loglevel $LOGLEVEL -log2file /tmp/rb_dm2.log > /tmp/rb_dm1.log 2>&1 &

    # cleanup env
    unset LD_LIBRARY_PATH
    unset PROCESSIDENTIFIER
    unset EXECUTABLE_VERSION
    unset ECUCFG_ENV_VAR_ROOTFOLDER
}

start_arapipcd(){
    # setup env
    export LD_LIBRARY_PATH=$LD_LIBRARY_PATH_ORIG:/opt/vrte/lib

    # start arapipcd
    /opt/vrte/rb-com/bin/arapipcd > /tmp/arapipcd.log 2>&1 &
    unset LD_LIBRARY_PATH
    sleep 1
}

startup_test(){
    # remove old log files
    rm -rf /tmp/*.log

    # Run startup procedure as previously defined in startup_test.sh script
    start_arapipcd
    start_daemon
    start_serviceValidationTestApp
    start_udsServicesTestApps
    start_eventManagementTestApps
}

startup_safe_execution(){
    # Get the input argument passed to the shell script
    STACK_SIZE_LIMIT_IN_KB=$1
    # start the tracelogger
    /opt/vrte/bin/tracelogger -f /dev/shmem/dia_tracebuffer.kev -s 0 -F1 -F2 -F5 -F6 -F7 -F11 -E -w -dl > /tmp/tracelogger.log 2>&1 &

    sleep 1

    export LD_LIBRARY_PATH=$LD_LIBRARY_PATH_ORIG:/opt/vrte/lib
    export PROCESSIDENTIFIER="RbdiagSafeExecutionTestApp_Process"
    export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/apps/RbdiagSafeExecutionTestApp/etc/$PROCESSIDENTIFIER
    export LD_PRELOAD=librcheck.so
    export MALLOC_FILE=/tmp/RbdiagSafeExecutionTestApp_Process.rmat
    (cd $ECUCFG_ENV_VAR_ROOTFOLDER; /opt/vrte/apps/RbdiagSafeExecutionTestApp/bin/RbdiagSafeExecutionTestApp "$STACK_SIZE_LIMIT_IN_KB" > /tmp/RbdiagSafeExecutionTestApp.log 2>&1 &)
    unset LD_PRELOAD
    unset MALLOC_FILE
    unset LD_LIBRARY_PATH
    unset PROCESSIDENTIFIER
    unset ECUCFG_ENV_VAR_ROOTFOLDER
}
