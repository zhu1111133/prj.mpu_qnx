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

# set the time limit for test execution
TIMEOUT = 2


def test_concurrency(connect_to_target):

    client, env, path, _ = connect_to_target

    # check if the test execution time exceeeds the timelimit
    utils.mark_timeout(TIMEOUT)

    exit_status, _, _ = utils.run_test(
        client, env=env, path=path, name="Concurrency_BT"
    )

    assert exit_status == 0
