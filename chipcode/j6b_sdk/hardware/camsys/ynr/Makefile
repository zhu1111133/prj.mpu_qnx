#
## Makefile for the Linux Kernel PYM specific device drivers.
#
ifeq ($(OUTPUT_BUILD_DIR),)
#J5
INC_DIR := $(srctree)/drivers/media/platform/hobot
OUT_DIR := ${OUT_BUILD_KERNEL_DIR}
ccflags-y += -I$(srctree)/drivers/media/platform/hobot/osal/linux/inc/
else
#j6
INC_DIR := $(srctree)/../hobot-drivers/camsys
OUT_DIR := ${OUTPUT_BUILD_DIR}/kernel
ccflags-y += -I$(srctree)/../hobot-drivers/osal/linux/inc/
ccflags-y += -I$(srctree)/../hobot-drivers/ion/
ccflags-y += -I$(srctree)/../hobot-drivers/smmu/
endif

obj-$(CONFIG_HOBOT_YNR) += hobot_ynr.o
hobot_ynr-objs := hobot_dev_ynr.o hobot_ynr_ops.o hobot_ynr_hw_reg.o hobot_ynr_tool_ctrl.o
ccflags-y += -I$(INC_DIR)/vpf/


ccflags-y += -D _LINUX_KERNEL_MODE
ifeq ($(CONFIG_HOBOT_GCOV_AVIO),y)
	GCOV_PROFILE := y
endif

all: FORCE
	        make -C $(OUT_DIR) M=$(PWD) modules -j${N}

clean: FORCE
	        make -C $(OUT_DIR) M=$(PWD) clean -j${N}

FORCE:
