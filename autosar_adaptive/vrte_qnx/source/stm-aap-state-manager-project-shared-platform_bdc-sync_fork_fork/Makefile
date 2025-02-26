#!/usr/bin/make -f
#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# ------------------------------ PREPARATION ---------------------------------------------
# Before start be sure to:
#    - run the requirements.txt. See also tests/README.md instructions.
#    - have locally the qemu-system (see also https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-Infrastructure/test-automation-tooling/latest/doc/user/reference.html#qemuctrl)
# ----------------------------------------------------------------------------------------

all: qnx

base_dir 			:= $(dir $(realpath $(firstword $(MAKEFILE_LIST))))
variant_dir			:= ${base_dir}/_sys_variants
build_dir_qnx		:= _build/qnx
build_dir_qnx_ut	:= _build/qnx_ut
build_dir_qnx_ct	:= _build/qnx_ct
build_dir_qnx_bt	:= _build/qnx_bt
build_dir_linux		:= _build/linux
build_dir_linux_ut	:= _build/linux_ut
build_dir_linux_ct	:= _build/linux_ct
build_dir_linux_bt	:= _build/linux_bt
# ^2 is >=2.0.0 < 3.0.0
variant_version 	:= [^2.0.0]
variant_channel		:= stable
variant_profile     := prp_class1_qnx_qemu_x86
datetime 			:= $(shell date +"%Y-%m-%d_%H-%M-%S")

CTC_FLAG :=
ifdef CTC
CTC_FLAG := --gen_ctc_report True
endif

# Ara-dev SCA flags:
ifeq ($(UPDATE),NO)
	NO_UPDATE := --no-update
endif

# AI_LICENSE_TLS for Astree 23.10 (uses TLS-encrypted connections)
# AI_LICENSE for old versions
ASTREE_LICENSE  := AI_LICENSE_TLS=rb-lic-astree.de.bosch.com@42426 AI_LICENSE=rb-lic-astree.de.bosch.com@42424

ASTREE_FLAGS 	:= --astree-profile phase3
COVERITY_FLAGS 	:= --coverity-profile phase3

ifeq ($(ASTREE),NO)
	ASTREE_FLAGS := --skip-astree
endif
ifeq ($(COVERITY),NO)
	COVERITY_FLAGS := --skip-coverity
endif

# Directory in which to store conan.lock files of successful conan installs.
# Use "conan install conanfile-daemon.py --lockfile PATH" to use it.
lockfile_backup_dir := ~/.conan-lockfiles/stm_project

lockfile_qnx	   		:= ${lockfile_backup_dir}/qnx.lock
lockfile_qnx_ut   		:= ${lockfile_backup_dir}/qnx-ut.lock
lockfile_qnx_ut_setup   := ${lockfile_backup_dir}/qnx-ut-setup.lock
lockfile_qnx_ct   		:= ${lockfile_backup_dir}/qnx-ct.lock
lockfile_qnx_ct_setup   := ${lockfile_backup_dir}/qnx-ct-setup.lock
lockfile_qnx_bt   		:= ${lockfile_backup_dir}/qnx-bt.lock
lockfile_qnx_bt_setup   := ${lockfile_backup_dir}/qnx-bt-setup.lock
lockfile_linux	   			:= ${lockfile_backup_dir}/linux.lock
lockfile_linux_ut   		:= ${lockfile_backup_dir}/linux-ut.lock
lockfile_linux_ut_setup   	:= ${lockfile_backup_dir}/linux-ut-setup.lock
lockfile_linux_ct   		:= ${lockfile_backup_dir}/linux-ct.lock
lockfile_linux_ct_setup   	:= ${lockfile_backup_dir}/linux-ct-setup.lock
lockfile_linux_bt   		:= ${lockfile_backup_dir}/linux-bt.lock
lockfile_linux_bt_setup   	:= ${lockfile_backup_dir}/linux-bt-setup.lock

