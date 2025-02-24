#MODULE_NAME := hb_eth_test

SRC_DIR ?= $(shell pwd)
#ccflags-y += -I${srctree}/include/
#ccflags-y += -I${OUTPUT_BUILD_DIR}/../../../hobot-drivers/mailbox/ipc/common/
#ccflags-y += -DDEBUG

#$(MODULE_NAME)-y := testcase_sysfs.o testcase_base.o ipc_test_case.o ipc-test-cfg.o
#obj-m :=$(MODULE_NAME).o
#OBJECT = $(MODULE_NAME).ko
TEST_SUITE += ../testsuite/*

.PHONY: build clean install

build:
	#$(MAKE) -C ${OUTPUT_BUILD_DIR}/kernel M=$(SRC_DIR) modules
	echo "eth test build"

clean:
	#$(MAKE) -C ${OUTPUT_BUILD_DIR}/kernel M=$(SRC_DIR) clean
	echo "eth clean"

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S13_HSIS/S13E02_Ethernet/intergrationtest/testsuite/
	install -m 0755 ${TEST_SUITE} ${TEST_INSTALL_DIR}/testcase/S13_HSIS/S13E02_Ethernet/intergrationtest/testsuite/
