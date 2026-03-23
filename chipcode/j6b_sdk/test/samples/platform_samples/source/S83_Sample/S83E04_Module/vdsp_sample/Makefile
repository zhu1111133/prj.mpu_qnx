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

ifndef QRECURSE
QRECURSE=recurse.mk
ifdef QCONFIG
QRDIR=$(dir $(QCONFIG))
endif
endif
include $(QRDIR)$(QRECURSE)

endif
