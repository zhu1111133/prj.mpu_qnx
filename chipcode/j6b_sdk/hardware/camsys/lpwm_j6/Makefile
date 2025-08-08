obj-$(CONFIG_HOBOT_LPWM) += hobot_lpwm.o
hobot_lpwm-objs := hobot_lpwm_dev_linux.o hobot_lpwm_hw_reg.o hobot_lpwm_ops.o hobot_lpwm_ops_linux.o

obj-$(CONFIG_HOBOT_LPWM_STL) += hobot_lpwm_stl.o

ccflags-y += -I$(srctree)/../hobot-drivers/camsys/vpf/
ccflags-y += -I$(srctree)/../hobot-drivers/camsys/vin_node/
ccflags-y += -I$(srctree)/../hobot-drivers/camsys/j6_cim/
ccflags-y += -I$(srctree)/../hobot-drivers/osal/linux/inc/
ccflags-y += -I$(srctree)/../hobot-drivers/ion/
ccflags-y += -I$(srctree)/../hobot-drivers/smmu/

ifeq ($(CONFIG_HOBOT_GCOV_AVIO),y)
GCOV_PROFILE := y
endif

OUT_DIR := ${OUTPUT_BUILD_DIR}/kernel

all:
	make -C $(OUT_DIR) M=$(PWD) modules

clean:
	make -C $(OUT_DIR) M=$(PWD) clean
