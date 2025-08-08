OUT_DIR = ${MODULE_OUT_DIR}/lib/
THIS_DIR := $(dir $(lastword $(MAKEFILE_LIST)))

.PHONY: build install clean

PRODUCT := J6
SUBSYS_NAME  = GPU
HEAD_FILES_NAME = $(shell ls ${SRC_PATH}/inc/)
LIBS_NAME = $(shell ls ${SRC_PATH}/lib/libgpu/)
$(info "[PRODUCT $(PRODUCT)]")

clean:
	rm -rf ${OUT_DIR}/libEGL* ${OUT_DIR}/libGLES* ${OUT_DIR}/libmali* ${OUT_DIR}/libOpenCL* ${OUT_DIR}/libwayland-egl*

install:
ifeq ($(HB_PKG_LIBGPU_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	cp -rP $(THIS_DIR)/libgpu/* ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	chmod -R +rx ${MODULE_RUNTIME_DIR}/usr/hobot/lib/*
endif

ifeq ($(HB_PKG_LIBGPU_DEV_DEB), y)
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/lib/
	cp -rP $(THIS_DIR)/libgpu/* ${MODULE_DEV_DIR}/usr/hobot/lib/
	chmod -R +rx ${MODULE_DEV_DIR}/usr/hobot/lib/*

	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/include/
	cp -r ${SRC_PATH}/inc/* ${MODULE_DEV_DIR}/usr/hobot/include/
endif

	@if [ -n "${OUTPUT_HBROOTFS_DIR}" ]; then \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/usr/lib/; \
		for file_name in ${LIBS_NAME}; do \
			ln -sf ${SRC_PATH}/lib/libgpu/$$file_name ${OUTPUT_HBROOTFS_DIR}/usr/lib/; \
		done; \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/include/; \
		echo ${HEAD_FILES_NAME}; \
		for file_name in ${HEAD_FILES_NAME}; do \
			ln -sf ${SRC_PATH}/inc/$$file_name ${OUTPUT_HBROOTFS_DIR}/include/; \
		done; \
	fi \