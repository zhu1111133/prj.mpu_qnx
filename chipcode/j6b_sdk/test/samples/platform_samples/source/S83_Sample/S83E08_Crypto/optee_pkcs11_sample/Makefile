OUT_DIR = $(TARGET_DEPLOY_DIR)/app/sample/S83_Sample/S83E08_Crypto/optee_pkcs11_sample/bin

.PHONY: build install clean

build:

all:
install:
	$(Q)mkdir -p ${OUT_DIR}
	$(Q)mkdir -p ${SRC_INSTALL_DIR}/sample/S83_Sample/S83E08_Crypto/optee_pkcs11_sample/bin
	$(Q)install -d ${SRC_INSTALL_DIR}/sample/S83_Sample/S83E08_Crypto/optee_pkcs11_sample/bin
	install aarch64/le/* $(OUT_DIR)/
	install $(OUT_DIR)/* ${SRC_INSTALL_DIR}/sample/S83_Sample/S83E08_Crypto/optee_pkcs11_sample/bin

clean:
	rm -f $(OUT_DIR)/*
