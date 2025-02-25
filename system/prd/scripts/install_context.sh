#! /bin/sh
PRD_CONFIG_DIR=/opt/app/app_monitor/etc/prd/
PRD_BIN_DIR=/opt/app/app_monitor/bin/
PRD_LIB_DIR=/opt/app/app_monitor/lib/
PRD_ECU_CFG_DIR=/opt/app/app_monitor/etc/ecu-cfg/


mkdir -p $PRD_CONFIG_DIR
mkdir -p $PRD_BIN_DIR
mkdir -p $PRD_LIB_DIR
mkdir -p $PRD_ECU_CFG_DIR

# cp PRD_CarOTA.xml $PRD_CONFIG_DIR
# cp prd.xml $PRD_CONFIG_DIR
cp prd_CarOTA_flatcfg.bin $PRD_CONFIG_DIR

chmod u+x app_monitor
cp app_monitor $PRD_BIN_DIR

chmod u+x prd_test
cp prd_test $PRD_BIN_DIR



exit 0
# not need to execute
cp ecu-cfg_prd/* $PRD_ECU_CFG_DIR

if [ ! -d "/opt/vrte/dev-aap-dlt/etc/ecu-cfg.orig" ];then
    mv /opt/vrte/dev-aap-dlt/etc/ecu-cfg /opt/vrte/dev-aap-dlt/etc/ecu-cfg.orig
fi
mkdir -p /opt/vrte/dev-aap-dlt/etc/ecu-cfg/
cp dev-aap-dlt/* /opt/vrte/dev-aap-dlt/etc/ecu-cfg/

if [ ! -d "/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg.orig" ];then
    mv /opt/vrte/exm-aap-execution-manager/etc/ecu-cfg /opt/vrte/exm-aap-execution-manager/etc/ecu-cfg.orig
fi
mkdir -p /opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/
cp exm/* /opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/
