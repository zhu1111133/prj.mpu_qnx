ifneq ($(KERNEL_VER),)
include Makefile.in
.PHONY: all src install clean

all: src install

src:
	$(Q)$(MAKE) build -C src

clean:
	$(Q)$(MAKE) clean -C src
ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

install:
	$(Q)$(MAKE) install -C src
else
include Makefile.qnx
endif
