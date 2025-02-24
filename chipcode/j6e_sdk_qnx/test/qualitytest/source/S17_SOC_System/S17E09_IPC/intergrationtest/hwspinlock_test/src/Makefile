MODULE_NAME := hb_hwspinlock_test

SRC_DIR ?= $(shell pwd)
ccflags-y += -I${srctree}/include/
ccflags-y += -I${OUTPUT_BUILD_DIR}/../../../hobot-drivers/rpmsg/
ccflags-y += -I${OUTPUT_BUILD_DIR}/../../../hobot-drivers/hwspinlock/os/kernel/
ccflags-y += -DDEBUG

$(MODULE_NAME)-y := testcase_sysfs.o testcase_base.o hwspinlock_test_case.o
obj-m :=$(MODULE_NAME).o
OBJECT = $(MODULE_NAME).ko
TEST_SUITE += run_hwspinlock_test.sh vdsp_hwlock_test.sh hwspinlock_stl_test.sh

.PHONY: build clean install

build:
	$(MAKE) -C ${OUTPUT_BUILD_DIR}/kernel M=$(SRC_DIR) modules

clean:
	$(MAKE) -C ${OUTPUT_BUILD_DIR}/kernel M=$(SRC_DIR) clean

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/hwspinlock_test/bin/
	install -m 0644 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/hwspinlock_test/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/hwspinlock_test/testsuite/
	install -m 0755 ${TEST_SUITE} ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/hwspinlock_test/testsuite/
