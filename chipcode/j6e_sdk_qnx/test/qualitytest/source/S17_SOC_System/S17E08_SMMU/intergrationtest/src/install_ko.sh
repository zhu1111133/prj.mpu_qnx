#!/bin/bash

insmod /usr/lib/modules/6.1.12-rt7*/hobot-drivers/smmu/arm_smmu_v3.ko
insmod /usr/lib/modules/6.1.12-rt7*/hobot-drivers/dma/hobot-mdmac/hobot_mdmac.ko
insmod /app/testcase/S17_SOC_System/S17E08_SMMU/bin/hobot_smmu_test.ko

