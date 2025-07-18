# SPDX-License-Identifier: GPL-2.0
#
# Makefile for Hobot mailbox drivers
#

CURRENT_PATH = ${srctree}/../hobot-drivers/mailbox/mbox/

ccflags-y += -I${srctree}/include/ -I${srctree}/drivers/mailbox
ccflags-y += -I${CURRENT_PATH}/common/
ccflags-y += -I${CURRENT_PATH}/os/kernel/
ccflags-y += -I${CURRENT_PATH}/platform/cpusys/
ccflags-y += -I${srctree}/../hobot-drivers/osal/linux/inc/
# ccflags-y += -DDEBUG

hobot_mbox-y := common/mbox_common.o os/kernel/mbox_os.o
obj-$(CONFIG_HB_MBOX_PL320)	+= hobot_mbox.o
