#!/bin/bash
echo begin install vps ko

KODIR=/usr/lib/modules/6.1.12-rt*/kernel
KHDIR=/usr/lib/modules/6.1.12-rt*/hobot-drivers

insmod $KHDIR/smmu/arm_smmu_v3.ko

insmod $KHDIR/camsys/vpf/hobot_vio_common.ko

insmod $KHDIR/camsys/pym-jplus/hobot_pym_jplus.ko
insmod $KHDIR/camsys/vin_node/hobot_vin_vnode.ko
insmod $KHDIR/camsys/j6_cim/hobot_cim.ko

insmod $KHDIR/camsys/isp/hobot_isp.ko
insmod $KHDIR/camsys/ynr/hobot_ynr.ko
insmod $KHDIR/camsys/stitch/hobot_stitch.ko
insmod $KHDIR/camsys/gdc/hobot_gdc.ko

echo 4 4 1 7 >/proc/sys/kernel/printk

echo end install vps ko
