include Makefile.in
.PHONY: build install clean

all: build install

SCRIPTS=scripts/uboot_test.sh

build:
#	$(Q)$(MAKE) build -C bl31_test
#	$(Q)$(MAKE) build -C ramdump_test
#	$(Q)$(MAKE) build -C sdei_test

clean:
#	$(Q)$(MAKE) clean -C bl31_test
#	$(Q)$(MAKE) clean -C ramdump_test
#	$(Q)$(MAKE) clean -C sdei_test
	$(Q)rm -rf ${MODULE_OUT_DIR}/*

ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

install: build
#	$(Q)$(MAKE) install -C bl31_test
#	$(Q)$(MAKE) install -C ramdump_test
#	$(Q)$(MAKE) install -C sdei_test
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S02_Boot_Update/S02E02_UBoot/testsuit/
	install -m 0755 ${SCRIPTS} ${TEST_INSTALL_DIR}/testcase/S02_Boot_Update/S02E02_UBoot/testsuit/
