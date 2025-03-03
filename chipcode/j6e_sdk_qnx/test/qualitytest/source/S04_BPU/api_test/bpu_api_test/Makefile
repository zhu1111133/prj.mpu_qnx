include Makefile.in
.PHONY: all src install clean

all: src install

src:
	$(Q)$(MAKE) build -C test_bpu_api

clean:
	$(Q)$(MAKE) clean -C test_bpu_api
	rm -rf ${MODULE_OUT_DIR}/*

ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

install:
	$(Q)$(MAKE) install -C test_bpu_api