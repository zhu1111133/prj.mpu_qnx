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

all: qnx

base_dir 			:= $(dir $(realpath $(firstword $(MAKEFILE_LIST))))
variant_dir			:= ${base_dir}/_sys_variants
build_dir_qnx		:= _build/qnx
build_dir_qnx_ut	:= _build/qnx_ut
build_dir_qnx_ct	:= _build/qnx_ct
build_dir_qnx_qt	:= _build/qnx_qt
build_dir_linux		:= _build/linux
build_dir_linux_ut	:= _build/linux_ut
build_dir_linux_ct	:= _build/linux_ct
build_dir_linux_qt	:= _build/linux_qt
# ^2 is >=2.0.0 < 3.0.0
variant_version 	:= ^2
datetime 			:= $(shell date +"%Y-%m-%d_%H-%M-%S")

CTC_FLAG :=
ifdef CTC
CTC_FLAG := --gen_ctc_report True
endif

# Directory in which to store conan.lock files of successful conan installs.
# Use "conan install conanfile-daemon.py --lockfile PATH" to use it.
lockfile_backup_dir := ~/.conan-lockfiles/stm_project

########################################################################################################################
# QNX Build
########################################################################################################################
.PHONY: qnx
qnx: qnx-install qnx-build

.PHONY: qnx-install
qnx-install: VARIANT = ${base_dir}/${build_dir_qnx}/_sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx-install:
	( \
		. ~/venv/bin/activate && \
		conan install system_variant_profiles/[${variant_version}]@vrte-ci/stable -if ${build_dir_qnx}; \
		conan install conanfile-daemon.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_qnx}; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_qnx}/conan.lock ${lockfile_backup_dir}/conan-$@-${datetime}.lock; \
	)

.PHONY: qnx-build
qnx-build: ${build_dir_qnx}/conanbuildinfo.txt
qnx-build: ${build_dir_qnx}/conanbuildinfo.cmake
qnx-build:
	( \
		. ~/venv/bin/activate; \
		conan build conanfile-daemon.py -bf ${build_dir_qnx}; \
	)

.PHONY: qnx-update-dependencies
qnx-update-dependencies: VARIANT = ${base_dir}/${build_dir_qnx}/_sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx-update-dependencies:
	( \
		. ~/venv/bin/activate; \
		conan install system_variant_profiles/[${variant_version}]@vrte-ci/stable -if ${build_dir_qnx} -u; \
		conan install conanfile-daemon.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_qnx} -u; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_qnx}/conan.lock ${lockfile_backup_dir}/conan-$@-${datetime}.lock; \
	)

.PHONY: qnx-make
qnx-make: ${build_dir_qnx}/_build/Makefile
qnx-make:
	( \
		. ~/venv/bin/activate; \
		cd ${build_dir_qnx}/_build; \
		source ../activate.sh; \
		make -j4; \
	)

########################################################################################################################
# QNX UT
########################################################################################################################
.PHONY: qnx-ut
qnx-ut: qnx-ut-install qnx-ut-build

.PHONY: qnx-ut-install
qnx-ut-install: VARIANT = ${base_dir}/${build_dir_qnx_ut}/_sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx-ut-install:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_ut}/_sys_variants; \
		conan install system_variant_profiles/[${variant_version}]@vrte-ci/stable -if ${build_dir_qnx_ut}; \
		conan install tests/VRTE_UT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_qnx_ut}; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_qnx_ut}/conan.lock ${lockfile_backup_dir}/conan-$@-${datetime}.lock; \
	)

.PHONY: qnx-ut-build
qnx-ut-build: ${build_dir_qnx_ut}/conanbuildinfo.cmake
qnx-ut-build: ${build_dir_qnx_ut}/conanbuildinfo.txt
qnx-ut-build:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_ut}/_sys_variants; \
		conan build tests/VRTE_UT/conanfile.py -bf ${build_dir_qnx_ut}; \
	)

