OUT_DIR = $(OUTPUT_BUILD_DIR)/hbre/security_policies

.PHONY: build install clean

build:

all:
install:
	$(Q)mkdir -p ${OUT_DIR}
	secpolcompile -o ${OUT_DIR}/secpol.bin ../../../../../system/security/security_policies/policy default
	$(Q)mkdir -p ${SRC_INSTALL_DIR}/proc/boot/

	$(Q)install -d ${SRC_INSTALL_DIR}/proc/boot/
	install $(OUT_DIR)/* ${SRC_INSTALL_DIR}/proc/boot/

clean:
	rm -f $(OUT_DIR)/*