########################################################################################################################
# QNX Build
########################################################################################################################
.PHONY: qnx
qnx: qnx-install qnx-build

.PHONY: qnx-lockfile
qnx-lockfile: qnx-install-lockfile qnx-build

.PHONY: qnx-install
qnx-install: VARIANT = ${base_dir}/${build_dir_qnx}/_sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx-install:
	( \
		. ~/venv/bin/activate; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_qnx}; \
		conan install conanfile-daemon.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_qnx}; \
	)

.PHONY: qnx-build
qnx-build: ${build_dir_qnx}/conanbuildinfo.txt
qnx-build: ${build_dir_qnx}/conanbuildinfo.cmake
qnx-build:
	( \
		. ~/venv/bin/activate; \
		export VRTE_FS_CACHE_DIR=~/vrte_fs_cache_dir; \
		export CCACHE_NOHASHDIR=true CCACHE_BASEDIR=${base_dir}; \
		conan build conanfile-daemon.py -bf ${build_dir_qnx}; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_qnx}/conan.lock ${lockfile_qnx}; \
	)

.PHONY: qnx-install-lockfile
qnx-install-lockfile:
	( \
		. ~/venv/bin/activate; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_qnx}; \
		conan install conanfile-daemon.py --lockfile ${lockfile_qnx} -if ${build_dir_qnx}; \
	)

.PHONY: qnx-update-dependencies
qnx-update-dependencies: VARIANT = ${base_dir}/${build_dir_qnx}/_sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx-update-dependencies:
	( \
		. ~/venv/bin/activate; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_qnx} -u; \
		conan install conanfile-daemon.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_qnx} -u; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_qnx}/conan.lock ${lockfile_qnx}; \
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

.PHONY: qnx-ut-lockfile
qnx-ut-lockfile: qnx-ut-install-lockfile qnx-ut-build-lockfile

.PHONY: qnx-ut-install
qnx-ut-install: VARIANT = ${base_dir}/${build_dir_qnx_ut}/_sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx-ut-install:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_ut}/_sys_variants; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_qnx_ut}; \
		conan install tests/VRTE_UT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_qnx_ut}; \
	)

.PHONY: qnx-ut-build
qnx-ut-build: ${build_dir_qnx_ut}/conanbuildinfo.cmake
qnx-ut-build: ${build_dir_qnx_ut}/conanbuildinfo.txt
qnx-ut-build:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_ut}/_sys_variants; \
		export VRTE_FS_CACHE_DIR=~/vrte_fs_cache_dir; \
		export CCACHE_NOHASHDIR=true CCACHE_BASEDIR=${base_dir}; \
		conan build tests/VRTE_UT/conanfile.py -bf ${build_dir_qnx_ut} && \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_qnx_ut}/conan.lock ${lockfile_qnx_ut}; \
		cp ${build_dir_qnx_ut}/_ut_tools/conan.lock ${lockfile_qnx_ut_setup}; \
	)

.PHONY: qnx-ut-install-lockfile
qnx-ut-install-lockfile:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_ut}/_sys_variants; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_qnx_ut}; \
		conan install tests/VRTE_UT/conanfile.py --lockfile ${lockfile_qnx_ut} -if ${build_dir_qnx_ut}; \
	)

.PHONY: qnx-ut-build-lockfile
qnx-ut-build-lockfile: ${build_dir_qnx_ut}/conanbuildinfo.cmake
qnx-ut-build-lockfile: ${build_dir_qnx_ut}/conanbuildinfo.txt
qnx-ut-build-lockfile:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_ut}/_sys_variants; \
		export VRTE_FS_CACHE_DIR=~/vrte_fs_cache_dir; \
		export CCACHE_NOHASHDIR=true CCACHE_BASEDIR=${base_dir}; \
		export UT_SETUP_LOCKFILE=${lockfile_qnx_ut_setup}; \
		conan build tests/VRTE_UT/conanfile.py -bf ${build_dir_qnx_ut}; \
	)

