obj-m += hobot_cim_stl.o

ccflags-y += -I$(srctree)/../hobot-drivers/camsys/j6_cim/
ccflags-y += -I$(srctree)/../hobot-drivers/camsys/vin_node/
ccflags-y += -I$(srctree)/../hobot-drivers/camsys/vpf/
ccflags-y += -I$(srctree)/../hobot-drivers/osal/linux/inc/
ccflags-y += -I$(srctree)/../hobot-drivers/ion/
ccflags-y += -I$(srctree)/../hobot-drivers/smmu/

ccflags-y += -D _LINUX_KERNEL_MODE -g
ifeq ($(CONFIG_HOBOT_GCOV_AVIO),y)
GCOV_PROFILE := y
endif

all: FORCE
	make -j32 -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) modules

clean:
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) clean

FORCE:
