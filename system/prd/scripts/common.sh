set -e
SCRIPT_PATH=$(dirname $(readlink -f $0))

if [ $# -ne 1 ]; then
    echo "format: $0 IP"
    exit -1
fi
IP_4th=$1
if ! [ "$IP_4th" -gt 0 -a "$IP_4th" -lt 255 ];then
    echo "value:(0,255)"
    exit -1
fi

IP=10.161.149.$IP_4th

#IP=10.178.229.71
#IP=10.161.149.198
#IP=10.161.149.174
#IP=10.161.149.16
DEST=/cache/update/alan/

PRD_DIR=$SCRIPT_PATH/..
VRTE_DIR=$PRD_DIR/../vrte/
FDBUS_DIR=$VRTE_DIR/prebuild/qnx_aarch64/lib
PRD_CONFIG_DIR=$PRD_DIR/prd_config/
PRD_FLAT_DIR=$PRD_CONFIG_DIR/prd_flatbuffers/
PRD_XML_DIR=$PRD_CONFIG_DIR/config/

APP_MONITOR=app_monitor
VRTE_OUTPUT_DIR=$VRTE_DIR/build/WAVE3.3_P-B0-standard/debug/_bin_qnx_aarch64/out/
APP_MONITOR_OUTDIR_DIR=$VRTE_OUTPUT_DIR/opt/app/$APP_MONITOR/
WDG_SELFCHEKER_OUTPUT_DIR=$VRTE_OUTPUT_DIR/opt/app/wdg_selfchecker
LCM_OUTPUT_DIR=$VRTE_OUTPUT_DIR/opt/vrte/stm-project

SCP="sshpass -p root scp"
SSH="sshpass -p root ssh"

# first time connection which need feetprint
$SSH -o StrictHostKeyChecking=no root@$IP exit
$SSH root@$IP mkdir -p $DEST
