#!/usr/bin/env python3
# ============================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------------------
# (c) [2023-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ============================================================================================

from pathlib import Path
import os
import json
from typing import List

# Image creation
root_dir = Path.cwd()
test_dir_name = "_test"
test_dir = root_dir / test_dir_name
fs_extra_dir = root_dir / "_fs_extra"
test_bin_dir = fs_extra_dir / "test" / "bin"
test_lib_dir = fs_extra_dir / "test" / "lib"
test_utils_dir = fs_extra_dir / "test" / "utils"
framework_dir = fs_extra_dir / "tests" / "framework"
system_variants_dir = root_dir / "_sys_variants"
tsan_suppressions_file = root_dir / "tests" / "common" / "tsan_suppressions.txt"

# Test artifacts
with open(root_dir.joinpath("tests", "testcfg.json"), encoding="utf-8") as config_file:
    test_configs = json.load(config_file)
component = test_configs["component"]
ut_bin_dir = root_dir.joinpath(*test_configs["ut_path"], component)
ct_bin_dir = root_dir.joinpath(*test_configs["ct_path"], component)
bt_bin_dir = root_dir.joinpath(*test_configs["bt_path"], component)

# list all conan runtime dependencies needed on the target
conan_runtime_dependencies: List[str] = test_configs["conan_runtime_dependencies"]
qnx_specific_dependencies: List[str] = test_configs["qnx_specific_dependencies"]
linux_specific_dependencies: List[str] = test_configs["linux_specific_dependencies"]

# name of the google test package
# Example: 'gtest_package_name' : 'googletest-vrte/1.11.1@vrte-ci/baselines'
# NOTE: The package name should be same the one provided in conanfile
default_gtest_package_name = "googletest-vrte/1.12.8/vrte-ci-prj10/stable"
gtest_package_name: str = test_configs.get(
    "gtest_package_name", default_gtest_package_name
)

# config directory
flatcfg_dir = root_dir / "_bin" / "tests" / "etc"

test_bin_dirs = [ut_bin_dir, ct_bin_dir, bt_bin_dir]

lib_dir_tests = root_dir / "_bin" / "share" / "test" / "lib" / component
lib_dir = root_dir / "_bin" / "lib"
test_lib_dirs = [lib_dir, lib_dir_tests]

# Reports
qemu_log_dir = test_dir / "logs"
os.makedirs(str(qemu_log_dir), exist_ok=True)

test_rep_dir = root_dir / "_test_reports"
test_rep_dir.mkdir(parents=True, exist_ok=True)

test_rep_dir_ut = test_rep_dir / "_ut_reports"
test_rep_dir_ut.mkdir(parents=True, exist_ok=True)

test_rep_dir_ct = test_rep_dir / "_ct_reports"
test_rep_dir_ct.mkdir(parents=True, exist_ok=True)

test_rep_dir_bt = test_rep_dir / "_bt_reports"
test_rep_dir_bt.mkdir(parents=True, exist_ok=True)

# exclude files list
sca_excluded_files = test_configs.get("sca_excluded_files", None)

# dsl directory (NOTE: make sure your _tool folder is presented)
dsl_dir = root_dir / "_tools" / "target_test_image" / "log-ecucfg-adaptor" / "studioartifacts" / "dsls"
