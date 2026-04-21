# SPDX-License-Identifier: GPL-2.0
#
# Makefile for Hobot ipcfhal drivers
#

HAL_MODULE_NAME := hobot_ipc_hal

CURRENT_PATH = ${srctree}/../hobot-drivers/mailbox/ipcfhal/

ccflags-y += -I${srctree}/include/
ccflags-y += -I${CURRENT_PATH}/../ipc/common/
ccflags-y += -I${srctree}/../hobot-drivers/osal/linux/inc/

$(HAL_MODULE_NAME)-y := ipc_hal.o

obj-$(CONFIG_HB_IPC_HAL) += $(HAL_MODULE_NAME).o
