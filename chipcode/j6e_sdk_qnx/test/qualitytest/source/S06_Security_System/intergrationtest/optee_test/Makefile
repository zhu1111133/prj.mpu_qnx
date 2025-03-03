include Makefile.in

.PHONY: all clean install
all:  src install

src:
	$(Q)$(MAKE) all -C host

clean:
	$(Q)$(MAKE) clean -C host

install:
	$(Q)$(MAKE) install -C host
	$(Q)install -d ${TEST_INSTALL_DIR}/bin/
	install ${SRC_PATH}/bin/* -m 0755 ${TEST_INSTALL_DIR}/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S06_Security_System/lib/
	install ${SRC_PATH}/lib/* -m 644 ${TEST_INSTALL_DIR}/testcase/S06_Security_System/lib/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S06_Security_System/ta/
	install ${SRC_PATH}/ta/*.ta -m 0755 ${TEST_INSTALL_DIR}/testcase/S06_Security_System/ta/
