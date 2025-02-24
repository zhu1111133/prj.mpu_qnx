include Makefile.in
.PHONY: all src install clean

all: src install

src:
	$(Q)$(MAKE) build -C imu_test
	$(Q)$(MAKE) build -C spidev_tc

clean:
	$(Q)$(MAKE) clean -C imu_test
	$(Q)$(MAKE) clean -C spidev_tc
	rm -rf ${MODULE_OUT_DIR}/*

ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

install:
	$(Q)$(MAKE) install -C imu_test
	$(Q)$(MAKE) install -C spidev_tc