ifdef KERNEL_VER
include Makefile.in
.PHONY: all src test install deb clean

all: src install deb

src:
	$(Q)$(MAKE) build -C src


test: src
	$(Q)$(MAKE) -C test

clean:
	$(Q)$(MAKE) clean -C src
	rm -f ${PRODUCT_DEB_DIR}/**/libhbmem*.deb
	rm -f ${PRODUCT_DEB_DIR}/**/libhbmem*.tar.xz

	$(Q) rm -rf ${MODULE_OUT_DIR}/*

install:

	$(Q)$(MAKE) install -C src
else
LIST=CPU
ifndef QRECURSE
QRECURSE=recurse.mk
ifdef QCONFIG
QRDIR=$(dir $(QCONFIG))
endif
endif
include $(QRDIR)$(QRECURSE)
endif