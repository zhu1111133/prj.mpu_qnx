#$(warning KERNELRELEASE=$(KERNELRELEASE))

ifneq ($(KERNELRELEASE),)
    obj-m := bl31_test.o
else

.PHONY: build install clean

KERNELDIR ?= ${OUTPUT_BUILD_DIR}/kernel

PWD = $(shell pwd)

OBJECT = ${PWD}/bl31_test.ko

build:
	$(Q)$(MAKE) -C $(KERNELDIR) M=$(PWD) modules

clean :
	$(Q)$(MAKE) -C $(KERNELDIR) M=$(PWD) clean

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S02_Boot_Update/S02E01_BL31/bin/
	install -m 0644 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S02_Boot_Update/S02E01_BL31/bin/

endif
