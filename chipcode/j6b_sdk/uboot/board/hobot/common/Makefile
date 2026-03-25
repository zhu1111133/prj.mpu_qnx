# SPDX-License-Identifier: GPL-2.0+
obj-$(CONFIG_SYS_MTDPARTS_RUNTIME) += hobot_mtdparts.o

ifdef CONFIG_SPL_BUILD

ifdef CONFIG_HOBOT_J6E
obj-y	+= spl.o
obj-y	+= ddr_sample_code.o
obj-y	+= hobot_reboot_parser.o
endif

ifdef CONFIG_HOBOT_J6P
obj-y	+= j6p_spl.o
obj-y	+= ddr_sample_code.o
obj-y	+= hobot_reboot_parser.o
endif

ifdef CONFIG_HOBOT_J6B
obj-y	+= j6b_spl.o
obj-y	+= hobot_pym.o
obj-y	+= hobot_ddr.o
obj-y	+= hobot_reboot_parser.o
endif

endif
