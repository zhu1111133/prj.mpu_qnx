OUT_DIR = ${MODULE_OUT_DIR}/module_sig_test

obj-m += module_sig_test.o

KERNELDIR := ${OUTPUT_BUILD_DIR}/kernel

PWD = $(shell pwd)

OBJECT = ${OUT_DIR}/module_sig_test.ko ${OUT_DIR}/module_sig_test.ko_nosig

.PHONY: build install clean

build:
	mkdir -p ${OUT_DIR}
	$(MAKE) -C $(KERNELDIR) src=$(PWD) M=$(OUT_DIR) modules
	cp ${OUT_DIR}/module_sig_test.ko ${OUT_DIR}/module_sig_test.ko_nosig

clean :
	rm -rf ${OUT_DIR}

install: build
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E01_OS/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E01_OS/bin/
