CURRENT_PATH = ${srctree}/../hobot-drivers/bpu/
ccflags-y += -I${CURRENT_PATH}/../mailbox/ipc/common/
ccflags-y +=  -I$(srctree)/../hobot-drivers/osal/linux/inc/

ifeq ($(CONFIG_J6_BPU),y)
bpu_hw_io_j6-y := bpu_hw_io.o bpu_hw_io_linux.o bpu_fw_load.o bpu_fw_load_linux.o utils/mempool.o message/protobuf-c/protobuf-c.o message/bpu_message.pb-c.o
obj-$(CONFIG_BPU_HW_IO)	+= bpu_hw_io_j6.o
endif

ifeq ($(CONFIG_HOBOT_GCOV_AVIO),y)
GCOV_PROFILE := y
endif
