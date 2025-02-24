obj-m := stak_driver.o

KERNELDIR := ${OUTPUT_BUILD_DIR}/kernel

ccflags-y += -I$(srctree)/../hobot-drivers/sdei_backtrace/

PWD = $(shell pwd)

OBJECT = ${PWD}/stak_driver.ko

.PHONY: build install clean

build:
	$(MAKE) -C $(KERNELDIR) M=$(PWD) modules

clean :
	$(Q)$(MAKE) -C $(KERNELDIR) M=$(PWD) clean

install: build
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S02_Boot_Update/S02E01_BL31/bin/
	install -m 0644 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S02_Boot_Update/S02E01_BL31/bin/
