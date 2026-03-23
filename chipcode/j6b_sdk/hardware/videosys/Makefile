ifneq ($(KERNEL_VER),)

subdir-ccflags-y += -I$(srctree)/../hobot-drivers/ion/

ifdef CONFIG_HOBOT_IOMMU
subdir-ccflags-y += -I$(srctree)/../hobot-drivers/smmu/
else ifdef CONFIG_VS_LITE_MMU
subdir-ccflags-y += -I$(srctree)/../hobot-drivers/iommu/
endif

subdir-ccflags-y += -I$(srctree)/../hobot-drivers/osal/linux/inc/

obj-$(CONFIG_HOBOT_VIDEOSYS) += videosys/
obj-$(CONFIG_VIDEO_HOBOTC_VPU) += vpu/
obj-$(CONFIG_VIDEO_HOBOTC_JPU) += jpg/

else  # __QNX__

include Makefile.qnx

endif
