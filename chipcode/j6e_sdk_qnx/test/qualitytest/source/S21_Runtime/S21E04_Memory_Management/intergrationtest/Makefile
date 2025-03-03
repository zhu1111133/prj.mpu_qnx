include Makefile.in
.PHONY: all src ion_test install clean

all: src ion_test install

src:
	$(Q)$(MAKE) build -C src

ion_test:
	$(Q)$(MAKE) build -C ion_test

clean:
	$(Q)$(MAKE) clean -C src
	$(Q)$(MAKE) clean -C ion_test
	rm -rf ${MODULE_OUT_DIR}/*

ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

install:
	$(Q)$(MAKE) install -C src
	$(Q)$(MAKE) install -C ion_test
