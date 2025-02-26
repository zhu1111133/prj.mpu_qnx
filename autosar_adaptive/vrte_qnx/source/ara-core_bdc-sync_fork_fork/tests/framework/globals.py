#!/usr/bin/env python3
# ================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------
# Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy,
# use or distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ================================================================================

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

# name of the google test package
# Example: 'gtest_package_name' : 'googletest-vrte/1.11.1@vrte-ci/baselines'
# NOTE: The package name should be same the one provided in conanfile
default_gtest_package_name = "googletest-vrte/[~1.12.0]@vrte-ci/baselines"
gtest_package_name: str = test_configs.get(
    "gtest_package_name", default_gtest_package_name
)

test_bin_dirs = [ut_bin_dir, ct_bin_dir, bt_bin_dir]

lib_dir_tests = root_dir / "_bin" / "share" / "test" / "lib" / component
lib_dir = root_dir / "_bin" / "lib"
test_lib_dirs = [lib_dir, lib_dir_tests]

# Reports
qemu_log_dir = test_dir / "logs"
os.makedirs(str(qemu_log_dir), exist_ok=True)

test_rep_dir = root_dir / "_test_reports"
test_rep_dir.mkdir(parents=True, exist_ok=True)

# exclude files list
sca_excluded_files = test_configs.get("sca_excluded_files", None)
