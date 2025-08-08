ifndef QCONFIG
QCONFIG=qconfig.mk
endif
include $(QCONFIG)
include $(MKFILES_ROOT)/qmacros.mk
SRC_SCRIPT_DIR = $(PROJECT_ROOT)/scripts
DEST_DIR = $(PROJECT_ROOT)/../../../../../../../install/aarch64le/sample/S83_Sample/S83E03_BaseService/chip_log_sample/testsuite


clean:

all: install

install:
	install -d ${DEST_DIR}
	cp $(SRC_SCRIPT_DIR)/chip_log_sample $(DEST_DIR)
