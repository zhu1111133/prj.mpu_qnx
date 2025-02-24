include Makefile.in
.PHONY: all src scripts deb clean

all: src scripts deb

src:
	$(Q)$(MAKE) -C src

scripts:
	$(Q)install -d ${TEST_INSTALL_DIR}/bin/
	install -m 0755 scripts/log_test.sh ${TEST_INSTALL_DIR}/bin/

clean:
	$(Q)$(MAKE) clean -C src
	$(Q) rm -rf ${MODULE_OUT_DIR}/*
