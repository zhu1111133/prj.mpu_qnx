include Makefile.in
.PHONY: all src install clean

all: src install

src:
	$(Q)$(MAKE) build -C feature_test

clean:
	$(Q)$(MAKE) clean -C feature_test
	rm -rf ${MODULE_OUT_DIR}/*

ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

install:
	$(Q)$(MAKE) install -C feature_test
