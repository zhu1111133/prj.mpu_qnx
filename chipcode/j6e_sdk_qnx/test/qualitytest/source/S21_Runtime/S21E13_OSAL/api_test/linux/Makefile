# SPDX-License-Identifier: GPL-2.0
#
OUT_DIR = ${MODULE_OUT_DIR}/api_test/linux

osal_test-y :=  osal_linux_test.o   \
					../osal_test_alloc.o   \
					../osal_test_atomic.o  \
					../osal_test_bitops.o  \
					../osal_test_complete.o\
					../osal_test_debug.o   \
					../osal_test_fifo.o    \
					../osal_test_io.o      \
					../osal_test_list.o    \
					../osal_test_lock.o    \
					../osal_test_thread.o  \
					../osal_test_time.o	\
					../osal_test_sem.o		\
					../osal_test_waitqueue.o

obj-m = osal_test.o

ifeq ($(TARGET_PROJECT), j5series)
OUTPUT_BUILD_DIR=${TARGET_OUT_DIR}/build/
ccflags-y += -I.../hobot-drivers/osal/linux/inc -D__LINUX__
else
ccflags-y += -I${SRC_KERNEL_DIR}/../hobot-drivers/osal/linux/inc -D__LINUX__
endif

ifeq ($(CONFIG_HOBOT_GCOV_BASE),y)
GCOV_PROFILE := y
endif

PWD = $(shell pwd)

TEST_KO = osal_test.ko
TEST_SCRIPT = osal_test.sh

.PHONY: build install clean


build:
	$(Q)make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) modules

clean:
	$(Q)make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) clean
	$(Q)rm -f ../*.o  ../.*.cmd

install: build
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E13_OSAL/bin/
	install -m 0644 ${TEST_KO} ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E13_OSAL/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E13_OSAL/testsuit/
	install -m 0755 ${TEST_SCRIPT} ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E13_OSAL/testsuit/
