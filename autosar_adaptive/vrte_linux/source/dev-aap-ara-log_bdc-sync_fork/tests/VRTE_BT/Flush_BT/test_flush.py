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


def test_flush(connect_to_target):

    name = "Flush_BT"
    client, env, path, _ = connect_to_target

    if "ECUCFG_ENV_VAR_ROOTFOLDER" in env:
        del env["ECUCFG_ENV_VAR_ROOTFOLDER"]

    if "ENABLE_INTERNAL_LOG" in env:
        del env["ENABLE_INTERNAL_LOG"]

    exit_status, stdout, _ = utils.run_test(client, env=env, path=path, name=name)

    assert exit_status == 0
    assert len(stdout) != 0

    assert (
        re.search(
            r"FLSH log warn V 4 \[Flush_BT: This is a single message with value: 248\]",
            stdout,
        )
        is not None
    )
    assert (
        re.search(
            r"FLSH log warn V 3 \[Flush_BT: This is a new message after Flush and before LogStream object went out of scope\]",
            stdout,
        )
        is not None
    )
