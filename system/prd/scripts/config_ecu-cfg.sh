set -e
CUR_SCRIPT=`readlink -f $0`
CUR_DIR=`dirname $CUR_SCRIPT`
source $CUR_DIR/common.sh

OPT_DIR=$VRTE_ROOT_DIR/build/WAVE3.3_P-A1-standard/debug/_bin_qnx_aarch64/out/opt

EXM_OUTPUT_DIR=$OPT_DIR/vrte/exm-aap-execution-manager/etc/ecu-cfg/
$SSH root@$IP mkdir -p $DEST/exm/
$SCP ${EXM_OUTPUT_DIR}/log_rb_exmd__prp_class1_SWCL_flatcfg.bin root@$IP:$DEST/exm/
$SCP ${EXM_OUTPUT_DIR}/exm__prp_class1_SWCL_flatcfg.bin root@$IP:$DEST/exm/

DLT_OUTPUT_DIR=$OPT_DIR/vrte/dev-aap-dlt/etc/ecu-cfg/
$SSH root@$IP mkdir -p $DEST/dev-aap-dlt
$SCP ${DLT_OUTPUT_DIR}/log_dltd__prp_class1_SWCL_flatcfg.bin root@$IP:$DEST/dev-aap-dlt
$SCP ${DLT_OUTPUT_DIR}/dltd__FlexibleSafety_flatcfg.bin root@$IP:$DEST/dev-aap-dlt

PRD_OUTPUT_DIR=$OPT_DIR/app/app_monitor/etc/ecu-cfg/
$SSH root@$IP mkdir -p $DEST/ecu-cfg_prd
$SCP ${PRD_OUTPUT_DIR}/str_proc_exe_appmonitor__prp_class1_SWCL_flatcfg.bin root@$IP:$DEST/ecu-cfg_prd
$SCP ${PRD_OUTPUT_DIR}/log_proc_exe_appmonitor__prp_class1_SWCL_flatcfg.bin root@$IP:$DEST/ecu-cfg_prd

echo "done"
