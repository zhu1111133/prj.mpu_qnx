OUT_DIR = $(OUTPUT_BUILD_DIR)/hbre/security_policies

SEC_BOSCH_POLICY_FILE = ${HR_TOP_DIR}/../../system/security/security_policy/policy_bosch
SEC_ASW_POLICY_FILE = ${HR_TOP_DIR}/../../system/security/security_policy/policy_asw
SEC_VRTE_POLICY_FILE = ${HR_TOP_DIR}/../../system/security/security_policy/policy_vrte
SEC_DEFAULT_POLICY_FILE = ${HR_TOP_DIR}/../../system/security/security_policy/policy_default
SEC_CUSTOMER_POLICY_FILE = ${HR_TOP_DIR}/../../system/security/security_policy/policy_customer

.PHONY: build install clean

build:

all:
install:
	$(Q)mkdir -p ${OUT_DIR}
	# @test -f ${SEC_POLICY_FILE} && echo "Found policy file: ${SEC_POLICY_FILE}" || (echo "ERROR: Policy file not found: ${SEC_POLICY_FILE}" && exit 1)
	# secpolcompile -o ${OUT_DIR}/secpol.bin ${SEC_POLICY_FILE} default
	secpolcompile -o ${OUT_DIR}/secpol.bin \
		${SEC_BOSCH_POLICY_FILE} \
		${SEC_ASW_POLICY_FILE} \
		${SEC_VRTE_POLICY_FILE} \
		${SEC_DEFAULT_POLICY_FILE} \
		${SEC_CUSTOMER_POLICY_FILE}
	$(Q)mkdir -p ${SRC_INSTALL_DIR}/proc/boot/

	$(Q)install -d ${SRC_INSTALL_DIR}/proc/boot/
	install $(OUT_DIR)/* ${SRC_INSTALL_DIR}/proc/boot/

clean:
	rm -f $(OUT_DIR)/*