.PHONY: qnx-ut-update-dependencies
qnx-ut-update-dependencies: VARIANT = ${base_dir}/${build_dir_qnx_ut}/_sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx-ut-update-dependencies:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_ut}/_sys_variants; \
		conan install system_variant_profiles/[${variant_version}]@vrte-ci/stable -if ${build_dir_qnx_ut} -u; \
		conan install tests/VRTE_UT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_qnx_ut} -u; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_qnx_ut}/conan.lock ${lockfile_backup_dir}/conan-$@-${datetime}.lock; \
	)

.PHONY: qnx-ut-run
qnx-ut-run: ${build_dir_qnx_ut}/_ut/ut_run.py
qnx-ut-run:
	( \
		. ~/venv/bin/activate; \
		cd ${build_dir_qnx_ut}/_ut; \
		python3 -u ut_run.py ${CTC_FLAG}; \
	)

########################################################################################################################
# QNX CT
########################################################################################################################
.PHONY: qnx-ct
qnx-ct: qnx-ct-install qnx-ct-build

.PHONY: qnx-ct-install
qnx-ct-install: VARIANT = ${base_dir}/${build_dir_qnx_ct}/_sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx-ct-install:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_ct}/_sys_variants; \
		conan install system_variant_profiles/[${variant_version}]@vrte-ci/stable -if ${build_dir_qnx_ct}; \
		conan install tests/VRTE_CT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_qnx_ct}; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_qnx_ct}/conan.lock ${lockfile_backup_dir}/conan-$@-${datetime}.lock; \
	)

.PHONY: qnx-ct-build
qnx-ct-build: ${build_dir_qnx_ct}/conanbuildinfo.cmake
qnx-ct-build: ${build_dir_qnx_ct}/conanbuildinfo.txt
qnx-ct-build:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_ct}/_sys_variants; \
		conan build tests/VRTE_CT/conanfile.py -bf ${build_dir_qnx_ct}; \
	)

.PHONY: qnx-ct-update-dependencies
qnx-ct-update-dependencies: VARIANT = ${base_dir}/${build_dir_qnx_ct}/_sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx-ct-update-dependencies:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_ct}/_sys_variants; \
		conan install system_variant_profiles/[${variant_version}]@vrte-ci/stable -if ${build_dir_qnx_ct} -u; \
		conan install tests/VRTE_CT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_qnx_ct} -u; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_qnx_ct}/conan.lock ${lockfile_backup_dir}/conan-$@-${datetime}.lock; \
	)

.PHONY: qnx-ct-run
qnx-ct-run: ${build_dir_qnx_ct}/_ct/ct_run.py
qnx-ct-run:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_ct}/_sys_variants; \
		cd ${build_dir_qnx_ct}/_ct; \
		python3 -u ct_run.py; \
	)

########################################################################################################################
# QNX QT
########################################################################################################################
.PHONY: qnx-qt
qnx-qt: qnx-qt-install qnx-qt-build

.PHONY: qnx-qt-install
qnx-qt-install: _bin/stm-project/bin/rb-stm
qnx-qt-install: VARIANT = ${base_dir}/${build_dir_qnx_qt}/_sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx-qt-install:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_qt}/_sys_variants; \
		conan install system_variant_profiles/[${variant_version}]@vrte-ci/stable -if ${build_dir_qnx_qt}; \
		mv _bin _bin_backup; \
		conan install tests/VRTE_QT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_qnx_qt}; \
		mv _bin_backup _bin; \
		cp -rf _bin ${build_dir_qnx_qt}; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_qnx_qt}/conan.lock ${lockfile_backup_dir}/conan-$@-${datetime}.lock; \
	)

.PHONY: qnx-qt-build
qnx-qt-build: ${build_dir_qnx_qt}/conanbuildinfo.cmake
qnx-qt-build: ${build_dir_qnx_qt}/conanbuildinfo.txt
qnx-qt-build:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_qt}/_sys_variants; \
		conan build tests/VRTE_QT/conanfile.py -bf ${build_dir_qnx_qt}; \
	)

