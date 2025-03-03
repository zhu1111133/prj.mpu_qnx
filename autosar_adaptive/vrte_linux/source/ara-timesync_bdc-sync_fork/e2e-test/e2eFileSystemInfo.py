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

import testImageConstants as tic
from typing import List, Dict

# build_artifact_to_file_system_map would be redundant if the sub folders of the "_bin" folder would
# contain the same structure as the target
build_artifact_to_file_system_map: Dict = {
    tic.ara_timesync_bin_dir/'bin': tic.fs_extra_dir,
    tic.ara_timesync_bin_dir/'etc': tic.fs_extra_dir,
    tic.bin_dir/'lib': tic.fs_extra_dir,
    tic.ara_timesync_bin_dir.joinpath('share', 'tests', 'e2e', 'tsync-e2e_test'): tic.target_bin_dir,
    # The bottom line is required here because rb-aptpd2 is no longer automatically included in
    # the test image since system variant profile version 2.11.1.
    tic.tool_base_dir.joinpath('tsync-ptp-daemon', 'bin', 'rb-aptpd2'): tic.target_bin_dir
}
