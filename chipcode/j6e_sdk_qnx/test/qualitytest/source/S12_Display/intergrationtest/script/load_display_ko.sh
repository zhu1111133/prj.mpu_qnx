#!/bin/bash

HBDRV_DIR=/usr/lib/modules/6.1.12-rt*/hobot-drivers/
DRMDRV_DIR=/usr/lib/modules/6.1.12-rt*/kernel/drivers/gpu/drm/
FBDRV_DIR=/usr/lib/modules/6.1.12-rt*/kernel/drivers/video/fbdev/core/
SYSMMU_TEST_DIR=/app/testcase/S17_SOC_System/S17E08_SMMU/bin/

#sysmmu
insmod ${HBDRV_DIR}/smmu/arm_smmu_v3.ko
insmod ${SYSMMU_TEST_DIR}/hobot_smmu_test.ko

#display
insmod ${FBDRV_DIR}/cfbcopyarea.ko
insmod ${FBDRV_DIR}/cfbfillrect.ko
insmod ${FBDRV_DIR}/cfbimgblt.ko
insmod ${FBDRV_DIR}/fb_sys_fops.ko
insmod ${FBDRV_DIR}/syscopyarea.ko
insmod ${FBDRV_DIR}/sysfillrect.ko
insmod ${FBDRV_DIR}/sysimgblt.ko
insmod ${FBDRV_DIR}/fb.ko
insmod ${HBDRV_DIR}/camsys/vpf/hobot_vio_common.ko
insmod ${HBDRV_DIR}/ide/hobot_ide_wrapper.ko
insmod ${DRMDRV_DIR}/drm_kms_helper.ko
insmod ${HBDRV_DIR}/ide/hobot_idu_drm.ko
insmod ${HBDRV_DIR}/camsys/idu/hobot_idu_vnode.ko