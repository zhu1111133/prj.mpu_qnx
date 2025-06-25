include ../../common.mk

.PHONY: install_local install all


all:

install_local:all
	mkdir -p ${DEPLOY_OTAPACK_DIR}/tools
	install -m 0755 ota_tool ${SRC_INSTALL_DIR}/bin/
	install -m 0755 ${PART_CRYPT_KEY_PATH}/ota/public_key.pem ${SRC_INSTALL_DIR}/usr/hobot/share/ota

install: all install_local
