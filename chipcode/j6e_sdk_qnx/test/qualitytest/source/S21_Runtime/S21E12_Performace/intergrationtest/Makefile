include Makefile.in
.PHONY: all scripts deb clean

all: scripts deb

scripts:
	$(Q)install -d ${TEST_INSTALL_DIR}/bin/
	install -m 0755 scripts/performace_test.sh ${TEST_INSTALL_DIR}/bin/

clean:
	$(Q) rm -rf ${MODULE_OUT_DIR}/*
