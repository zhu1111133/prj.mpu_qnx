#$(warning KERNELRELEASE=$(KERNELRELEASE))

ifneq ($(KERNELRELEASE),)
ccflags-y += -I$(srctree)/../kernel/drivers/firmware/arm_scmi
obj-m := j6x_scmi_test.o
else

.PHONY: build install clean

KERNELDIR ?= ${OUTPUT_BUILD_DIR}/kernel


PWD = $(shell pwd)

OBJECT = ${PWD}/j6x_scmi_test.ko

build:
	$(Q)$(MAKE) V=1 -C $(KERNELDIR) M=$(PWD) modules

clean :
	$(Q)$(MAKE) -C $(KERNELDIR) M=$(PWD) clean

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S15_Power/S15E01/j6x_scmi_test/
	install -m 0644 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S15_Power/S15E01/j6x_scmi_test/

endif