.PHONY: qnx-ut-update-dependencies
qnx-ut-update-dependencies: VARIANT = ${base_dir}/${build_dir_qnx_ut}/_sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx-ut-update-dependencies:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_ut}/_sys_variants; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_qnx_ut} -u; \
		conan install tests/VRTE_UT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_qnx_ut} -u; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_qnx_ut}/conan.lock ${lockfile_qnx_ut}; \
	)

.PHONY: qnx-ut-run
qnx-ut-run: ${build_dir_qnx_ut}/_ut/ut_run.py
qnx-ut-run:
	( \
		. ~/venv/bin/activate; \
		cd ${build_dir_qnx_ut}/_ut; \
		python3 -u ut_run.py ${CTC_FLAG}; \
	)

.PHONY: qnx-ut-report
qnx-ut-report: qnx-ut-run
qnx-ut-report:
	( \
		. ~/venv/bin/activate; \
		cd ${build_dir_qnx_ut}/_ut; \
		python3 -u ut_run.py --gen_ctc_report yes; \
	)

########################################################################################################################
# QNX CT
########################################################################################################################
.PHONY: qnx-ct
qnx-ct: qnx-ct-install qnx-ct-build

.PHONY: qnx-ct-lockfile
qnx-ct-lockfile: qnx-ct-install-lockfile qnx-ct-build-lockfile

.PHONY: qnx-ct-install
qnx-ct-install: VARIANT = ${base_dir}/${build_dir_qnx_ct}/_sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx-ct-install:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_ct}/_sys_variants; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_qnx_ct}; \
		conan install tests/VRTE_CT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_qnx_ct}; \
	)

.PHONY: qnx-ct-build
qnx-ct-build: ${build_dir_qnx_ct}/conanbuildinfo.cmake
qnx-ct-build: ${build_dir_qnx_ct}/conanbuildinfo.txt
qnx-ct-build:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_ct}/_sys_variants; \
		export VRTE_FS_CACHE_DIR=~/vrte_fs_cache_dir; \
		export CCACHE_NOHASHDIR=true CCACHE_BASEDIR=${base_dir}; \
		conan build tests/VRTE_CT/conanfile.py -bf ${build_dir_qnx_ct}; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_qnx_ct}/conan.lock ${lockfile_qnx_ct}; \
		cp ${build_dir_qnx_ct}/_ct_tools/conan.lock ${lockfile_qnx_ct_setup}; \
	)

.PHONY: qnx-ct-install-lockfile
qnx-ct-install-lockfile:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_ct}/_sys_variants; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_qnx_ct}; \
		conan install tests/VRTE_CT/conanfile.py --lockfile ${lockfile_qnx_ct} -if ${build_dir_qnx_ct}; \
	)

.PHONY: qnx-ct-build-lockfile
qnx-ct-build-lockfile: ${build_dir_qnx_ct}/conanbuildinfo.cmake
qnx-ct-build-lockfile: ${build_dir_qnx_ct}/conanbuildinfo.txt
qnx-ct-build-lockfile:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_ct}/_sys_variants; \
		export VRTE_FS_CACHE_DIR=~/vrte_fs_cache_dir; \
		export CCACHE_NOHASHDIR=true CCACHE_BASEDIR=${base_dir}; \
		export CT_SETUP_LOCKFILE=${lockfile_qnx_ct_setup}; \
		conan build tests/VRTE_CT/conanfile.py -bf ${build_dir_qnx_ct}; \
	)

.PHONY: qnx-ct-update-dependencies
qnx-ct-update-dependencies: VARIANT = ${base_dir}/${build_dir_qnx_ct}/_sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx-ct-update-dependencies:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_ct}/_sys_variants; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_qnx_ct} -u; \
		conan install tests/VRTE_CT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_qnx_ct} -u; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_qnx_ct}/conan.lock ${lockfile_qnx_ct}; \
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
# QNX BT
########################################################################################################################
.PHONY: qnx-bt
qnx-bt: qnx-bt-install qnx-bt-build

