include Makefile.in
.PHONY: all src test install deb clean

all: src install

src:
	$(Q)$(MAKE) build -C src

clean:
	$(Q)$(MAKE) clean -C src
	rm -rf ${MODULE_OUT_DIR}/*

ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

install:
	$(Q)$(MAKE) install -C src
