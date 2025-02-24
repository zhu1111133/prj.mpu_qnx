include Makefile.in
.PHONY: all src test install deb clean

all: src install deb

src:
	$(Q)$(MAKE) build -C src


test: src
	$(Q)$(MAKE) -C test

clean:
	$(Q)$(MAKE) clean -C src
# MODULE_OUT_DIR为此模块的编译输出根目录，下面命令会将根目录清空
	$(Q) rm -rf ${MODULE_OUT_DIR}/*

install:

	$(Q)$(MAKE) install -C src
	cp -r hbst ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E05_Secure_Storage/bin/
