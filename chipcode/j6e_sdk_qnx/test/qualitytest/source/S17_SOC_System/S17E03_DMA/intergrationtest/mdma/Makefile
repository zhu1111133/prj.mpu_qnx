include Makefile.in
.PHONY: all src install clean

all: src install

src:
	$(Q)$(MAKE) build -C src
	$(Q)$(MAKE) build -C module

clean:
	$(Q)$(MAKE) clean -C src
	$(Q)$(MAKE) clean -C module
ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

install:
	$(Q)$(MAKE) install -C src
	$(Q)$(MAKE) install -C module
