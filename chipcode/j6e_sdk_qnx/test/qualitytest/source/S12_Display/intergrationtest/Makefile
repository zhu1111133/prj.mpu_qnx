include Makefile.in
SH_FILE = script/display_test.sh \
	script/vnode_fpga_test.sh \


default: all clean build install

all: build install

build:
	cd 01_os_Vnode && $(MAKE) $@
	cd 02_os_Drm && $(MAKE) $@

install:
	cd 01_os_Vnode && $(MAKE) $@
	cd 02_os_Drm && $(MAKE) $@

	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S12_Display/testsuite/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S12_Display/testsuite/script/

	install -m 0755 ${SH_FILE} ${TEST_INSTALL_DIR}/testcase/S12_Display/testsuite/script/
	cp -r cfg/ ${TEST_INSTALL_DIR}/testcase/S12_Display/testsuite/
	cp -r script/ ${TEST_INSTALL_DIR}/testcase/S12_Display/testsuite/
	cp -r res/ ${TEST_INSTALL_DIR}/testcase/S12_Display/testsuite/
clean:
	cd 01_os_Vnode && $(MAKE) $@
	cd 02_os_Drm && $(MAKE) $@
ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

