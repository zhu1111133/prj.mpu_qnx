# SPDX-License-Identifier: GPL-2.0
#
# Makefile for Hobot ipc base share memory drivers
#

ifneq ($(KERNEL_VER),)
obj-$(CONFIG_REGMAP_IPC) += regmap-ipc.o
obj-$(CONFIG_REGMAP_TEE) += regmap-tee.o
regmap-ipc-objs := regmap-ipc-drv.o

ccflags-y += -I$(srctree)/../hobot-drivers/osal/linux/inc/
ccflags-y += -I$(srctree)/../hobot-drivers/mailbox/ipc/common/
ccflags-y += -I${srctree}/drivers/base/regmap/
ccflags-y += -D _LINUX_KERNEL_MODE
EXTRA_CFLAGS = -g


all: FORCE
	make -C $(OUT_DIR) M=$(PWD) modules

clean: FORCE
	make -C $(OUT_DIR) M=$(PWD) clean

FORCE:
else
include Makefile.qnx
endif
