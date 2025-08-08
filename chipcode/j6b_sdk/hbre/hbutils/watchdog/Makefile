.PHONY: install clean
all: install

install:
ifeq ($(HB_PKG_HBUTILS_DEV_DEB), y)
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${SRC_PATH}/watchdog/hb_wdt_ioctl.h ${MODULE_DEV_DIR}/usr/hobot/include
endif

clean:
	echo clean