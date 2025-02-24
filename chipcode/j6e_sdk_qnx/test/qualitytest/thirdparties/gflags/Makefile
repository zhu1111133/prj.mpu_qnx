include Makefile.in
.PHONY: all src install clean

all: src install

src:
	mkdir -p build;cd build;cmake -DBUILD_SHARED_LIBS=ON -DBUILD_STATIC_LIBS=ON -DINSTALL_HEADERS=ON -DINSTALL_SHARED_LIBS=ON -DINSTALL_STATIC_LIBS=ON ..; make -j4

clean:
	cd build;make clean
	rm -rf ${MODULE_OUT_DIR}/*
	sudo rm -rf build

ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

install:
	cd build/;make install
