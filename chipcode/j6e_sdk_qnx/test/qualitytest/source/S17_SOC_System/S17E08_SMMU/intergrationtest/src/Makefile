OUT_DIR = ${MODULE_OUT_DIR}/src

obj-m :=hobot_smmu_test.o

SRC_DIR ?= $(shell pwd)

SH_FILE = ./install_ko.sh ./smmu_pmcg_data.sh ./hobot_smmu_test.sh

KERNEL_DIR := ${OUTPUT_BUILD_DIR}/kernel

ccflags-y += -I$(srctree)/../hobot-drivers/smmu/

OBJECT = ${OUT_DIR}/hobot_smmu_test.ko

.PHONY: build clean install

build:
	$(MAKE) -C $(KERNEL_DIR) M=$(SRC_DIR) modules
	mkdir -p ${OUT_DIR}
	mv -f *.ko *.o *.mod .*.cmd *.mod.c *.symvers modul* ${OUT_DIR}

clean:
	$(MAKE) -C $(KERNEL_DIR) M=$(SRC_DIR) clean

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E08_SMMU/bin/
	install -m 0644 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E08_SMMU/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E08_SMMU/testsuite/
	install -m 0755 ${SH_FILE} ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E08_SMMU/testsuite/
