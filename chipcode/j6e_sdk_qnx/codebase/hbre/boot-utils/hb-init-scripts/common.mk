ifndef QCONFIG
QCONFIG=qconfig.mk
endif
include $(QCONFIG)
include $(MKFILES_ROOT)/qmacros.mk
SRC_BIN_DIR = $(PROJECT_ROOT)/usr/bin
DEST_DIR = $(PROJECT_ROOT)/../../../install/aarch64le/bin/


clean:

all: install

install:
	cp $(SRC_BIN_DIR)/hobot-log $(SRC_BIN_DIR)/hobot-qnx-kdump $(SRC_BIN_DIR)/hobot-log-start $(SRC_BIN_DIR)/hobot-qnx-log.sh $(SRC_BIN_DIR)/hobot-init-hb_hsm_log_server.sh $(SRC_BIN_DIR)/dumpstat $(DEST_DIR)
	cp $(SRC_BIN_DIR)/hobot-log-start $(SRC_BIN_DIR)/hobot-log-rename.py $(SRC_BIN_DIR)/hobot-qnx-kdump $(SRC_BIN_DIR)/hobot-qnx-log.sh $(SRC_BIN_DIR)/hobot-init-hb_hsm_log_server.sh $(SRC_BIN_DIR)/dumpstat $(DEST_DIR)
ifeq ($(J6E),y)
	cp $(SRC_BIN_DIR)/hobot-log-j6e-qnx $(DEST_DIR)/hobot-log
else ifeq ($(J6B),y)
	cp $(SRC_BIN_DIR)/hobot-log-j6b-qnx $(DEST_DIR)/hobot-log
endif
