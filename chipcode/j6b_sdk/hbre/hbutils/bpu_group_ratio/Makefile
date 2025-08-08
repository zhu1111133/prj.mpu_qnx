.PHONY: install
all: install

install:
ifeq ($(HB_PKG_HBUTILS_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/app/utils/bpu_group_ratio/
	$(Q)install -d ${DEPLOY_APP_DIR}/utils/
	cp -r ${SRC_PATH}/bpu_group_ratio/    ${DEPLOY_APP_DIR}/utils/bpu_group_ratio/
endif

clean:
	rm -rf ${DEPLOY_APP_DIR}/utils/bpu_group_ratio/