.PHONY: qnx-qt-update-dependencies
qnx-qt-update-dependencies: _bin/stm-project/bin/rb-stm
qnx-qt-update-dependencies: VARIANT = ${base_dir}/${build_dir_qnx_qt}/_sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx-qt-update-dependencies:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_qt}/_sys_variants; \
		conan install system_variant_profiles/[${variant_version}]@vrte-ci/stable -if ${build_dir_qnx_qt}; -u \
		mv _bin _bin_backup; \
		conan install tests/VRTE_QT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_qnx_qt}; -u \
		mv _bin_backup _bin; \
		cp -rf _bin ${build_dir_qnx_qt}; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_qnx_qt}/conan.lock ${lockfile_backup_dir}/conan-$@-${datetime}.lock; \
	)

.PHONY: qnx-qt-run
qnx-qt-run: ${build_dir_qnx_qt}/_qt/STM_SmokeTest.py
qnx-qt-run:
	( \
		. ~/venv/bin/activate; \
		cd ${build_dir_qnx_qt}/_qt; \
		pytest STM_*; \
	)

########################################################################################################################
# LINUX BUILD
########################################################################################################################
.PHONY: linux
linux: linux-install linux-build

.PHONY: linux-install
linux-install: VARIANT = ${base_dir}/${build_dir_linux}/_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux-install:
	( \
		. ~/venv/bin/activate && \
		conan install system_variant_profiles/[${variant_version}]@vrte-ci/stable -if ${build_dir_linux}; \
		conan install conanfile-daemon.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_linux}; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_linux}/conan.lock ${lockfile_backup_dir}/conan-$@-${datetime}.lock; \
	)

.PHONY: linux-build
linux-build: ${build_dir_linux}/conanbuildinfo.cmake
linux-build: ${build_dir_linux}/conanbuildinfo.txt
linux-build:
	( \
		. ~/venv/bin/activate; \
		conan build conanfile-daemon.py -bf ${build_dir_linux}; \
	)

.PHONY: linux-update-dependencies
linux-update-dependencies: VARIANT = ${base_dir}/${build_dir_linux}/_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux-update-dependencies:
	( \
		. ~/venv/bin/activate; \
		conan install system_variant_profiles/[${variant_version}]@vrte-ci/stable -if ${build_dir_linux} -u; \
		conan install conanfile-daemon.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_linux} -u; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_linux}/conan.lock ${lockfile_backup_dir}/conan-$@-${datetime}.lock; \
	)

.PHONY: linux-make
linux-make: ${build_dir_linux}/_build/Makefile
linux-make:
	( \
		. ~/venv/bin/activate; \
		cd ${build_dir_linux}/_build; \
		source ../activate.sh; \
		make -j4; \
	)

########################################################################################################################
# LINUX UT
########################################################################################################################
.PHONY: linux-ut
linux-ut: linux-ut-install linux-ut-build

.PHONY: linux-ut-install
linux-ut-install: VARIANT = ${base_dir}/${build_dir_linux_ut}/_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux-ut-install:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_ut}/_sys_variants; \
		conan install system_variant_profiles/[${variant_version}]@vrte-ci/stable -if ${build_dir_linux_ut}; \
		conan install tests/VRTE_UT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_linux_ut}; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_linux_ut}/conan.lock ${lockfile_backup_dir}/conan-$@-${datetime}.lock; \
	)

.PHONY: linux-ut-build
linux-ut-build: ${build_dir_linux_ut}/conanbuildinfo.cmake
linux-ut-build: ${build_dir_linux_ut}/conanbuildinfo.txt
linux-ut-build:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_ut}/_sys_variants; \
		conan build tests/VRTE_UT/conanfile.py -bf ${build_dir_linux_ut}; \
	)

.PHONY: linux-ut-update-dependencies
linux-ut-update-dependencies: VARIANT = ${base_dir}/${build_dir_linux_ut}/_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux-ut-update-dependencies:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_ut}/_sys_variants; \
		conan install system_variant_profiles/[${variant_version}]@vrte-ci/stable -if ${build_dir_linux_ut} -u; \
		conan install tests/VRTE_UT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_linux_ut} -u; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_linux_ut}/conan.lock ${lockfile_backup_dir}/conan-$@-${datetime}.lock; \
	)

.PHONY: linux-ut-run
linux-ut-run: ${build_dir_linux_ut}/_ut/ut_run.py
linux-ut-run:
	( \
		. ~/venv/bin/activate; \
		cd ${build_dir_linux_ut}/_ut; \
		python3 -u ut_run.py ${CTC_FLAG}; \
	)

