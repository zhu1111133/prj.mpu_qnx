ifneq ($(KERNEL_VER),)

# SPDX-License-Identifier: GPL-2.0
#
# Hobot VDSP Remotrproc Drivers
#
ccflags-y += -I${srctree}/include/
ccflags-y += -I${srctree}/drivers/remoteproc
subdir-ccflags-y += -I$(srctree)/../hobot-drivers/rpmsg
subdir-ccflags-y += -I$(srctree)/../hobot-drivers/mailbox/mbox/platform/cpusys/
subdir-ccflags-y += -I$(srctree)/../hobot-drivers/interrupt
subdir-ccflags-y += -I$(srctree)/../hobot-drivers
subdir-ccflags-y += -I${srctree}/../hobot-drivers/osal/linux/inc/
subdir-ccflags-y += -I${srctree}/../hobot-drivers/hwspinlock/os/kernel/

obj-$(CONFIG_HOBOT_REMOTEPROC) += hobot_remoteproc.o
obj-$(CONFIG_HOBOT_MCU_REMOTEPROC) += hobot_mcu_remoteproc.o

all: FORCE
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) modules

clean:
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) clean

FORCE:

else

ifndef QRECURSE
QRECURSE=recurse.mk
ifdef QCONFIG
QRDIR=$(dir $(QCONFIG))
endif
endif
include $(QRDIR)$(QRECURSE)

endif
