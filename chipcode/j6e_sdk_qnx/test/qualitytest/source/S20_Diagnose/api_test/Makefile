include Makefile.in
.PHONY: all src install clean

all: src install

src:
	$(Q)$(MAKE) build -C test_stl_service 
	$(Q)$(MAKE) build -C test_diagnose_driver

clean:
	$(Q)$(MAKE) clean -C test_stl_service
	$(Q)$(MAKE) clean -C  test_diagnose_driver
	rm -rf ${MODULE_OUT_DIR}/*

ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

install:
	$(Q)$(MAKE) install -C test_stl_service 
	$(Q)$(MAKE) install -C test_diagnose_driver