.PHONY: qnx-bt-lockfile
qnx-bt-lockfile: qnx-bt-install-lockfile qnx-bt-build-lockfile

.PHONY: qnx-bt-install
qnx-bt-install: _bin/stm-project/bin/rb-stm
qnx-bt-install: VARIANT = ${base_dir}/${build_dir_qnx_bt}/_sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx-bt-install:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}${build_dir_qnx_bt}/_sys_variants; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_qnx_bt}; \
		mv _bin _bin_backup; \
		conan install tests/VRTE_BT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_qnx_bt}; \
		mv _bin_backup _bin; \
		cp -rf _bin ${build_dir_qnx_bt}; \
	)

.PHONY: qnx-bt-build
qnx-bt-build: ${build_dir_qnx_bt}/conanbuildinfo.cmake
qnx-bt-build: ${build_dir_qnx_bt}/conanbuildinfo.txt
qnx-bt-build:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_bt}/_sys_variants; \
		export VRTE_FS_CACHE_DIR=~/vrte_fs_cache_dir; \
		export CCACHE_NOHASHDIR=true CCACHE_BASEDIR=${base_dir}; \
		conan build tests/VRTE_BT/conanfile.py -bf ${build_dir_qnx_bt}; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_qnx_bt}/conan.lock ${lockfile_qnx_bt}; \
		cp ${build_dir_qnx_bt}/_bt/_tools/conan.lock ${lockfile_qnx_bt_setup}; \
	)

.PHONY: qnx-bt-install-lockfile
qnx-bt-install-lockfile:
	( \
		. ~/venv/bin/activate; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_qnx_bt}; \
		mv _bin _bin_backup; \
		conan install tests/VRTE_BT/conanfile.py --lockfile ${lockfile_qnx_bt} -if ${build_dir_qnx_bt}; \
		mv _bin_backup _bin; \
		cp -rf _bin ${build_dir_qnx_bt}; \
	)

.PHONY: qnx-bt-build-lockfile
qnx-bt-build-lockfile: ${build_dir_qnx_bt}/conanbuildinfo.cmake
qnx-bt-build-lockfile: ${build_dir_qnx_bt}/conanbuildinfo.txt
qnx-bt-build-lockfile:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_bt}/_sys_variants; \
		export VRTE_FS_CACHE_DIR=~/vrte_fs_cache_dir; \
		export CCACHE_NOHASHDIR=true CCACHE_BASEDIR=${base_dir}; \
		export BT_SETUP_LOCKFILE=${lockfile_qnx_bt_setup}; \
		conan build tests/VRTE_BT/conanfile.py -bf ${build_dir_qnx_bt}; \
	)

.PHONY: qnx-bt-update-dependencies
qnx-bt-update-dependencies: VARIANT = ${base_dir}/${build_dir_qnx_bt}/_sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx-bt-update-dependencies:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_qnx_bt}/_sys_variants; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_qnx_bt} -u;\
		mv _bin _bin_backup; \
		conan install tests/VRTE_BT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_qnx_bt} -u; \
		mv _bin_backup _bin; \
		cp -rf _bin ${build_dir_qnx_bt}; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_qnx_bt}/conan.lock ${lockfile_qnx_bt}; \
	)

.PHONY: qnx-bt-run
qnx-bt-run: ${build_dir_qnx_bt}/_bt/qemu-config.json
qnx-bt-run:
	( \
		. ~/venv/bin/activate; \
		pytest tests/VRTE_BT/**/STM_*.py --log-cli-level=INFO --subdir ${build_dir_qnx_bt}/_bt; \
	)

########################################################################################################################
# LINUX BUILD
########################################################################################################################
.PHONY: linux
linux: linux-install linux-build

.PHONY: linux-lockfile
linux-lockfile: linux-install-lockfile linux-build

