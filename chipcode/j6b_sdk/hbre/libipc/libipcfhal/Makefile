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
	rm -f ${PRODUCT_DEB_DIR}/**/libipcfhal*.deb
	rm -f ${PRODUCT_DEB_DIR}/**/libipcfhal*.tar.xz
	rm -rf ${MODULE_OUT_DIR}/*

install:
	$(Q)$(MAKE) install -C src
else
include Makefile.qnx
endif