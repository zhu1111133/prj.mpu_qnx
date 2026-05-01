OUT_DIR = $(OUTPUT_BUILD_DIR)/hbre/security_policies

SEC_BOSCH_POLICY_FILE = ${HR_TOP_DIR}/../../system/security/security_policy/01_policy_bosch
# Original ASW policy kept as comment for easy rollback.
# SEC_ASW_POLICY_FILE = ${HR_TOP_DIR}/../../system/security/security_policy/02_policy_asw
# Middleware test override: use AOS policy content in ASW policy slot.
SEC_ASW_POLICY_FILE = ${HR_TOP_DIR}/../../system/security/security_policy/06_policy_aos
SEC_VRTE_POLICY_FILE = ${HR_TOP_DIR}/../../system/security/security_policy/03_policy_vrte
SEC_PLATFORM_POLICY_FILE = ${HR_TOP_DIR}/../../system/security/security_policy/04_policy_platform
SEC_DEFAULT_POLICY_FILE = ${HR_TOP_DIR}/../../system/security/security_policy/05_default_bosch

CUSTOMER_VARIANT ?= $(RB_CUSTOMER_NAME)
CUSTOMER_POLICY_FILE = ${HR_TOP_DIR}/../../customers/$(CUSTOMER_VARIANT)/security/policy/policy_customer
DEFAULT_CUSTOMER_POLICY_FILE = ${HR_TOP_DIR}/../../customers/ppj_fvg4/security/policy/policy_customer

SEC_CUSTOMER_POLICY_FILE = $(if $(wildcard $(CUSTOMER_POLICY_FILE)),$(CUSTOMER_POLICY_FILE),$(DEFAULT_CUSTOMER_POLICY_FILE))

.PHONY: build install clean

build:

all:
install:
	$(Q)mkdir -p ${OUT_DIR}
	@echo "[secpol] ========================================================="
	@echo "[secpol] CUSTOMER_VARIANT           = $(CUSTOMER_VARIANT)"
	@echo "[secpol] SEC_BOSCH_POLICY_FILE      = $(SEC_BOSCH_POLICY_FILE)"
	@echo "[secpol] SEC_ASW_POLICY_FILE        = $(SEC_ASW_POLICY_FILE)"
	@echo "[secpol] NOTE                       = ASW policy slot overridden for middleware testing"
	@echo "[secpol] SEC_VRTE_POLICY_FILE       = $(SEC_VRTE_POLICY_FILE)"
	@echo "[secpol] SEC_PLATFORM_POLICY_FILE   = $(SEC_PLATFORM_POLICY_FILE)"
	@echo "[secpol] CUSTOMER_POLICY_FILE       = $(CUSTOMER_POLICY_FILE)"
	@echo "[secpol] SEC_CUSTOMER_POLICY_FILE   = $(SEC_CUSTOMER_POLICY_FILE)"
	@echo "[secpol] SEC_DEFAULT_POLICY_FILE    = $(SEC_DEFAULT_POLICY_FILE)"
	@echo "[secpol] OUT_DIR                    = $(OUT_DIR)"
	@echo "[secpol] TARGET_SECPOL_BIN          = ${SRC_INSTALL_DIR}/var/tmp/secpol.bin"
	@echo "[secpol] ========================================================="

	secpolcompile -o ${OUT_DIR}/secpol.bin \
		${SEC_BOSCH_POLICY_FILE} \
		${SEC_ASW_POLICY_FILE} \
		${SEC_VRTE_POLICY_FILE} \
		${SEC_PLATFORM_POLICY_FILE} \
		${SEC_DEFAULT_POLICY_FILE} \
		${SEC_CUSTOMER_POLICY_FILE}
	$(Q)mkdir -p ${SRC_INSTALL_DIR}/var/tmp/
	$(Q)install -d ${SRC_INSTALL_DIR}/var/tmp/
	install $(OUT_DIR)/* ${SRC_INSTALL_DIR}/var/tmp/

clean:
	rm -f $(OUT_DIR)/*