.PHONY: linux-install
linux-install: VARIANT = ${base_dir}/${build_dir_linux}/_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux-install:
	( \
		. ~/venv/bin/activate; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_linux}; \
		conan install conanfile-daemon.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_linux}; \
	)

.PHONY: linux-install-lockfile
linux-install-lockfile:
	( \
		. ~/venv/bin/activate; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_linux}; \
		conan install conanfile-daemon.py --lockfile ${lockfile_linux} -if ${build_dir_linux}; \
	)

.PHONY: linux-build
linux-build: ${build_dir_linux}/conanbuildinfo.cmake
linux-build: ${build_dir_linux}/conanbuildinfo.txt
linux-build:
	( \
		. ~/venv/bin/activate; \
		export VRTE_FS_CACHE_DIR=~/vrte_fs_cache_dir; \
		export CCACHE_NOHASHDIR=true CCACHE_BASEDIR=${base_dir}; \
		conan build conanfile-daemon.py -bf ${build_dir_linux}; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_linux}/conan.lock ${lockfile_linux}; \
	)

.PHONY: linux-update-dependencies
linux-update-dependencies: VARIANT = ${base_dir}/${build_dir_linux}/_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux-update-dependencies:
	( \
		. ~/venv/bin/activate; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_linux} -u; \
		conan install conanfile-daemon.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_linux} -u; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_linux}/conan.lock ${lockfile_linux}; \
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

.PHONY: linux-ut-lockfile
linux-ut-lockfile: linux-ut-install-lockfile linux-ut-build-lockfile

.PHONY: linux-ut-install
linux-ut-install: VARIANT = ${base_dir}/${build_dir_linux_ut}/_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux-ut-install:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_ut}/_sys_variants; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_linux_ut}; \
		conan install tests/VRTE_UT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_linux_ut}; \
	)

.PHONY: linux-ut-install-lockfile
linux-ut-install-lockfile:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_ut}/_sys_variants; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_linux_ut}; \
		conan install tests/VRTE_UT/conanfile.py --lockfile ${lockfile_linux_ut} -if ${build_dir_linux_ut}; \
	)

.PHONY: linux-ut-build
linux-ut-build: ${build_dir_linux_ut}/conanbuildinfo.cmake
linux-ut-build: ${build_dir_linux_ut}/conanbuildinfo.txt
linux-ut-build:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_ut}/_sys_variants; \
		export VRTE_FS_CACHE_DIR=~/vrte_fs_cache_dir; \
		export CCACHE_NOHASHDIR=true CCACHE_BASEDIR=${base_dir}; \
		conan build tests/VRTE_UT/conanfile.py -bf ${build_dir_linux_ut}; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_linux_ut}/conan.lock ${lockfile_linux_ut}; \
		cp ${build_dir_linux_ut}/_ut_tools/conan.lock ${lockfile_linux_ut_setup}; \
	)

.PHONY: linux-ut-build-lockfile
linux-ut-build-lockfile: ${build_dir_linux_ut}/conanbuildinfo.cmake
linux-ut-build-lockfile: ${build_dir_linux_ut}/conanbuildinfo.txt
linux-ut-build-lockfile:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_ut}/_sys_variants; \
		export VRTE_FS_CACHE_DIR=~/vrte_fs_cache_dir; \
		export CCACHE_NOHASHDIR=true CCACHE_BASEDIR=${base_dir}; \
		export UT_SETUP_LOCKFILE=${lockfile_linux_ut_setup}; \
		conan build tests/VRTE_UT/conanfile.py -bf ${build_dir_linux_ut}; \
	)

.PHONY: linux-ut-update-dependencies
linux-ut-update-dependencies: VARIANT = ${base_dir}/${build_dir_linux_ut}/_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux-ut-update-dependencies:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_ut}/_sys_variants; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_linux_ut} -u; \
		conan install tests/VRTE_UT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_linux_ut} -u; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_linux_ut}/conan.lock ${lockfile_linux_ut}; \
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

