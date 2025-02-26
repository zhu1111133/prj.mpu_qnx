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


def test_logging_with_default_config(connect_to_target):
    """ LoggingWithDefaultConfig_BT test verification """

    name = "LoggingWithDefaultConfig_BT"
    client, env, path, _ = connect_to_target

    # unset env path variable to flatcfg config file if already exists
    env.pop("ECUCFG_ENV_VAR_ROOTFOLDER", None)
    utils.exec_cmd_on_target(client, "unset ECUCFG_ENV_VAR_ROOTFOLDER")
    utils.exec_cmd_on_target(client, "rm -rf /tmp/*bin")

    exit_status, stdout, _ = utils.run_test(client, env=env, path=path, name=name)
    assert exit_status == 0
    assert len(stdout) != 0

    assert re.search(r"Ctx1 Default Logging with Verbose level", stdout)
    assert re.search(r"Ctx1 Default Logging with Debug level", stdout)
    assert re.search(r"Ctx1 Default Logging with Info level", stdout)
    assert re.search(r"Ctx1 Default Logging with Warn level", stdout)
    assert re.search(r"Ctx1 Default Logging with Error level", stdout)
    assert re.search(r"Ctx1 Default Logging with Fatal level", stdout)

    assert not re.search(r"Ctx2 Default Logging with Verbose level", stdout)
    assert not re.search(r"Ctx2 Default Logging with Debug level", stdout)
    assert not re.search(r"Ctx2 Default Logging with Info level", stdout)
    assert re.search(r"Ctx2 Default Logging with Warn level", stdout)
    assert re.search(r"Ctx2 Default Logging with Error level", stdout)
    assert re.search(r"Ctx2 Default Logging with Fatal level", stdout)
