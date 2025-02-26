#!/bin/sh
export LD_LIBRARY_PATH_ORIG=$LD_LIBRARY_PATH

# to enable core dump
ulimit -c unlimited

# setup the ip address
if [ -e /opt/vrte/etc/configure_ip_addr.sh ];
then
    echo "Setting ip address"
    ./opt/vrte/etc/configure_ip_addr.sh
fi

# Remove log file of test app from /tmp (if persisting).
# This file shall be overwritten after restart. But if the file is persisting before we start polling it,
# it could lead to wrong results. Therefore, it should be deleted before we start polling.
if [ -e /tmp/RbdiagEventmanagementTestApp.log ];
then
    rm /tmp/RbdiagEventmanagementTestApp.log
fi

# Remove log file rb_dm2.log /tmp (if persisting).
# This file is moved in case of ecu-reset. If the file is still persisting (may be due to failed tests), then it should be removed.
if [ -e /tmp/rb_dm2.log ];
then
    rm /tmp/rb_dm2.log
fi

# start arapipcd
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH_ORIG:/opt/vrte/lib
/opt/vrte/rb-com/bin/arapipcd > /tmp/arapipcd.log 2>&1 &
unset LD_LIBRARY_PATH
sleep 1

# start rb-dm
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH_ORIG:/opt/vrte/lib:/opt/vrte/dia-diagnostic-manager/lib
export PROCESSIDENTIFIER=rb_dm
export EXECUTABLE_VERSION=1.0.0-0
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/dia-diagnostic-manager/etc/ecu-cfg
# start rb-dm with loglevel "debug" and activate logging to stdout
#/opt/vrte/dia-diagnostic-manager/bin/rb-dm -c /opt/vrte/dia-diagnostic-manager/etc/dm_config.bin -logmode on -loglevel debug -log2file /tmp/rb_dm2.log > /tmp/rb_dm1.log 2>&1 &

# start debug with loglevel "warning" and logging to dlt
/opt/vrte/dia-diagnostic-manager/bin/rb-dm -c /opt/vrte/dia-diagnostic-manager/etc/dm_config.bin -logmode on -loglevel warning -log2file /tmp/rb_dm2.log > /tmp/rb_dm1.log 2>&1 &
unset LD_LIBRARY_PATH
unset PROCESSIDENTIFIER
unset EXECUTABLE_VERSION
unset ECUCFG_ENV_VAR_ROOTFOLDER

# start RbdiagServiceValidationTestApp
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH_ORIG:/opt/vrte/lib
export PROCESSIDENTIFIER="RbdiagServiceValidationTestApp_Process"
/opt/vrte/apps/RbdiagServiceValidationTestApp/bin/RbdiagServiceValidationTestApp > /tmp/RbdiagServiceValidationTestApp.log 2>&1 &
unset LD_LIBRARY_PATH
unset PROCESSIDENTIFIER

# start RbdiagUdsservicesTestApp
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH_ORIG:/opt/vrte/lib
export PROCESSIDENTIFIER="RbdiagUdsservicesTestApp_Process"
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/apps/RbdiagUdsservicesTestApp/bin
(cd /opt/vrte/apps/RbdiagUdsservicesTestApp/etc; /opt/vrte/apps/RbdiagUdsservicesTestApp/bin/RbdiagUdsservicesTestApp > /tmp/RbdiagUdsservicesTestApp.log 2>&1 &)
unset LD_LIBRARY_PATH
unset PROCESSIDENTIFIER
unset ECUCFG_ENV_VAR_ROOTFOLDER

# start RbdiagUdsservicesTestApp for UCM pkg manager - ucm_aap_pkgmanager
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH_ORIG:/opt/vrte/lib
export PROCESSIDENTIFIER="ucm_aap_pkgmanager"
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/apps/RbdiagUdsservicesTestApp/bin/UcmAppConfig
(cd /opt/vrte/apps/RbdiagUdsservicesTestApp/etc; /opt/vrte/apps/RbdiagUdsservicesTestApp/bin/RbdiagUdsservicesTestApp -p 14001 > /tmp/RbdiagUdsservicesTestApp_UCM.log 2>&1 &)
unset LD_LIBRARY_PATH
unset PROCESSIDENTIFIER
unset ECUCFG_ENV_VAR_ROOTFOLDER

# start RbdiagEventmanagementTestApp for EventInfo
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH_ORIG:/opt/vrte/lib
export PROCESSIDENTIFIER="RbdiagEventmanagementTestApp_EventInfo_Process"
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/apps/RbdiagEventmanagementTestApp/bin/EventInfoCfg
(cd /opt/vrte/apps/RbdiagEventmanagementTestApp/etc; /opt/vrte/apps/RbdiagEventmanagementTestApp/bin/RbdiagEventmanagementTestApp -c /opt/vrte/apps/RbdiagEventmanagementTestApp/etc/EventmanagementTestAppConfig_EventInfo.bin -p 13041 > /tmp/RbdiagEventmanagementTestApp_EventInfo.log 2>&1 &)
unset LD_LIBRARY_PATH
unset PROCESSIDENTIFIER
unset ECUCFG_ENV_VAR_ROOTFOLDER

# start RbdiagEventmanagementTestApp for Conditons
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH_ORIG:/opt/vrte/lib
export PROCESSIDENTIFIER="RbdiagEventmanagementTestApp_Conditions_Process"
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/apps/RbdiagEventmanagementTestApp/bin/ConditionsCfg
(cd /opt/vrte/apps/RbdiagEventmanagementTestApp/etc; /opt/vrte/apps/RbdiagEventmanagementTestApp/bin/RbdiagEventmanagementTestApp -c /opt/vrte/apps/RbdiagEventmanagementTestApp/etc/EventmanagementTestAppConfig_Conditions.bin -p 13042 > /tmp/RbdiagEventmanagementTestApp_Conditions.log 2>&1 &)
unset LD_LIBRARY_PATH
unset PROCESSIDENTIFIER
unset ECUCFG_ENV_VAR_ROOTFOLDER

# start RbdiagEventmanagementTestApp
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH_ORIG:/opt/vrte/lib
export PROCESSIDENTIFIER="RbdiagEventmanagementTestApp_Process"
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/apps/RbdiagEventmanagementTestApp/bin
(cd /opt/vrte/apps/RbdiagEventmanagementTestApp/etc; /opt/vrte/apps/RbdiagEventmanagementTestApp/bin/RbdiagEventmanagementTestApp -c /opt/vrte/apps/RbdiagEventmanagementTestApp/etc/EventmanagementTestAppConfig.bin > /tmp/RbdiagEventmanagementTestApp.log 2>&1)
unset LD_LIBRARY_PATH
unset PROCESSIDENTIFIER
unset ECUCFG_ENV_VAR_ROOTFOLDER

# start TesterPresentEventTestApp
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH_ORIG:/opt/vrte/lib
export PROCESSIDENTIFIER="TesterPresentEventTestApp"
/opt/vrte/apps/TesterPresentEventTestApp/bin/TesterPresentEventTestApp  > /tmp/TesterPresentEventTestApp.log 2>&1 &
unset LD_LIBRARY_PATH
unset PROCESSIDENTIFIER
unset ECUCFG_ENV_VAR_ROOTFOLDER
