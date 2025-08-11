ifneq ($(KERNEL_VER),)
include Makefile.in

.PHONY: all clean install build deb
all: build install deb

build:
	$(Q)$(MAKE)	build	-C	src/
	$(Q)$(MAKE)	build	-C	unittest/
	$(Q)$(MAKE)	build	-C	test_tool/
	$(Q)$(MAKE)	build	-C	diag_service_tool/

install:
	$(Q)$(MAKE) install -C src/
	$(Q)$(MAKE) install -C unittest/
	$(Q)$(MAKE) install -C test_tool/
	$(Q)$(MAKE) install -C diag_service_tool/

clean:
	$(Q)$(MAKE) clean -C src/
	$(Q)$(MAKE) clean -C unittest/
	$(Q)$(MAKE) clean -C test_tool/
	$(Q)$(MAKE) clean -C diag_service_tool/

	rm -rf ${MODULE_OUT_DIR}/*
	rm -f ${PRODUCT_DEB_DIR}/**/stl_service*.deb
	rm -f ${PRODUCT_DEB_DIR}/**/stl_service*.tar.xz

ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

else
include Makefile.qnx
endif
