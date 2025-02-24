OUT_DIR = ${MODULE_OUT_DIR}/ion_test

obj-m :=hobot_ion_test.o

SRC_DIR ?= $(shell pwd)

SH_FILE = ./install_ko.sh ./hobot_ion_test.sh

KERNEL_DIR := ${OUTPUT_BUILD_DIR}/kernel

ccflags-y += -I$(srctree)/../hobot-drivers/ion/

OBJECT = ${OUT_DIR}/hobot_ion_test.ko

.PHONY: build clean install

build:
	$(MAKE) -C $(KERNEL_DIR) M=$(SRC_DIR) modules
	mkdir -p ${OUT_DIR}
	mv -f *.ko *.o *.mod .*.cmd *.mod.c *.symvers modul* ${OUT_DIR}

clean:
	$(MAKE) -C $(KERNEL_DIR) M=$(SRC_DIR) clean

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E04_Memory_Management/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E04_Memory_Management/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E04_Memory_Management/testsuite/
	install -m 0755 ${SH_FILE} ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E04_Memory_Management/testsuite/
