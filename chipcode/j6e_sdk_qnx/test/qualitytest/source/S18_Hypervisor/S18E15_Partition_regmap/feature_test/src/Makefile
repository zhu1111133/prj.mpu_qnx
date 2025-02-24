obj-m += regmap-ipc-sw-test.o regmap-share-sw-test.o
regmap-ipc-sw-test-objs := regmap-common.o regmap-ipc-test.o
regmap-share-sw-test-objs := regmap-common.o regmap-share-test.o

SRC_DIR ?= $(shell pwd)


KERNEL_DIR := $(OUTPUT_BUILD_DIR)/kernel

MODULES = regmap-ipc-sw-test regmap-share-sw-test

OBJECTS = $(foreach module,$(MODULES),$(SRC_DIR)/$(module).ko)

.PHONY: build clean install $(MODULES)

build: $(MODULES)

$(MODULES):
	$(MAKE) -C $(KERNEL_DIR) M=$(SRC_DIR) $(notdir $@).ko

clean:
	$(MAKE) -C $(KERNEL_DIR) M=$(SRC_DIR) clean

install:
	install -d $(TEST_INSTALL_DIR)/testcase/S18_Hypervisor/S18E15_Partition_regmap/bin/
	install -m 0644 $(OBJECTS) $(TEST_INSTALL_DIR)/testcase/S18_Hypervisor/S18E15_Partition_regmap/bin/