########################################################################################################################
# LINUX CT
########################################################################################################################
.PHONY: linux-ct
linux-ct: linux-ct-install linux-ct-build

.PHONY: linux-ct-install
linux-ct-install: VARIANT = ${base_dir}/${build_dir_linux_ct}/_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux-ct-install:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_ct}/_sys_variants; \
		conan install system_variant_profiles/[${variant_version}]@vrte-ci/stable -if ${build_dir_linux_ct}; \
		conan install tests/VRTE_CT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_linux_ct}; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_linux_ct}/conan.lock ${lockfile_backup_dir}/conan-$@-${datetime}.lock; \
	)

.PHONY: linux-ct-build
linux-ct-build: ${build_dir_linux_ct}/conanbuildinfo.cmake
linux-ct-build: ${build_dir_linux_ct}/conanbuildinfo.txt
linux-ct-build:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_ct}/_sys_variants; \
		conan build tests/VRTE_CT/conanfile.py -bf ${build_dir_linux_ct}; \
	)

.PHONY: linux-ct-update-dependencies
linux-ct-update-dependencies: VARIANT = ${base_dir}/${build_dir_linux_ct}/_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux-ct-update-dependencies:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_ct}/_sys_variants; \
		conan install system_variant_profiles/[${variant_version}]@vrte-ci/stable -if ${build_dir_linux_ct} -u; \
		conan install tests/VRTE_CT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_linux_ct} -u; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_linux_ct}/conan.lock ${lockfile_backup_dir}/conan-$@-${datetime}.lock; \
	)

.PHONY: linux-ct-run
linux-ct-run: ${build_dir_linux_ct}/_ct/ct_run.py
linux-ct-run:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_ct}/_sys_variants; \
		cd ${build_dir_linux_ct}/_ct; \
		python3 -u ct_run.py; \
	)

########################################################################################################################
# LINUX QT
########################################################################################################################
.PHONY: linux-qt
linux-qt: linux-qt-install linux-qt-build

.PHONY: linux-qt-install
linux-qt-install: VARIANT = ${base_dir}/${build_dir_linux_qt}/_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux-qt-install: _bin/stm-project/bin/rb-stm
linux-qt-install:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_qt}/_sys_variants; \
		conan install system_variant_profiles/[${variant_version}]@vrte-ci/stable -if ${build_dir_linux_qt}; \
		mv _bin _bin_backup; \
		conan install tests/VRTE_QT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_linux_qt}; \
		mv _bin_backup _bin; \
		cp -rf _bin ${build_dir_linux_qt}; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_linux_qt}/conan.lock ${lockfile_backup_dir}/conan-$@-${datetime}.lock; \
	)

.PHONY: linux-qt-build
linux-qt-build: ${build_dir_linux_qt}/conanbuildinfo.cmake
linux-qt-build: ${build_dir_linux_qt}/conanbuildinfo.txt
linux-qt-build:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_qt}/_sys_variants; \
		conan build tests/VRTE_QT/conanfile.py -bf ${build_dir_linux_qt}; \
	)

.PHONY: linux-qt-update-dependencies
linux-qt-update-dependencies: VARIANT = ${base_dir}/${build_dir_linux_qt}/_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux-qt-update-dependencies: _bin/stm-project/bin/rb-stm
linux-qt-update-dependencies:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_qt}/_sys_variants; \
		conan install system_variant_profiles/[${variant_version}]@vrte-ci/stable -if ${build_dir_linux_qt}; -u \
		mv _bin _bin_backup; \
		conan install tests/VRTE_QT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_linux_qt}; -u \
		mv _bin_backup _bin; \
		cp -rf _bin ${build_dir_linux_qt}; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_linux_qt}/conan.lock ${lockfile_backup_dir}/conan-$@-${datetime}.lock; \
	)

.PHONY: linux-qt-run
linux-qt-run: ${build_dir_linux_qt}/_qt/STM_SmokeTest.py
linux-qt-run:
	( \
		. ~/venv/bin/activate; \
		cd ${build_dir_linux_qt}/_qt; \
		pytest STM_*; \
	)

