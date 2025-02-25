#This is the Makefile for add buildinfo
SHELL := bash
CURRENT_DIR:= $(CURDIR)
OUT_DIR:= $(CURRENT_DIR)/../../../qnx/qcom_qnx/apps/qnx_ap/install/aarch64le
SRC_FILE:= $(CURRENT_DIR)/../../../buildinfo.txt
ifneq ("$(wildcard $(SRC_FILE))","")
SRC_FILE_EXISTS = 1
else
SRC_FILE_EXISTS = 0
endif
.PHONY: prebuilt install


prebuilt:
ifeq ($(SRC_FILE_EXISTS),1)
	@cp -rf $(SRC_FILE) $(OUT_DIR)
endif

install:
ifeq ($(SRC_FILE_EXISTS),1)
	@cp -rf $(SRC_FILE) $(OUT_DIR)
endif

clean:
ifeq ($(SRC_FILE_EXISTS),1)
	@rm -rf $(OUT_DIR)/buildinfo.txt
endif