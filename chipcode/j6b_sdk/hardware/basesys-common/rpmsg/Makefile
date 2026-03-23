# SPDX-License-Identifier: GPL-2.0
#
# Makefile for Hobot RPMSG drivers
#

ccflags-y += -I${srctree}/include/ -I${srctree}/drivers/rpmsg/
ccflags-y += -I${srctree}/../hobot-drivers/osal/linux/inc/

obj-$(CONFIG_RPMSG_HOBOT_CHAR)	+= hobot_rpmsg_char.o

obj-m += hobot_rpmsg_char.o

all: FORCE
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) modules

clean:
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) clean

FORCE:
