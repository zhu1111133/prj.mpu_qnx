# SPDX-License-Identifier: GPL-2.0
#
# Copyright (c) 2016, NVIDIA CORPORATION.
#

ccflags-y +=-Idrivers/mailbox/ipc/common
ccflags-y +=-Idrivers/mailbox/ipc/os/
# ccflags-y +=-Idrivers/mailbox/ipc/os/uboot
# ccflags-y +=-Idrivers/mailbox/ipc/platform/uboot
ccflags-y +=-Idrivers/mailbox/mbox/common
ccflags-y +=-Idrivers/mailbox/mbox/os/uboot
ccflags-y += -DIPC_UBOOT
ccflags-y += -DIPC_UBOOT_DCACHE
# ccflags-y += -DDEBUG

hobot_mbox-y := mbox/common/mbox_common.o mbox/os/uboot/mbox_os.o
hobot_ipc-y += ipc/common/hb_ipc.o
hobot_ipc-y += ipc/common/ipc_queue.o
hobot_ipc-y += ipc/common/ipc_shm.o
hobot_ipc-y += ipc/os/ipc_os.o
# hobot_ipc-y += ipc/os/uboot/ipc_os.o

obj-$(CONFIG_$(SPL_)DM_MAILBOX) += mailbox-uclass.o
obj-$(CONFIG_APPLE_MBOX) += apple-mbox.o
obj-$(CONFIG_SANDBOX_MBOX) += sandbox-mbox.o
obj-$(CONFIG_SANDBOX_MBOX) += sandbox-mbox-test.o
obj-$(CONFIG_STM32_IPCC) += stm32-ipcc.o
obj-$(CONFIG_TEGRA_HSP) += tegra-hsp.o
obj-$(CONFIG_K3_SEC_PROXY) += k3-sec-proxy.o
obj-$(CONFIG_ZYNQMP_IPI) += zynqmp-ipi.o
obj-$(CONFIG_J6X_SCMI_IPC) += j6x-scmi-ipc.o
obj-$(CONFIG_HB_MBOX_PL320) += hobot_mbox.o
obj-$(CONFIG_HB_IPC_SHM) += hobot_ipc.o
