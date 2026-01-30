ifdef CONFIG_HOBOT_VDSP

# SPDX-License-Identifier: GPL-2.0
#
# Hobot VDSP Acore Drivers
#
ccflags-y += -I$(srctree)/../hobot-drivers/remoteproc
ccflags-y += -I$(srctree)/../hobot-drivers/osal/linux/inc
subdir-ccflags-y += -I$(srctree)/../hobot-drivers/ion/
subdir-ccflags-y += -I$(srctree)/../hobot-drivers/smmu/
subdir-ccflags-y += -I$(srctree)/../hobot-drivers/rpmsg
subdir-ccflags-y += -I$(srctree)/../hobot-drivers/mailbox/ipc/common
subdir-ccflags-y += -I$(srctree)/../hobot-drivers/mailbox/ipcfhal

obj-$(CONFIG_HOBOT_VDSP) += hobot_vdsp.o
hobot_vdsp-objs += hobot_vdsp_dev.o
hobot_vdsp-objs += hobot_vdsp_sys.o

all: FORCE
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) modules

clean:
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) clean

FORCE:

else

all:
clean:
install:

endif