########################################################################################################################
# CLEAN
########################################################################################################################
.PHONY: clean
clean:
	rm -rf $(base_dir)_build $(base_dir)_bin

qemu_port := 2210
qemu_host := "localhost"
qemu_user := "root"
qemu_pass := "root"
ssh_cmd = sshpass -p ${qemu_pass} ssh ${qemu_user}@${qemu_host} -p ${qemu_port}
scp_cmd = sshpass -p ${qemu_pass} scp -P ${qemu_port}

.PHONY: create-fsm-uts
create-fsm-uts:
	for f in $$(find extras/plugins -name "*.fsm"); do \
		./scripts/fsm_parser/fsm_parser.py -u $$f; \
	done

.PHONY: create-fsm-diagrams
create-fsm-diagrams:
	for f in $$(find extras/plugins -name "*.fsm"); do \
		./scripts/fsm_parser/fsm_parser.py -p -i $$f; \
	done

####################################
######## SCA related targets #######
####################################
#ref : 
#https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_wiki/wikis/VRTE-Adaptive.wiki/2365/Development-environment?anchor=run-static-code-analysis-(sca%2C-astree)

sca_license_srv := "rb-lic-astree.de.bosch.com@42424"
sca_severity_extended := All
sca_qnx_aarch64_output_directory := _test_qnx_aarch64
#read out source paths from pipeline config, in case not exist use default
sca_source_paths_default := "src extras"
sca_source_paths_from_pipeline := $(shell grep 'SCAIncludes'  azure-pipelines_stm-aap-state-manager-project-shared-platform.yml | grep -o "\".*\"")
sca_source_paths := $(if $(sca_source_paths_from_pipeline),$(sca_source_paths_from_pipeline),$(sca_source_paths_default))

ifneq  (${LEVEL},)
sca_severity := ${LEVEL}
else
sca_severity := ${sca_severity_extended}
endif

#Note: GUI part was extracted by interpreting launch_astree_json_azure.sh file
.PHONY: --qnx-sca-generic
--qnx-sca-generic:
	( \
		. ~/venv/bin/activate && \
		. ${build_dir_qnx}/activate.sh && \
		cp ${build_dir_qnx}/_build/compile_commands.json ./. && \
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
		rm -f compile_commands.json Test.cpp \
	)

#does not refresh conan cache, builds the project and runs SCA analysis
.PHONY: qnx-sca-incremental
qnx-sca-incremental: export CMAKE_EXPORT_COMPILE_COMMANDS = ON
qnx-sca-incremental: qnx-build --qnx-sca-generic

#updates conan cache, builds project and runs SCA analysis
.PHONY: qnx-sca
qnx-sca: export CMAKE_EXPORT_COMPILE_COMMANDS = ON
qnx-sca: qnx-update-dependencies qnx-build --qnx-sca-generic

.PHONY: sca-help
sca-help:
	@echo "Usage : make qnx-sca/qnx-sca-incremental [GUI=ON] [LEVEL=1-9/All]"
	@echo "    GUI and LEVEL are optional. By default No GUI and Severtiy LEVEL is \"All\" (Extended SCA)"
	@echo "    Setting GUI to any value activates GUI mode."
	@echo "    For non-extended SCA reports LEVEL can be set to 9"
	@echo "    Output folder is \"${sca_qnx_aarch64_output_directory}\" or \"_quality_qnx_aarch64\""
	@echo "    Examples:"
	@echo "        make qnx-sca                     : Update conan cache, build then run extended analysis, non-gui, severity=All"
	@echo "        make qnx-sca-incremental         : Build and run extended analysis without updating conan cache, non-gui, severity=All"
	@echo "        GUI=ON make qnx-sca-incremental  : Build and run extended analysis without updating conan cache, GUI, severity=All"
	@echo "        LEVEL=9 make qnx-sca-incremental : Build and run non-extended analysis without updating conan cache, non-gui, severity=9"
	@echo "Prerequistes : "
	@echo "        sudo apt install rsync           : required in launch_astree_json_azure.sh (non-gui mode)"
	@echo "        sudo apt install libopengl0      : required for GU mode on Ubuntu"
####################################
####################################
####################################