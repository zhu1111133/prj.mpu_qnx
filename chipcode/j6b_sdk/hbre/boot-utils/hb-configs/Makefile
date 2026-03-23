SRC_PATH = $(shell pwd)
MODULE_NAME = $(notdir ${SRC_PATH})
ifneq ($(OUTPUT_BUILD_DIR),)
	MODULE_OUT_DIR = ${OUTPUT_BUILD_DIR}/$(shell realpath --relative-to=${HR_TOP_DIR} ${SRC_PATH})
else

	MODULE_OUT_DIR = ${SRC_PATH}/out
endif
PRODUCT_DEB_DIR ?= ${MODULE_OUT_DIR}

deb: install
	@mkdir -p ${PRODUCT_DEB_DIR}/
ifeq ($(HB_PKG_HB_INIT_SCRIPTS_RUNTIME_DEB), y)
	$(if $(wildcard ${MODULE_OUT_DIR}),,$(error Please run make install))
	mk_deb_package.py --name ${MODULE_NAME} \
						--pkg_type runtime \
						--control ${SRC_PATH}/DEBIAN/control \
						--ori_dir ${MODULE_OUT_DIR} \
						--out_dir ${PRODUCT_DEB_DIR}
endif
ifeq ($(HB_PKG_HB_INIT_SCRIPTS_SRC_TAR), y)
	$(if $(wildcard ${MODULE_OUT_DIR}),,$(error Please run make install))
	mk_deb_package.py --name ${MODULE_NAME} \
						--pkg_type src \
						--ori_dir ${SRC_PATH} \
						--out_dir ${PRODUCT_DEB_DIR}
endif

all: install deb

install:
	@mkdir -p ${MODULE_OUT_DIR}/
	rsync -a ${SRC_PATH}/ ${MODULE_OUT_DIR}/ --exclude="Kconfig" --exclude="Makefile"

clean:
	rm -f ${PRODUCT_DEB_DIR}/**/${MODULE_NAME}*.deb
	rm -f ${PRODUCT_DEB_DIR}/**/${MODULE_NAME}*.tar.xz

.PHONY: all clean
