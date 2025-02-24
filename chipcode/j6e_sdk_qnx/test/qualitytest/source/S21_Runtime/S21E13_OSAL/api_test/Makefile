include Makefile.in
.PHONY: build install clean

all: build install

build:
	$(Q)$(MAKE) build -C linux

clean:
	$(Q)$(MAKE) clean -C linux
ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

install:
	$(Q)$(MAKE) install -C linux
