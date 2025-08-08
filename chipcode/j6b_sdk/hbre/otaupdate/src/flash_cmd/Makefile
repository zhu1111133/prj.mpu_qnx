# LIST=CPU
# ifndef QRECURSE
# QRECURSE=recurse.mk
# ifdef QCONFIG
# QRDIR=$(dir $(QCONFIG))
# endif
# endif
# include $(QRDIR)$(QRECURSE)


OUT_DIR = $(OUTPUT_BUILD_DIR)/hbre/otaupdate

.PHONY: build install clean

KEY_PATH = ${PART_SIGN_KEY}
IMAGE_DIR = ${PRODUCT_IMAGE_DIR}
PARTITION_FILE = ${GPT_CONFIG}

build:

all:

install:
	$(Q)mkdir -p ${OUT_DIR}
	python3 ./flash_write_cmd.py \
		${KEY_PATH} \
		${IMAGE_DIR} \
		${PARTITION_FILE} \
		${OUT_DIR}
	$(Q)mkdir -p ${SRC_INSTALL_DIR}/usr/hobot/share/ota
	$(Q)mkdir -p ${SRC_INSTALL_DIR}/usr/hobot/bin
	$(Q)mkdir -p ${SRC_INSTALL_DIR}/usr/hobot/lib
	$(Q)mkdir -p ${DEPLOY_OTAPACK_DIR}/tools

	$(Q)install -d ${SRC_INSTALL_DIR}/usr/hobot/share/ota
	install $(OUT_DIR)/* ${SRC_INSTALL_DIR}/usr/hobot/share/ota
	cp -r ${SRC_BUILD_TOOLS_DIR}/hobot_tools/ota_tools/* ${DEPLOY_OTAPACK_DIR}/tools

clean:
	rm -f $(OUT_DIR)/*
