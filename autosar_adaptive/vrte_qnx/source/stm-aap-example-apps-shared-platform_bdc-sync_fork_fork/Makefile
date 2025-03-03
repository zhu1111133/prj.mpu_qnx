#!/usr/bin/make -f
#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

all: qnx

base_dir := $(dir $(realpath $(firstword $(MAKEFILE_LIST))))
variant_config_dir := ${base_dir}/_sys_variants
# ^2 is >=2.0.0 < 3.0.0
variant_config_version := 2.19.37

.PHONY: qnx
qnx: VARIANT = ${variant_config_dir}/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
qnx:
	( \
		. ~/venv/bin/activate && \
		conan install system_variant_profiles/[${variant_config_version}]@vrte-ci-prj10/stable -u && \
		conan install conanfile-apps.py -pr:b=default -pr:h="${VARIANT}" -u && \
		conan build conanfile-apps.py \
	)

.PHONY: linux
linux: VARIANT = ${variant_config_dir}/prp_class1_linux_qemu_x86_VRTEonLinux.quality
linux:
	( \
		. ~/venv/bin/activate && \
		conan install system_variant_profiles/[${variant_config_version}]@vrte-ci-prj10/stable -u && \
		conan install conanfile-apps.py -pr:b=default -pr:h="${VARIANT}" -u && \
		conan build conanfile-apps.py \
	)

.PHONY: incremental
incremental:
	( \
		. ~/venv/bin/activate && \
		conan build conanfile-apps.py \
	)

.PHONY: export_pkg
export_pkg:
	( \
		. ~/venv/bin/activate && \
		conan export-pkg conanfile-apps.py stm-test-prp-apps/latest@vrte-ci/baselines -f \
	)

.PHONY: clean
clean:
	rm -rf $(base_dir)_build $(base_dir)_bin
