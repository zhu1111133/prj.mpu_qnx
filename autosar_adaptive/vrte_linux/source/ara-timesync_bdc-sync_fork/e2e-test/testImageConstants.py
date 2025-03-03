#!/usr/bin/python3
# ============================================================================
# C O P Y R I G H T
# ----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ============================================================================


from pathlib import Path
from typing import List, Dict
import sys

project_name = "ara-timesync"
project_root_dir: Path = Path.cwd()


# check if the execution is done from the root directory of the project
if not str(project_root_dir).split('/')[-1] == project_name:
    sys.exit(
        f"Execution has to happen relative to the project root folder '{project_name}'")

# conan/cmake
sys_variants_dir: Path = project_root_dir/'_sys_variants'
bin_dir: Path = project_root_dir/'_bin'
build_dir: Path = project_root_dir/'_build'

# test image
build_artifact_dir: Path = project_root_dir/'_test_artifacts'
tool_base_dir: Path = project_root_dir/'_tools'
test_image_dir: Path = project_root_dir/'_test_image'
tmp_dir: Path = project_root_dir/'_tmp'
test_dir: Path = Path(__file__).parent.resolve()
fs_extra_dir: Path = project_root_dir/'_fs_extra'

# test image file system content
target_bin_dir: Path = fs_extra_dir/'bin'
target_etc_dir: Path = fs_extra_dir/'etc'
target_lib_dir: Path = fs_extra_dir/'lib'

target_dir_structure: List = [
    target_bin_dir, target_etc_dir, target_lib_dir]


ara_timesync_bin_dir: Path = bin_dir/project_name
