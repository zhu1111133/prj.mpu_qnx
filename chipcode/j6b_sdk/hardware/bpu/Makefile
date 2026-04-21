ifneq ($(KERNEL_VER),)
subdir-ccflags-y  += -I$(srctree)/../hobot-drivers/osal/linux/inc/ -I$(srctree)/../hobot-drivers/bpu \
		-I$(srctree)/../hobot-drivers/ion -I$(srctree)/../hobot-drivers/mailbox/ipc/os/	\
		-I$(srctree)/../hobot-drivers/include/linux/
obj-$(CONFIG_BPU)		+= bpu_framework.o
# bpu_framework-objs		:=  bpu_drv.o bpu_ctrl.o bpu_ctrl_linux.o bpu_drv_linux.o \

bpu_framework-objs		:=  bpu_drv.o bpu_ctrl.o \
							bpu_debug.o bpu_prio.o \
							bpu_sched.o bpu_stat.o \
							bpu_iova.o utils/mempool.o 
# bpu_cores-y := bpu_core.o bpu_core_linux.o bpu_core_hp_linux.o
bpu_cores-y := bpu_core.o bpu_core_hp.o
obj-$(CONFIG_BPU_CORE)	+= bpu_cores.o

obj-$(CONFIG_BPU_HW_IO)	+= hw_io/
ccflags-y +=  -I$(srctree)/../hobot-drivers/osal/linux/inc/ -I$(srctree)/../hobot-drivers/ion

ifneq ($(CONFIG_BPU_STL),)
obj-y += stl/
endif

all: FORCE
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) modules

clean:
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) clean

FORCE:
else

LIST=BPU
BPULIST=aarch64 stl main
# EXCLUDE_OBJS=bpu_core_hp_linux.o bpu_core_linux.o bpu_debug_linux.o bpu_drv_linux.o bpu_ctrl_linux.o
# EXCLUDE_OBJS += bpu_fw_load_linux.o bpu_hw_io_linux.o
EXCLUDE_OBJS += hb_mbox.o
EXCLUDE_OBJS += bpu_iova.o
ifndef QRECURSE
QRECURSE=recurse.mk
ifdef QCONFIG
QRDIR=$(dir $(QCONFIG))
endif
endif
include $(QRDIR)$(QRECURSE)
endif
