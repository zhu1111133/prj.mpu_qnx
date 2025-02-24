include Makefile.in
.PHONY: build install clean

all: build install

build:
	$(Q)$(MAKE) build -C src

clean:
	$(Q)$(MAKE) clean -C src
	$(Q)rm -rf ${MODULE_OUT_DIR}/*

ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

install: build
	$(Q)$(MAKE) install -C src
