#!/usr/bin/env python3
# ============================================================================
# C O P Y R I G H T
# ----------------------------------------------------------------------------
# (c) 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ============================================================================

from funtatoo import utils

def test_logcfgadaptor(connect_to_target):
    name = "LogCfgAdaptor_SCT"

    client, env, path, report_dir = connect_to_target

    # set env variables
    args = [f"--gtest_output=xml:{report_dir}{name}_report.xml", ""]
    exit_status, _, _ = utils.run_test(client, env=env, path=path, name=name, args=args)

    assert exit_status == 0
