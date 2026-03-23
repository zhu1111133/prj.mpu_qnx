.PHONY: menuconfig lunch save clean help

export HR_TOP_DIR=$(shell pwd)

SHELL := /bin/bash
CHIP_DIR =

KBUILD_SRC_DIR = ${HR_TOP_DIR}/build_tools/kbuild_tools
KBUILD_OUT_DIR = ${HR_TOP_DIR}/out/host/kbuild_tools
conf = ${KBUILD_OUT_DIR}/scripts/kconfig/conf
mconf = ${KBUILD_OUT_DIR}/scripts/kconfig/mconf

lunch_script = ${KBUILD_SRC_DIR}/lunch.sh
kconfig = ${HR_TOP_DIR}/device/common/kconfig_files/Kconfig
vendor_dir = ${HR_TOP_DIR}/device/horizon
chip_defconfig = ${vendor_dir}/${CHIP_DIR}/defconfig/

cur_board_config = ${HR_TOP_DIR}/out/.config
export KCONFIG_CONFIG=${cur_board_config}

BoardConfig =
save_target = ${chip_defconfig}/$(NAME)

lunch_menu:
	@echo "You're in configuration"
	@echo "Lunch menu...pick a combo:"
	@source $(lunch_script)

lunch:lunch_menu $(conf)
	@source  ${HR_TOP_DIR}/out/.env; \
	echo "You select CHIP=$$(echo $$REL_CHIP | tr '[a-z]' '[A-Z]') Config=$${BoardConfig}"; \
	$(conf) --defconfig=${vendor_dir}/$${CHIP_DIR}/defconfig/$${BoardConfig} $(kconfig) && \
	echo "export BOARD_CONFIG=\"$${BoardConfig}\"" >> ${cur_board_config}

gen_kconfigs:
	@${KBUILD_SRC_DIR}/gen_kconfigs.sh

check_defconfig_path:
	@mkdir -p ${HR_TOP_DIR}/out
	@echo "export CHIP_DIR=$(CHIP_DIR)" > ${HR_TOP_DIR}/out/.env
ifeq ($(wildcard ${chip_defconfig}),)
	$(info Usage: make CHIP_DIR=<chip dir name> <defconfig name>)
	$(info Path: ${chip_defconfig} Not found!)
	$(error Please provide correct CHIP_DIR!)
endif

$(conf): gen_kconfigs
	@mkdir -p ${KBUILD_OUT_DIR}
	make -C ${KBUILD_SRC_DIR}/src O=${KBUILD_OUT_DIR} config

$(mconf): gen_kconfigs
	@mkdir -p ${KBUILD_OUT_DIR}
	make -C ${KBUILD_SRC_DIR}/src O=${KBUILD_OUT_DIR} menuconfig

menuconfig:$(mconf)
	@$< $(kconfig)
	@echo "export BOARD_CONFIG=\".config (from make menuconfig)\"" >> ${cur_board_config}

%defconfig: check_defconfig_path $(conf)
	@echo "Building .config from $(CHIP_DIR)/defconfig/$@"
	$(conf) --defconfig=${chip_defconfig}/$@ $(kconfig)
	@echo "export BOARD_CONFIG=\"$@\"" >> ${cur_board_config}

save:
ifeq (${NAME},)
	$(error Please provide NAME with make CHIP_DIR=<chip dir name> NAME=<target defconfig name> save)
endif
ifeq (${CHIP_DIR},)
	$(error Please provide CHIP_DIR with make CHIP_DIR=<chip dir name> NAME=<target defconfig name> save)
endif
ifneq ($(wildcard $(cur_board_config)),)
	@cp -a $(cur_board_config) $(save_target)
	@sed -i '/export BOARD_CONFIG/d' $(save_target)
	@echo "save $(cur_board_config) to $(save_target)"
endif

help:
	@echo "Select Configuration: make or make lunch"
	@echo "Specify Configuration: make CHIP_DIR=<chip dir name> <defconfig name>"
	@echo "Save Configuration: make save CHIP_DIR=<chip dir name> NAME=<config name>"
	@echo "Clean Configuration: make clean"

clean:
	rm -rf ${cur_board_config}* ${HR_TOP_DIR}/out/generated_kconfigs
