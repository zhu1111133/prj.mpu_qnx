#$(warning KERNELRELEASE=$(KERNELRELEASE))
SUB_MODULE_OUT_DIR = ${MODULE_OUT_DIR}/ramdump_test
export SUB_MODULE_OUT_DIR

ifneq ($(KERNELRELEASE),)
    obj-m := ramdump_helper.o
else

.PHONY: build install clean

KERNELDIR ?= ${OUTPUT_BUILD_DIR}/kernel

PWD = $(shell pwd)

OBJECT = ${PWD}/ramdump_helper.ko

build:
	$(Q)$(MAKE) -C $(KERNELDIR) M=$(PWD) modules
	$(Q)$(MAKE) build -C test

clean :
	$(Q)$(MAKE) -C $(KERNELDIR) M=$(PWD) clean
	$(Q)$(MAKE) clean -C test

install: build
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S02_Boot_Update/S02E01_BL31/bin/
	install -m 0644 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S02_Boot_Update/S02E01_BL31/bin/

	$(Q)$(MAKE) install -C test

endif


