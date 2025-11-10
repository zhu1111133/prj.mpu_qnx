ifneq ($(KERNEL_VER),)
include Makefile.in
.PHONY: all src test install deb clean

all: src install deb

src:
	$(Q)$(MAKE) build -C src


test: src
	$(Q)$(MAKE) -C test

clean:
	$(Q)$(MAKE) clean -C src
	rm -f ${PRODUCT_DEB_DIR}/**/libhbplayer*.deb
	rm -f ${PRODUCT_DEB_DIR}/**/libhbplayer*.tar.xz
# MODULE_OUT_DIR为此模块的编译输出根目录，下面命令会将根目录清空
	$(Q) rm -rf ${MODULE_OUT_DIR}/*

install:

	$(Q)$(MAKE) install -C src
else
include Makefile.qnx
endif
