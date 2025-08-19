#!/usr/bin/env python3
# ================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------
# (c) [2024] ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy,
# use or distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ================================================================================

from typing import List, Dict
from pathlib import Path
import sys

project_name = "ara-timesync"
project_root_dir: Path = Path.cwd()

# known configurations (index 0 is default)
known_configurations = ['AUTOSARconfig1', 'AUTOSARconfig2', 'AUTOSARconfig3', 'AUTOSARconfig4']

# check if the execution is done from the root directory of the project
if not str(project_root_dir).split('/')[-1] == project_name:
    sys.exit(
        f"Execution has to happen relative to the project root folder '{project_name}'")

# conan/cmake
sys_variants_dir: Path = project_root_dir/'_sys_variants'
bin_dir: Path = project_root_dir/'_bin'
flatcfg_bin_dir: Path = bin_dir/'tests/etc/tsync-e2e_test/tsyncd'
flatcfg_cfg_name = known_configurations[0]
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

# set config if arg was specified
if(len(sys.argv) > 1):
    if(sys.argv[1] in known_configurations):
        flatcfg_cfg_name = sys.argv[1]
    else:
        sys.exit(f"Unknown configuration: {sys.argv[1]}!")

# build_artifact_to_file_system_map would be redundant if the sub folders of the "_bin" folder would
# contain the same structure as the target
build_artifact_to_file_system_map: Dict = {
    ara_timesync_bin_dir/'bin': fs_extra_dir,
    bin_dir/'lib': fs_extra_dir,
    ara_timesync_bin_dir.joinpath('share', 'tests', 'e2e', 'tsync-e2e_test'): target_bin_dir,
    # The bottom line is required here because rb-aptpd2 is no longer automatically included in
    # the test image since system variant profile version 2.11.1.
    tool_base_dir.joinpath('tsync-ptp-daemon', 'rb-aptpd2', 'bin', 'rb-aptpd2'): target_bin_dir,
    flatcfg_bin_dir.joinpath(f"tsync__Machine{flatcfg_cfg_name}_flatcfg.bin") : target_etc_dir
}