.PHONY: linux-ct-lockfile
linux-ct-lockfile: linux-ct-install-lockfile linux-ct-build-lockfile

.PHONY: linux-ct-install
linux-ct-install: VARIANT = ${base_dir}/${build_dir_linux_ct}/_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux-ct-install:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_ct}/_sys_variants; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_linux_ct}; \
		conan install tests/VRTE_CT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_linux_ct}; \
	)

.PHONY: linux-ct-install-lockfile
linux-ct-install-lockfile:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_ct}/_sys_variants; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_linux_ct}; \
		conan install tests/VRTE_CT/conanfile.py --lockfile ${lockfile_linux_ct} -if ${build_dir_linux_ct}; \
	)

.PHONY: linux-ct-build
linux-ct-build: ${build_dir_linux_ct}/conanbuildinfo.cmake
linux-ct-build: ${build_dir_linux_ct}/conanbuildinfo.txt
linux-ct-build:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_ct}/_sys_variants; \
		export VRTE_FS_CACHE_DIR=~/vrte_fs_cache_dir; \
		export CCACHE_NOHASHDIR=true CCACHE_BASEDIR=${base_dir}; \
		conan build tests/VRTE_CT/conanfile.py -bf ${build_dir_linux_ct}; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_linux_ct}/conan.lock ${lockfile_linux_ct}; \
		cp ${build_dir_linux_ct}/_ct_tools/conan.lock ${lockfile_linux_ct_setup}; \
	)

.PHONY: linux-ct-build-lockfile
linux-ct-build-lockfile: ${build_dir_linux_ct}/conanbuildinfo.cmake
linux-ct-build-lockfile: ${build_dir_linux_ct}/conanbuildinfo.txt
linux-ct-build-lockfile:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_ct}/_sys_variants; \
		export VRTE_FS_CACHE_DIR=~/vrte_fs_cache_dir; \
		export CCACHE_NOHASHDIR=true CCACHE_BASEDIR=${base_dir}; \
		export CT_SETUP_LOCKFILE=${lockfile_linux_ct_setup}; \
		conan build tests/VRTE_CT/conanfile.py -bf ${build_dir_linux_ct}; \
	)

.PHONY: linux-ct-update-dependencies
linux-ct-update-dependencies: VARIANT = ${base_dir}/${build_dir_linux_ct}/_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux-ct-update-dependencies:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_ct}/_sys_variants; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_linux_ct} -u; \
		conan install tests/VRTE_CT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_linux_ct} -u; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_linux_ct}/conan.lock ${lockfile_linux_ct}; \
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

# Examples for running only 1 CT
# python3 -u ct_run.py --tests <path> --trace True \
# python3 -u ct_run.py; \
# python3 -u ct_run.py --tests /opt/vrte/tests/ct/statemachinemanager --trace True \

########################################################################################################################
# LINUX BT
########################################################################################################################
.PHONY: linux-bt
linux-bt: linux-bt-install linux-bt-build

.PHONY: linux-bt-lockfile
linux-bt-lockfile: linux-bt-install-lockfile linux-bt-build-lockfile

.PHONY: linux-bt-install
linux-bt-install: VARIANT = ${base_dir}/${build_dir_linux_bt}/_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux-bt-install: _bin/stm-project/bin/rb-stm
linux-bt-install:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_bt}/_sys_variants; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_linux_bt}; \
		mv _bin _bin_backup; \
		conan install tests/VRTE_BT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_linux_bt}; \
		mv _bin_backup _bin; \
		cp -rf _bin ${build_dir_linux_bt}; \
	)

.PHONY: linux-bt-install-lockfile
linux-bt-install-lockfile:
	( \
		. ~/venv/bin/activate; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_linux_bt}; \
		mv _bin _bin_backup; \
		conan install tests/VRTE_BT/conanfile.py --lockfile ${lockfile_linux_bt} -if ${build_dir_linux_bt}; \
		mv _bin_backup _bin; \
		cp -rf _bin ${build_dir_linux_bt}; \
	)

