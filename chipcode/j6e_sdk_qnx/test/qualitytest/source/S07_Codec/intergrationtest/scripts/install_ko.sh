#!/bin/bash
echo begin install codec ko

KODIR=/usr/lib/modules/$(uname -r)/kernel
KHDIR=/usr/lib/modules/$(uname -r)/hobot-drivers

insmod $KHDIR/smmu/arm_smmu_v3.ko

echo start install jpu+vpu
insmod $KHDIR/videosys/videosys/hobot_videosys.ko
insmod $KHDIR/videosys/vpu/hobot_vpu.ko
insmod $KHDIR/videosys/jpg/hobot_jpu.ko
echo end install jpu+vpu

echo 4 4 1 7 >/proc/sys/kernel/printk

echo end install codec ko
