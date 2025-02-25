set -e
SCRIPT_PATH=$(dirname $(readlink -f $0))

source $SCRIPT_PATH/common.sh

$SCP $SCRIPT_PATH/install_context.sh root@$IP:$DEST

# update xml 2 flatbuffers everytime
$PRD_CONFIG_DIR/translate_xml_2_flatbuffers_helper.sh

# $SCP ${PRD_XML_DIR}/prd.xml root@$IP:$DEST
# $SCP ${PRD_XML_DIR}/PRD_CarOTA.xml root@$IP:$DEST
$SCP ${PRD_FLAT_DIR}/normal/prd_CarOTA_flatcfg.bin root@$IP:$DEST
$SCP ${PRD_FLAT_DIR}/normal/prd_VPKG_flatcfg.bin root@$IP:$DEST
$SCP ${PRD_FLAT_DIR}/normal/prd_PTPD-AVB_flatcfg.bin root@$IP:$DEST

$SCP ${APP_MONITOR_OUTDIR_DIR}/bin/${APP_MONITOR} root@$IP:$DEST
# $SCP ${APP_MONITOR_OUTDIR_DIR}/bin/prd_test root@$IP:$DEST
$SCP ${WDG_SELFCHEKER_OUTPUT_DIR}/bin/Exe_wdg_selfchecker root@$IP:$DEST
$SCP ${WDG_SELFCHEKER_OUTPUT_DIR}/bin/tst_gpio_reader root@$IP:$DEST

$SSH root@$IP chmod 0777 $DEST/${APP_MONITOR}
# $SSH root@$IP chmod 0777 $DEST/prd_test

echo "push to $IP done"
