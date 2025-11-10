ifneq ($(KERNEL_VER),)
# SPDX-License-Identifier: GPL-2.0
#
# Makefile for Hobot fusa controller drivers
#
ccflags-y += -I${srctree}/include/
ccflags-y += -I${srctree}/drivers/fusa
subdir-ccflags-y += -I$(srctree)/../hobot-drivers/osal/linux/inc/
subdir-ccflags-y += -I$(srctree)/../hobot-drivers

obj-$(CONFIG_HOBOT_DIAG_FUSA) += diag/
obj-$(CONFIG_HOBOT_DIAG_FUSA) += stl/
obj-$(CONFIG_HOBOT_FCHM_FUSA) += fchm/
obj-$(CONFIG_HOBOT_DIAG_FUSA) += test/
#obj-$(CONFIG_HOBOT_DIAG_FUSA) += sample/
obj-$(CONFIG_HOBOT_DIAG_FUSA) += hb_fusa_regmap/
obj-$(CONFIG_HOBOT_HEART_FUSA) += acore_heart/
obj-$(CONFIG_HOBOT_UIO_FUSA) += hb_uio/

ifeq ($(CONFIG_HOBOT_GCOV_BASE),y)
GCOV_PROFILE := y
endif

all: FORCE
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) modules

clean:
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) clean

FORCE:

else
include Makefile.qnx
endif