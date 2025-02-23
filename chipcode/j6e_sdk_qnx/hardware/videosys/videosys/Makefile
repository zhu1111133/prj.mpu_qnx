# Makefile for the video sys device drivers.

obj-$(CONFIG_HOBOT_VIDEOSYS) := hobot_videosys.o
hobot_videosys-objs := hobot_videosys_dev.o hobot_videosys_hw_reg.o videosys_hw_common_api.o

ccflags-y += -I$(srctree)/../hobot-drivers/osal/linux/inc/
ccflags-y += -D _LINUX_KERNEL_MODE
ifeq ($(CONFIG_HOBOT_GCOV_AVIO),y)
GCOV_PROFILE := y
endif

all: FORCE
	make -C $(OUT_DIR) M=$(PWD) modules

clean: FORCE
	make -C $(OUT_DIR) M=$(PWD) clean

FORCE: