include Makefile.in
.PHONY: all scripts deb clean

all: scripts deb

scripts:
	$(Q)install -d ${TEST_INSTALL_DIR}/bin/
	install -m 0755 scripts/*.sh ${TEST_INSTALL_DIR}/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E10_Debug/intergrationtest/bin/
	install -m 0755 src/*.ko ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E10_Debug/intergrationtest/bin/

clean:
	$(Q) rm -rf ${MODULE_OUT_DIR}/*
