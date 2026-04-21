
obj-$(CONFIG_HOBOT_IDU_STL) += hb_idu_stl_drv.o
obj-$(CONFIG_HOBOT_MIPI_CSI_TX_STL) += hb_mipi_csi_tx_stl_drv.o
obj-$(CONFIG_HOBOT_MIPI_DSI_STL) += hb_mipi_dsi_stl_drv.o
# ccflags-y += -D _LINUX_KERNEL_MODE
ifneq ($(CONFIG_HOBOT_IDU_STL),)
ccflags-y += -I $(srctree)/../hobot-drivers/ide/idu
ccflags-y += -I $(srctree)/../hobot-drivers/ide/idu/hardware/
ccflags-y += -I $(srctree)/../hobot-drivers/ide/ide
ccflags-y += -I $(srctree)/../hobot-drivers/ide/ide/hardware
endif

ifneq ($(CONFIG_HOBOT_MIPI_CSI_TX_STL),)
ccflags-y += -I $(srctree)/../hobot-drivers/ide/mipi-csi-tx/
ccflags-y += -I $(srctree)/../hobot-drivers/ide/mipi-csi-tx/hardware
ccflags-y += -I $(srctree)/../hobot-drivers/ide/mipi-tx-dphy/
ccflags-y += -I $(srctree)/../hobot-drivers/ide/ide
ccflags-y += -I $(srctree)/../hobot-drivers/ide/ide/hardware
endif

ifneq ($(CONFIG_HOBOT_MIPI_DSI_STL),)
ccflags-y += -I $(srctree)/../hobot-drivers/ide/mipi-dsi/
ccflags-y += -I $(srctree)/../hobot-drivers/ide/mipi-dsi/hardware
ccflags-y += -I $(srctree)/../hobot-drivers/ide/mipi-tx-dphy/
ccflags-y += -I $(srctree)/../hobot-drivers/ide/ide
ccflags-y += -I $(srctree)/../hobot-drivers/ide/ide/hardware
endif
ccflags-y += -I $(srctree)/../hobot-drivers/osal/linux/inc

KDIR=${srctree}
default:
	CROSS_COMPILE=${CROSS_COMPILE} make ARCH=${ARCH} -C $(KDIR) M=$(PWD) modules

clean:
	CROSS_COMPILE=${CROSS_COMPILE} make ARCH=${ARCH} -C $(KDIR) M=$(PWD) clean

ifeq ($(CONFIG_HOBOT_GCOV_AVIO),y)
GCOV_PROFILE := y
endif