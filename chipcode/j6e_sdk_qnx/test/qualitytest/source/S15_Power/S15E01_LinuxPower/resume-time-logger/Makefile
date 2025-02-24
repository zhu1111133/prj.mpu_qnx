#$(warning KERNELRELEASE=$(KERNELRELEASE))

ifneq ($(KERNELRELEASE),)
obj-m := resume-time-logger.o
else

.PHONY: build install clean

KERNELDIR ?= ${OUTPUT_BUILD_DIR}/kernel

PWD = $(shell pwd)

OBJECT = ${PWD}/resume-time-logger.ko

build:
	$(Q)$(MAKE) -C $(KERNELDIR) M=$(PWD) modules

clean :
	$(Q)$(MAKE) -C $(KERNELDIR) M=$(PWD) clean

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S15_Power/S15E01/resume-time-logger/
	install -m 0644 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S15_Power/S15E01/resume-time-logger/

endif
