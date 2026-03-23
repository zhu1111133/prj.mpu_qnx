include Makefile.in
$(shell mkdir -p ${MODULE_OUT_DIR})

.PHONY: all build install deb clean

all: build install deb

build:
	$(Q)$(MAKE) build -C src

clean:
	$(Q)$(MAKE) clean -C src
	rm -rf ${MODULE_OUT_DIR}/*

ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif
