#!/usr/bin/make -f
#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# Simply calling 'make' will build both architectures and unit tests for x86_64.
all: qnx

base_dir := $(dir $(realpath $(firstword $(MAKEFILE_LIST))))
variant_config_dir := ${base_dir}/_sys_variants
# ^2 is >=2.0.0 < 3.0.0
variant_config_version := ^2

# Directory in which to store conan.lock files of successful conan installs.
# Use "conan install conanfile-lib.py --lockfile PATH" to use it.
lockfile_backup_dir := ~/.conan-lockfiles/stm_generic

.PHONY: qnx
qnx: VARIANT = ${variant_config_dir}/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx:
	( \
		. ~/venv/bin/activate && \
		conan install system_variant_profiles/[${variant_config_version}]@vrte-ci-prj4/stable -u && \
		conan install conanfile-lib.py -pr:b=default -pr:h="${VARIANT}" -u && \
		mkdir -p ${lockfile_backup_dir} && \
		cp conan.lock ${lockfile_backup_dir}/conan-$@-$$(date +"%Y-%m-%d_%H-%M-%S").lock && \
		conan build conanfile-lib.py \
	)

.PHONY: qnx_incremental
qnx_incremental:
	( \
		. ~/venv/bin/activate && \
		conan build conanfile-lib.py \
	)

.PHONY: qnx_ut
qnx_ut: VARIANT = ${variant_config_dir}/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx_ut:
	( \
		. ~/venv/bin/activate && \
		export VARIANTDATAPACKAGENAME=${variant_config_dir} && \
		conan install system_variant_profiles/[${variant_config_version}]@vrte-ci-prj4/stable -u && \
		conan install tests/VRTE_UT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -u && \
		mkdir -p ${lockfile_backup_dir} && \
		cp conan.lock ${lockfile_backup_dir}/conan-$@-$$(date +"%Y-%m-%d_%H-%M-%S").lock && \
		conan build tests/VRTE_UT/conanfile.py \
	)

.PHONY: qnx_ut_incremental
qnx_ut_incremental:
	( \
		. ~/venv/bin/activate && \
		export VARIANTDATAPACKAGENAME=${variant_config_dir} && \
		conan build tests/VRTE_UT/conanfile.py \
	)

.PHONY: qnx_ct
qnx_ct: VARIANT = ${variant_config_dir}/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx_ct:
	( \
		. ~/venv/bin/activate && \
		export VARIANTDATAPACKAGENAME=${variant_config_dir} && \
		conan install system_variant_profiles/[${variant_config_version}]@vrte-ci-prj4/stable -u && \
		conan install tests/VRTE_CT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -u && \
		mkdir -p ${lockfile_backup_dir} && \
		cp conan.lock ${lockfile_backup_dir}/conan-$@-$$(date +"%Y-%m-%d_%H-%M-%S").lock && \
		conan build tests/VRTE_CT/conanfile.py \
	)

.PHONY: qnx_ct_incremental
qnx_ct_incremental:
	( \
		. ~/venv/bin/activate && \
		export VARIANTDATAPACKAGENAME=${variant_config_dir} && \
		conan build tests/VRTE_CT/conanfile.py \
	)

.PHONY: linux
linux: VARIANT = ${variant_config_dir}/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux:
	( \
		. ~/venv/bin/activate && \
		conan install system_variant_profiles/[${variant_config_version}]@vrte-ci/stable -u && \
		conan install conanfile-lib.py -pr:b=default -pr:h="${VARIANT}" -u && \
		mkdir -p ${lockfile_backup_dir} && \
		cp conan.lock ${lockfile_backup_dir}/conan-$@-$$(date +"%Y-%m-%d_%H-%M-%S").lock && \
		conan build conanfile-lib.py \
	)

.PHONY: linux_ut
linux_ut: VARIANT = ${variant_config_dir}/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux_ut:
	( \
		. ~/venv/bin/activate && \
		export VARIANTDATAPACKAGENAME=${variant_config_dir} && \
		conan install system_variant_profiles/[${variant_config_version}]@vrte-ci/stable -u && \
		conan install tests/VRTE_UT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -u && \
		mkdir -p ${lockfile_backup_dir} && \
		cp conan.lock ${lockfile_backup_dir}/conan-$@-$$(date +"%Y-%m-%d_%H-%M-%S").lock && \
		conan build tests/VRTE_UT/conanfile.py \
	)

.PHONY: linux_ct
linux_ct: VARIANT = ${variant_config_dir}/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux_ct:
	( \
		. ~/venv/bin/activate && \
		export VARIANTDATAPACKAGENAME=${variant_config_dir} && \
		conan install system_variant_profiles/[${variant_config_version}]@vrte-ci/stable -u && \
		conan install tests/VRTE_CT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -u && \
		mkdir -p ${lockfile_backup_dir} && \
		cp conan.lock ${lockfile_backup_dir}/conan-$@-$$(date +"%Y-%m-%d_%H-%M-%S").lock && \
		conan build tests/VRTE_CT/conanfile.py \
	)

.PHONY: export_pkg
export_pkg:
	( \
		. ~/venv/bin/activate && \
		conan export-pkg conanfile-lib.py stm-generic-lib/latest@vrte-ci-prj4/stable -f \
	)

.PHONY: doc
doc: SPHINXNEEDS_VERSION = 1.3.0
doc:
	( \
		mkdir -p "${base_dir}_doc/doxygen/" && \
		doxygen Doxyfile && \
		chmod +x ${base_dir}scripts/do_gen_detail_design.py && \
		${base_dir}scripts/do_gen_detail_design.py && \
		docker run --rm -it --user $(shell id -u) -v ${base_dir}:/sphinxneeds cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds:${SPHINXNEEDS_VERSION} sphinx-build -b html . build \
	)

.PHONY: clean
clean:
	rm -rf $(base_dir)_build $(base_dir)_bin

####################################
######## SCA related targets #######
####################################
#ref : 
#https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_wiki/wikis/VRTE-Adaptive.wiki/2365/Development-environment?anchor=run-static-code-analysis-(sca%2C-astree)

sca_license_srv := "rb-lic-astree.de.bosch.com@42424"
sca_severity_extended := All
sca_qnx_aarch64_output_directory := _test_qnx_aarch64
#read out source paths from pipeline config, in case not exist use default
sca_source_paths_default := "libs"
sca_source_paths_from_pipeline := $(shell grep 'SCAIncludes'  azure-pipelines_VRTE_stm-aap-state-manager.yml | grep -o "\".*\"")
sca_source_paths := $(if $(sca_source_paths_from_pipeline),$(sca_source_paths_from_pipeline),$(sca_source_paths_default))

ifneq  (${LEVEL},)
sca_severity := ${LEVEL}
else
sca_severity := ${sca_severity_extended}
endif

#Note: GUI part was extracted by interpreting launch_astree_json_azure.sh file
.PHONY: --qnx_sca_generic
--qnx_sca_generic:
	( \
		. ~/venv/bin/activate && \
		. ./activate.sh && \
		cp _build/compile_commands.json ./. && \
		export AI_LICENSE=${sca_license_srv} && \
		compile_commands_post_process.py && \
		launch_astree_config_prepare.sh && \
		cd ${sca_qnx_aarch64_output_directory} && \
		Update_Sca_dax_data.py ../ && \
		cd .. && \
		(if [ -z "${GUI}" ]; then \
		    launch_astree_json_azure.sh --min-severity=${sca_severity} "${sca_source_paths}"; \
		else \
			export ASTREE_JSON_IMPORT=ON && \
			printenv SCA_WRAPPER_PATH | \
			xargs -I{} python3 {}/astree_launcher/create_astree_config.py --min-severity=${sca_severity} "." "./${sca_qnx_aarch64_output_directory}" "${sca_source_paths}" && \
			alauncher --temp-server ${sca_qnx_aarch64_output_directory}/astree_config.dax; \
		fi) && \
		rm -f compile_commands.json \
	)

#does not refresh conan cache, builds the project and runs SCA analysis
.PHONY: qnx_sca_incremental
qnx_sca_incremental: export CMAKE_EXPORT_COMPILE_COMMANDS = ON
qnx_sca_incremental: qnx_incremental --qnx_sca_generic

#updates conan cache, builds project and runs SCA analysis
.PHONY: qnx_sca
qnx_sca: export CMAKE_EXPORT_COMPILE_COMMANDS = ON
qnx_sca: qnx --qnx_sca_generic

.PHONY: sca_help
sca_help:
	@echo "Usage : make qnx_sca/qnx_sca_incremental [GUI=ON] [LEVEL=1-9/All]"
	@echo "    GUI and LEVEL are optional. By default No GUI and Severtiy LEVEL is \"All\" (Extended SCA)"
	@echo "    Setting GUI to any value activates GUI mode."
	@echo "    For non-extended SCA reports LEVEL can be set to 9"
	@echo "    Output folder is \"${sca_qnx_aarch64_output_directory}\" or \"_quality_qnx_aarch64\""
	@echo "    Examples:"
	@echo "        make qnx_sca                     : Update conan cache, build then run extended analysis, non-gui, severity=All"
	@echo "        make qnx_sca_incremental         : Build and run extended analysis without updating conan cache, non-gui, severity=All"
	@echo "        GUI=ON make qnx_sca_incremental  : Build and run extended analysis without updating conan cache, GUI, severity=All"
	@echo "        LEVEL=9 make qnx_sca_incremental : Build and run non-extended analysis without updating conan cache, non-gui, severity=9"
	@echo "Prerequistes : "
	@echo "        sudo apt install rsync           : required in launch_astree_json_azure.sh (non-gui mode)"
	@echo "        sudo apt install libopengl0      : required for GU mode on Ubuntu"
####################################
####################################
####################################