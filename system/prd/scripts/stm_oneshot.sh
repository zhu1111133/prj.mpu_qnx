set -e
SCRIPT_PATH=$(dirname $(readlink -f $0))

source $SCRIPT_PATH/common.sh

STM_DIR=$DEST/lcm
$SSH root@$IP mkdir -p $STM_DIR/lib/
$SSH root@$IP "echo -e \"#! /bin/ksh\nslay -9 rb-stm\nsleep 1\ncp rb-stm /opt/vrte/stm-project/bin/\ncp lib/* /opt/vrte/stm-project/lib/\necho \"install ok..\"\" > $STM_DIR/install.sh && chmod u+x $STM_DIR/install.sh && sync && sync"

$SCP ${LCM_OUTPUT_DIR}/bin/rb-stm root@$IP:$STM_DIR
for lib in `ls ${LCM_OUTPUT_DIR}/lib/`;do
    $SCP ${LCM_OUTPUT_DIR}/lib/${lib} root@$IP:$STM_DIR/lib/
done


echo "push to $IP done"
