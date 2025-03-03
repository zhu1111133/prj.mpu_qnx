include Makefile.in
.PHONY: all src deb clean

all: src deb

src:
	$(Q)$(MAKE) -C src

clean:
	$(Q)$(MAKE) clean -C src
	$(Q) rm -rf ${MODULE_OUT_DIR}/*
