ifneq ($(KERNEL_VER),)
include Makefile.in
.PHONY: all build test install deb clean

all: build install deb

build:
	$(Q)$(MAKE) build -C src
	$(Q)$(MAKE) build -C lib


test: build
	$(Q)$(MAKE) -C test

clean:
	$(Q)$(MAKE) clean -C src
	$(Q)$(MAKE) clean -C lib
	rm -rf ${MODULE_OUT_DIR}/${MODULE_NAME}
	rm -f ${MODULE_OUT_DIR}/${MODULE_NAME}.deb

install: build
	$(Q)$(MAKE) install -C src
	$(Q)$(MAKE) install -C lib

else # qnx
EARLY_DIRS = lib
LATE_DIRS = src
include recurse.mk
endif