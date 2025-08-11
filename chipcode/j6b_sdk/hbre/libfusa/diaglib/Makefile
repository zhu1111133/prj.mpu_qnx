ifdef KERNEL_VER
include Makefile.in

.PHONY: all build install clean deb
all: build install deb

build:
	$(Q)$(MAKE)	build	-C	src/

install:
	$(Q)$(MAKE) install -C src/

	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${SRC_PATH}/include/diaglib.h ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${SRC_PATH}/include/diag_lib.h ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${SRC_PATH}/include/diag_lib_id.h ${MODULE_DEV_DIR}/usr/hobot/include/

	@if [ -n "${OUTPUT_HBROOTFS_DIR}" ]; then \
		ln -srf ${SRC_PATH}/include/diaglib.h ${OUTPUT_HBROOTFS_DIR}/include/diaglib.h; \
		ln -srf ${SRC_PATH}/include/diag_lib.h ${OUTPUT_HBROOTFS_DIR}/include/diag_lib.h; \
		ln -srf ${SRC_PATH}/include/diag_lib_id.h ${OUTPUT_HBROOTFS_DIR}/include/diag_lib_id.h; \
	fi

clean:
	$(Q)$(MAKE) clean -C src/
	rm -rf ${MODULE_OUT_DIR}/*
	rm -f ${PRODUCT_DEB_DIR}/**/diaglib*.deb
	rm -f ${PRODUCT_DEB_DIR}/**/diaglib*.tar.xz

ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*    
endif
else
include Makefile.qnx
endif
