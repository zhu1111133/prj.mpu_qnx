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

import re

from funtatoo import utils


def test_remote_sink(connect_to_target):

    name = "RemoteSink_SCT"
    client, env, path, report_dir = connect_to_target
    args = [f"--gtest_output=xml:{report_dir}{name}_report.xml", ""]

    exit_status, stdout, _ = utils.run_test(
        client, env=env, path=path, name=name, args=args
    )

    # verifies that all the tests are passed without any errors
    assert exit_status == 0
    assert len(stdout) != 0

    assert len(re.findall(r"File successfully opened", stdout)) == 12
    assert re.search(r"File successfully deleted", stdout)
