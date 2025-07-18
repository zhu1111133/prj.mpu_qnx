ifdef KERNEL_VER

include Makefile.in
.PHONY: all src install deb clean

all: src install deb

src:
	$(Q)$(MAKE) build -C src

clean:
	$(Q)$(MAKE) clean -C src
	rm -f ${PRODUCT_DEB_DIR}/**/libhbcanhal*.deb
	rm -f ${PRODUCT_DEB_DIR}/**/libhbcanhal*.tar.xz
	rm -rf ${MODULE_OUT_DIR}/*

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
