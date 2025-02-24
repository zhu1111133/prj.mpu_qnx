include Makefile.in
.PHONY: all src install clean

all: src install

src:
	$(Q)$(MAKE) build -C hwspinlock
	$(Q)$(MAKE) build -C mailbox/Acore/ipcf	

clean:
	$(Q)$(MAKE) clean -C hwspinlock
	$(Q)$(MAKE) clean -C mailbox/Acore/ipcf
	rm -rf ${MODULE_OUT_DIR}/*

ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

install:

	$(Q)$(MAKE) install -C mailbox/Acore/ipcf


