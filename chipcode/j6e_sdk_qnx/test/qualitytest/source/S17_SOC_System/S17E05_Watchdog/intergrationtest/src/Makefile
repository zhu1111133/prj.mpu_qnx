OUT_DIR = ${MODULE_OUT_DIR}/watchdog_test

obj-m := lock_irq_test.o lock_kthread_test.o bl31_entry_check.o lock_specific_core.o

KERNELDIR := ${OUTPUT_BUILD_DIR}/kernel

PWD = $(shell pwd)

SH_FILE = ${PWD}/j6_wdt_test.sh

OBJECT = ${OUT_DIR}/lock_irq_test.ko ${OUT_DIR}/lock_kthread_test.ko ${OUT_DIR}/bl31_entry_check.ko ${OUT_DIR}/lock_specific_core.ko
OBJECT += ${OUT_DIR}/watchdog-test

WATCHDOG_SRC = ${PWD}/watchdog-test.c
WATCHDOG_BIN = ${OUT_DIR}/watchdog-test

.PHONY: build install clean

build:
	$(MAKE) -C $(KERNELDIR) M=$(PWD) modules
	mkdir -p ${OUT_DIR}
	mv -f *.ko *.o *.mod .*.cmd *.mod.c *.symvers modul* ${OUT_DIR}
	$(CC) -o $(WATCHDOG_BIN) $(WATCHDOG_SRC)

clean :
	rm -rf ${OUT_DIR}

install: build
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E05_Watchdog/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E05_Watchdog/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E05_Watchdog/scripts/
	install -m 0755 ${SH_FILE} ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E05_Watchdog/scripts/
