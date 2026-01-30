# SPDX-License-Identifier: GPL-2.0
#
# Makefile for Hobot SIGI mailbox drivers
#

ccflags-y += -I${srctree}/include/ -I${srctree}/drivers/hwspinlock/
ccflags-y += -I${srctree}/../hobot-drivers/hwspinlock/common/
ccflags-y += -DDEBUG
obj-$(CONFIG_HWSPINLOCK_HOBOT)	+= os/kernel/hb_hwspinlock.o

obj-m +=  os/kernel/hb_hwspinlock.o

all: FORCE
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) modules

clean:
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) clean

FORCE:
