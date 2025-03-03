#!/usr/bin/env python3
# ============================================================================
# C O P Y R I G H T
# ----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ============================================================================

import pytest
from funtatoo import utils
from funtatoo import globals as cfg


@pytest.mark.parametrize("test", utils.find_in(cfg.bt_bin_dir))
def test_bt(connect_to_target, test):

    print("test", cfg.bt_bin_dir)
    name = test
    client, env, path, report_dir = connect_to_target

    args = [f"--gtest_output=xml:{report_dir}{name}_report.xml", ""]
    exit_status, _, _ = utils.run_test(
        client, env=env, path=path, name=name, args=args)

    assert exit_status == 0
