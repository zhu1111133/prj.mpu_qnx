#定义src目录的编译输出目录，如果是当前Makefile在src的子目录，例如src/aaa/Makefile，
#OUT_DIR = ${SUB_MODULE_OUT_DIR}/aaa 否则
OUT_DIR := ${MODULE_OUT_DIR}/utility
SUB_MODULE_OUT_DIR := $(OUT_DIR)

.PHONY: install clean  #把构建的target定义在这里

build:
	$(Q)mkdir -p ${OUT_DIR}
	cp -f hrut* ${OUT_DIR}

clean:
	echo ${OUT_DIR}
	rm -rf ${OUT_DIR}/*.o $(OBJECT)

install:
ifeq ($(HB_PKG_HBUTILS_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/bin
	install ${OUT_DIR}/hrut_boardid ${MODULE_RUNTIME_DIR}/usr/hobot/bin
	install ${OUT_DIR}/hrut_socuid ${MODULE_RUNTIME_DIR}/usr/hobot/bin
	install ${OUT_DIR}/hrut_somstatus ${MODULE_RUNTIME_DIR}/usr/hobot/bin
endif

ifeq ($(HB_PKG_HBUTILS_DEV_DEB), y)
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/bin
	install ${OUT_DIR}/hrut_boardid ${MODULE_DEV_DIR}/usr/hobot/bin
	install ${OUT_DIR}/hrut_socuid ${MODULE_DEV_DIR}/usr/hobot/bin
	install ${OUT_DIR}/hrut_somstatus ${MODULE_DEV_DIR}/usr/hobot/bin
endif

	@if [ -n "${OUTPUT_HBROOTFS_DIR}" ]; then \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/usr/bin/; \
	fi