.PHONY: linux-bt-build
linux-bt-build: ${build_dir_linux_bt}/conanbuildinfo.cmake
linux-bt-build: ${build_dir_linux_bt}/conanbuildinfo.txt
linux-bt-build:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_bt}/_sys_variants; \
		export VRTE_FS_CACHE_DIR=~/vrte_fs_cache_dir; \
		export CCACHE_NOHASHDIR=true CCACHE_BASEDIR=${base_dir}; \
		conan build tests/VRTE_BT/conanfile.py -bf ${build_dir_linux_bt}; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_linux_bt}/conan.lock ${lockfile_linux_bt}; \
		cp ${build_dir_linux_bt}/_bt/_tools/conan.lock ${lockfile_linux_bt_setup}; \
	)

.PHONY: linux-bt-build-lockfile
linux-bt-build-lockfile: ${build_dir_linux_bt}/conanbuildinfo.cmake
linux-bt-build-lockfile: ${build_dir_linux_bt}/conanbuildinfo.txt
linux-bt-build-lockfile:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_bt}/_sys_variants; \
		export VRTE_FS_CACHE_DIR=~/vrte_fs_cache_dir; \
		export CCACHE_NOHASHDIR=true CCACHE_BASEDIR=${base_dir}; \
		export BT_SETUP_LOCKFILE=${lockfile_linux_bt_setup}; \
		conan build tests/VRTE_BT/conanfile.py -bf ${build_dir_linux_bt}; \
	)

.PHONY: linux-bt-update-dependencies
linux-bt-update-dependencies: VARIANT = ${base_dir}/${build_dir_linux_bt}/_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux-bt-update-dependencies:
	( \
		. ~/venv/bin/activate; \
		export VARIANTDATAPACKAGENAME=${base_dir}/${build_dir_linux_bt}/_sys_variants; \
		conan install system_variant_profiles/${variant_version}@vrte-ci/${variant_channel} -if ${build_dir_linux_bt} -u; \
		mv _bin _bin_backup; \
		conan install tests/VRTE_BT/conanfile.py -pr:b=default -pr:h="${VARIANT}" -if ${build_dir_linux_bt} -u; \
		mv _bin_backup _bin; \
		cp -rf _bin ${build_dir_linux_bt}; \
		mkdir -p ${lockfile_backup_dir}; \
		cp ${build_dir_linux_bt}/conan.lock ${lockfile_linux_bt}; \
	)

.PHONY: linux-bt-run
linux-bt-run: ${build_dir_linux_bt}/_bt/qemu-config.json
linux-bt-run:
	( \
		. ~/venv/bin/activate; \
		pytest tests/VRTE_BT/**/STM_*.py --log-cli-level=INFO --subdir ${build_dir_linux_bt}/_bt; \
	)

# Examples for running only 1 BT
# pytest tests/VRTE_BT/**/STM_*.py --log-cli-level=INFO --subdir ${build_dir_linux_bt}/_bt; \
# pytest tests/VRTE_BT/VRTE_STM_StateMachine_BT_PRP/STM_StateMachineParallelFGStateChange.py --log-cli-level=INFO --subdir ${build_dir_linux_bt}/_bt; \
# pytest tests/VRTE_BT/VRTE_STM_StateMachine_BT_PRP/STM_StateMachineManager.py --log-cli-level=INFO --subdir ${build_dir_linux_bt}/_bt; \
# pytest tests/VRTE_BT/VRTE_STM_UpdateAllowedPlugin_BT_PRP/STM_UpdateAllowedService.py --log-cli-level=INFO --subdir ${build_dir_linux_bt}/_bt; \
# pytest tests/VRTE_BT/VRTE_STM_SOTA_BT_PRP/STM_SOTA.py --log-cli-level=INFO --subdir ${build_dir_linux_bt}/_bt; \
# pytest tests/VRTE_BT/VRTE_STM_Diagnostic_Error_Reporting_Interface_BT_PRP/STM_Diagnostic_Error_Reporting_Interface_BT_PRP.py --log-cli-level=INFO --subdir ${build_dir_linux_bt}/_bt; \


