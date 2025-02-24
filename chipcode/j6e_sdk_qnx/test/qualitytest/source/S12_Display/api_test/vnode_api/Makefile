include Makefile.in

default: all clean build install

all: build install

build:
	cd src && $(MAKE) $@

install:
	cd src && $(MAKE) $@

clean:
	cd src && $(MAKE) $@
ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

