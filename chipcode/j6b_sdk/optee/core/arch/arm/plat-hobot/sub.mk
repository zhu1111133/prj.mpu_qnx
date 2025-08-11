global-incdirs-y += .
#global-incdirs-y += ../../../pta/hobot
srcs-y += main.c
srcs-y += j6x_core_pos_a64.S
subdirs-$(CFG_SIGI_PM) += pm
subdirs-$(CFG_OPTEELOG) += log
