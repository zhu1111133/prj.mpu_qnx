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

from funtatoo import utils


def test_core_fifo(connect_to_target):

    name = "core_fifo_SCT"
    client, env, path, _ = connect_to_target

    exit_status, _, _ = utils.run_test(client, env=env, path=path, name=name)

    assert exit_status == 0