########################################################################################################################
# CLEAN
########################################################################################################################
.PHONY: clean
clean:
	@rm -rf $(base_dir)_build $(base_dir)_bin $(base_dir)_sca $(base_dir)_sys_variants $(base_dir)_test_qnx_aarch64 \
	       $(base_dir)_coverage_sym_files $(base_dir)_logs $(base_dir)_ara-dev.cache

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
sca_report_folder := _sca
sca_summary_report := "sca_summary_report.html"

PHONY: --sca-install
--sca-install:
	( \
		ara-dev variants install --version ${variant_version}@vrte-ci/${variant_channel}; \
		ara-dev setup --variant ${variant_profile}; \
	)
.PHONY: --sca-run
--sca-run:
	( \
		ara-dev build-software-binaries --install ${NO_UPDATE} && \
		${ASTREE_LICENSE} ara-dev sca run ${ASTREE_FLAGS} ${COVERITY_FLAGS} && \
		python3 tests/stmmonitor/sca_summary_report.py \
	)
	
# Install system variant, updates conan cache, builds project and runs SCA analysis
.PHONY: qnx-sca
qnx-sca: --sca-install --sca-run

# Build project & run SCA analysis
.PHONY: qnx-sca-incremental
qnx-sca-incremental: --sca-run

.PHONY: sca-help
sca-help:
	@echo "Usage : make qnx-sca/qnx-sca-incremental [UPDATE=NO] [ASTREE=NO] [COVERITY=NO]"
	@echo "    UPDATE, ASTREE & COVERITY are optional."
	@echo "    Skip SCA analysis with Astree by set ASTREE=NO"
	@echo "    Skip SCA analysis with Coverity by set COVERITY=NO"
	@echo "    Prevent conan cache from updating by set UPDATE=NO"
	@echo "    Output folder is \"${sca_report_folder}\""
	@echo "    Summary report is \"${sca_report_folder}/${sca_summary_report}\""
	@echo "    Examples:"
	@echo "        make qnx-sca                                  : Install sys-variant, update conan cache, build then run SCA analysis"
	@echo "        make qnx-sca-incremental UPDATE=NO            : Build and run SCA analysis without updating conan cache"
	@echo "        make qnx-sca-incremental ASTREE=NO UPDATE=NO  : Build and run SCA analysis (coverity only) without updating conan cache"
	@echo "Prerequistes : "
	@echo "    Install ara-dev 2.0.7"	
	@echo "        pip3 install --index-url https://pkgs.dev.azure.com/bosch-denso-common/_packaging/python-common/pypi/simple \\"
	@echo "        --extra-index-url https://pkgs.dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_packaging/python/pypi/simple/ ara_dev==2.0.7"
####################################
####################################
####################################

########################################################################################################################
# Generate Docs-As-Code
########################################################################################################################
.PHONY: doc
doc: SPHINXNEEDS_VERSION = 2.1.2
doc:
	( \
		. ~/venv/bin/activate; \
		conan install "vrte-process-bundle/[>0.0.0]@vrte-ci/stable" && \
		mkdir -p "${base_dir}_doc/doxygen/" && \
		doxygen Doxyfile && \
		chmod +x ${base_dir}scripts/do_gen_detail_design.py && \
		${base_dir}scripts/do_gen_detail_design.py && \
		docker run --rm -it --user $(shell id -u) -v $(base_dir)/_tools/process/docs-conf:/conf -v ${base_dir}:/sphinxneeds cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds:${SPHINXNEEDS_VERSION} sphinx-build -b html . build \
	)

