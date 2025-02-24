include Makefile.in
.PHONY: build install clean

all: build install

build:
	$(Q)$(MAKE) build -C stak_driver_test

clean:
	$(Q)$(MAKE) clean -C stak_driver_test

	$(Q)rm -rf ${MODULE_OUT_DIR}/*

ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

install: build
	$(Q)$(MAKE) install -C stak_driver_test
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S02_Boot_Update/S02E01_BL31/testsuit/
