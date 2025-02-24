#$(warning KERNELRELEASE=$(KERNELRELEASE))

ifneq ($(KERNELRELEASE),)
obj-m := j6x_clk_pm_test.o
else

.PHONY: build install clean

KERNELDIR ?= ${OUTPUT_BUILD_DIR}/kernel

PWD = $(shell pwd)

OBJECT = ${PWD}/j6x_clk_pm_test.ko

build:
	$(Q)$(MAKE) -C $(KERNELDIR) M=$(PWD) modules

clean :
	$(Q)$(MAKE) -C $(KERNELDIR) M=$(PWD) clean

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S15_Power/S15E01/j6x_clk_pm_test/
	install -m 0644 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S15_Power/S15E01/j6x_clk_pm_test/

endif
