include Makefile.in
.PHONY: build install clean

all: build install

build:
	$(Q)$(MAKE) build -C clock-test
	$(Q)$(MAKE) build -C resume-time-logger
	$(Q)$(MAKE) build -C j6x_clk_pm_test
	$(Q)$(MAKE) build -C j6x_scmi_test

clean:
	$(Q)$(MAKE) clean -C clock-test
	$(Q)$(MAKE) clean -C resume-time-logger
	$(Q)$(MAKE) clean -C j6x_clk_pm_test
	$(Q)$(MAKE) clean -C j6x_scmi_test
	$(Q)rm -rf ${MODULE_OUT_DIR}/*

ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

install: build
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S15_Power/S15E01/clock-test/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S15_Power/S15E01/resume-time-logger/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S15_Power/S15E01/j6x_clk_pm_test/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S15_Power/S15E01/j6x_scmi_test/
	$(Q)$(MAKE) install -C clock-test
	$(Q)$(MAKE) install -C resume-time-logger
	$(Q)$(MAKE) install -C j6x_clk_pm_test
	$(Q)$(MAKE) install -C j6x_scmi_test
