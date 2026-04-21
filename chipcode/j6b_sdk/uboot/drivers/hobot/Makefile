# -*- coding:utf-8 -*-

ccflags-y +=-Idrivers/mailbox/ipc/common

# hobot_ipc_test-y += ipc_test/hb-ipc-test.o
# hobot_ipc_test-y += ipc_test/ipc-test-cfg.o
ifndef CONFIG_SPL_BUILD
obj-$(CONFIG_HOBOT_ADC_BTYPE) += adc_btype.o

#obj-y += adc_btype.o
obj-$(CONFIG_HB_REBOOT_MODE) += hb-reboot-mode-ctrl.o
obj-$(CONFIG_HB_REBOOT_REASON) += hb-reboot-reason-ctrl.o
obj-$(CONFIG_HB_POWER_TEST) += hb-power-test.o
obj-$(CONFIG_HB_SCMI_CONTROL) += hb-scmi-control.o
# obj-$(CONFIG_HB_IPC_TEST) += hobot_ipc_test.o
endif