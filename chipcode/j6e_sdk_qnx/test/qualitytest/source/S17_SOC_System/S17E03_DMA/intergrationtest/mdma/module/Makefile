obj-m :=hobot_mdma_j6_test.o

SRC_DIR ?= $(shell pwd)

KERNEL_DIR := ${OUTPUT_BUILD_DIR}/kernel

ccflags-y += -I$(srctree)/../hobot-drivers/dma/
ccflags-y += -I${srctree}/drivers/dma

OBJECT = ${SRC_DIR}/hobot_mdma_j6_test.ko
subdir-ccflags-$(CONFIG_DMADEVICES_DEBUG)  := -DDEBUG
subdir-ccflags-$(CONFIG_DMADEVICES_VDEBUG) += -DVERBOSE_DEBUG

.PHONY: build clean install

build:
	$(MAKE) -C $(KERNEL_DIR) M=$(SRC_DIR) modules

clean:
	$(MAKE) -C $(KERNEL_DIR) M=$(SRC_DIR) clean

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E03_DMA/bin/
	install -m 0644 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E03_DMA/bin/
