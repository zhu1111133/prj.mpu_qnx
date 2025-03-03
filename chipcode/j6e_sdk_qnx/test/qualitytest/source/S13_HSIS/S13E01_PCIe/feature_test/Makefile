include Makefile.in
.PHONY: all src install clean

all: src install

src:
	$(Q)$(MAKE) build -C test_pcie_hal_os

clean:
	$(Q)$(MAKE) clean -C test_pcie_hal_os
	rm -rf ${MODULE_OUT_DIR}/*

ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

install:
	$(Q)$(MAKE) install -C test_pcie_hal_os