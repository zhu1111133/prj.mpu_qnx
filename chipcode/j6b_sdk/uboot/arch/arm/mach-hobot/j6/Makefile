# SPDX-License-Identifier: GPL-2.0+
#
# Copyright (C) 2022 Horizon Robotics Co,.Ltd.

ccflags-y +=-Iarch/arm/mach-hobot/j6/include
obj-y	+= lowlevel_init.o
obj-$(CONFIG_OPTEE) += hobot_efuse.o
obj-$(CONFIG_HB_HW_CONFIG_DTB) += hb_ofnode.o
ifndef CONFIG_SPL_BUILD
obj-y   += hobot_reboot.o
obj-y   += hb_boot_reason.o
endif

ifneq ($(UBOOT_DDR_8GB_VERSION),)
	ccflags-y += -DUBOOT_DDR_8GB_VERSION
endif

ifdef CONFIG_HOBOT_J6P
obj-y	+= j6p.o
obj-y	+= j6p_board.o
obj-y	+= j6p_fdt_setup.o
obj-y	+= j6p_boot_info.o
obj-y   += hb_memdump.o
endif

ifdef CONFIG_HOBOT_J6E
obj-y	+= j6e.o
obj-y	+= j6e_board.o
obj-y	+= j6x_board.o
obj-y	+= fdt_setup.o
obj-y	+= boot_info.o
obj-y   += hb_memdump.o
endif

ifdef CONFIG_HOBOT_J6B
obj-y	+= j6b.o
obj-y	+= j6b_board.o
obj-y	+= j6b_fdt_setup.o
obj-y	+= j6b_boot_info.o
obj-y   += hb_memdump.o
obj-y   += hobot_mmap.o
endif

ifdef CONFIG_HB_SEC_ENHANCE
obj-y	+= hb_sec_enhance.o
endif
