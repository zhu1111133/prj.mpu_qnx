ifneq ($(KERNEL_VER),)
#
# Makefile for the Linux Kernel IPS specific device drivers.
#
subdir-ccflags-y += -I$(srctree)/../hobot-drivers/camsys/vpf/
subdir-ccflags-y += -I$(srctree)/../hobot-drivers/ion/
subdir-ccflags-y += -I$(srctree)/../hobot-drivers/smmu/
subdir-ccflags-y += -I$(srctree)/../hobot-drivers/osal/linux/inc/
subdir-ccflags-y += -I$(srctree)/../hobot-drivers/camsys/sensor/
subdir-ccflags-y += -I$(srctree)/../hobot-drivers/camsys/j6_cim/
subdir-ccflags-y += -I$(srctree)/../hobot-drivers/camsys/ynr/
subdir-ccflags-y += -I$(srctree)/../hobot-drivers/camsys/idu/


obj-$(CONFIG_HOBOT_VIO_JPLUS) += vpf/
obj-$(CONFIG_HOBOT_VIO_JPLUS) += cam_subsys/
obj-$(CONFIG_HOBOT_VIO_JPLUS) += pym-jplus/
obj-$(CONFIG_HOBOT_VIO_JPLUS) += isp/
obj-$(CONFIG_HOBOT_YNR) += ynr/
obj-$(CONFIG_HOBOT_VIO_JPLUS) += stitch/
obj-$(CONFIG_HOBOT_VIO_JPLUS) += vin_node/
obj-$(CONFIG_HOBOT_VIO_JPLUS) += j6_cim/
obj-$(CONFIG_HOBOT_VIO_JPLUS) += vcon/
obj-$(CONFIG_HOBOT_VIO_JPLUS) += gdc/
obj-$(CONFIG_HOBOT_VIO_JPLUS) += sensor/
obj-$(CONFIG_HOBOT_VIO_JPLUS) += deserial/
obj-$(CONFIG_HOBOT_VIO_JPLUS) += lpwm_j6/
obj-$(CONFIG_HOBOT_VIO_JPLUS) += vtrace/
obj-$(CONFIG_HOBOT_VIO_JPLUS) += codec_node/

obj-$(CONFIG_HOBOT_MIPI_CSI) += mipi/
obj-$(CONFIG_HOBOT_VIO_JPLUS) += idu/

ifneq ($(CONFIG_HOBOT_VIO_STL),)
ifeq ($(CONFIG_ARCH_HOBOT_SOC_SIGIE), y)
obj-y += stl/cim_stl/
else
obj-y += stl/cim_stl_v2/
endif
obj-y += stl/gdc_stl/
obj-y += stl/pym_stl/
obj-y += stl/stitch_stl/
obj-y += stl/vio_stl/
obj-y += stl/ynr_stl/
endif
else
include Makefile.qnx
endif
