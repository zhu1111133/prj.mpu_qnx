# SPDX-License-Identifier: GPL-2.0
#
# Makefile for Hobot ipc base share memory drivers
#

MODULE_NAME := hobot_ipc

CURRENT_PATH = ${srctree}/../hobot-drivers/mailbox/ipc/

ccflags-y += -I${srctree}/include/
ccflags-y += -I${CURRENT_PATH}/common/
ccflags-y += -I${CURRENT_PATH}/os/
ccflags-y += -I${CURRENT_PATH}/../mbox/platform/cpusys/
ccflags-y += -I${CURRENT_PATH}/../../osal/linux/inc/

# ccflags-y += -DDEBUG
ccflags-y += -DIPC_LINUX_KERNEL=1
ccflags-y += -DIPC_SHM_INS_MUTEX
ccflags-y += -DIPC_SHM_CHN_MUTEX

$(MODULE_NAME)-y += common/ipc_shm.o common/ipc_queue.o common/hb_ipc.o
$(MODULE_NAME)-y += os/ipc_os.o

obj-$(CONFIG_HB_IPC_SHM) += $(MODULE_NAME).o
