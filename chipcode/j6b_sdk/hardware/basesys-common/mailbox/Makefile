ifdef KERNEL_VER
# SPDX-License-Identifier: GPL-2.0
#
# Makefile for Hobot SIGI mailbox drivers
#
ccflags-y += -I${srctree}/include/
else
LIST=CPU mailbox
EXCLUDE_OBJS=hb_mbox.o
ifndef QRECURSE
QRECURSE=recurse.mk
ifdef QCONFIG
QRDIR=$(dir $(QCONFIG))
endif
endif
include $(QRDIR)$(QRECURSE)
endif
