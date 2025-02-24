include Makefile.in

.PHONY: all install

OBJECT := OS_Test.sh
OBJECT += dac_common.sh
OBJECT += dac_dev.sh
OBJECT += check_x86.sh

all: install
	$(Q)$(MAKE) build -C module_sig_test

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E01_OS/script/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E01_OS/script/
	$(Q)$(MAKE) install -C module_sig_test

clean:
	$(Q)$(MAKE) clean -C module_sig_test
