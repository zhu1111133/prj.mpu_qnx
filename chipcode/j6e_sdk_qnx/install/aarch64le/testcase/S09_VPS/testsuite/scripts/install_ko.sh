#!/bin/bash
echo begin install vps ko

KODIR=/usr/lib/modules/6.1.12-rt*/kernel
KHDIR=/usr/lib/modules/6.1.12-rt*/hobot-drivers

insmod $KHDIR/smmu/arm_smmu_v3.ko

devmem 0x39ff50a4 32 0x0
devmem 0x39ff50a8 32 0x0

insmod $KODIR/drivers/i2c/busses/i2c-designware-core.ko
insmod $KODIR/drivers/i2c/busses/i2c-designware-platform.ko
insmod $KODIR/drivers/i2c/i2c-mux.ko
insmod $KODIR/drivers/i2c/i2c-dev.ko

insmod $KHDIR/camsys/vpf/hobot_vio_common.ko

insmod $KHDIR/camsys/pym-jplus/hobot_pym_jplus.ko
insmod $KHDIR/camsys/vin_node/hobot_vin_vnode.ko
insmod $KHDIR/camsys/j6_cim/hobot_cim.ko

insmod $KHDIR/camsys/mipi/hobot_mipiphy.ko
insmod $KHDIR/camsys/mipi/hobot_mipicsi.ko
insmod $KHDIR/camsys/mipi/hobot_mipidbg.ko
insmod $KHDIR/camsys/vcon/hobot_vin_vcon.ko
insmod $KHDIR/camsys/sensor/hobot_sensor.ko
insmod $KHDIR/camsys/deserial/hobot_deserial.ko
insmod $KHDIR/camsys/lpwm_j6/hobot_lpwm.ko

insmod $KHDIR/camsys/isp/hobot_isp.ko
insmod $KHDIR/camsys/ynr/hobot_ynr.ko
insmod $KHDIR/camsys/stitch/hobot_stitch.ko
insmod $KHDIR/camsys/gdc/hobot_gdc.ko

echo 4 4 1 7 >/proc/sys/kernel/printk

echo end install vps ko
