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


def test_string_types(connect_to_target):

    name = "StringTypes_BT"
    client, env, path, _ = connect_to_target

    # copy ecu config files for app to target
    cfg_path = utils.copy_app_cfg_to_target(client=client, test_name=name)

    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    exit_status, stdout, _ = utils.run_test(client, env=env, path=path, name=name)

    assert exit_status == 0
    assert len(stdout) != 0

    ctx_ids = ["CHAR", "CCCA", "STDS", "CORS", "COSV"]
    for id in ctx_ids:
        assert len(
            re.findall(rf"ECU1 STBT {id} log info V 1 \[All the strings\]", stdout)
        ) == len(ctx_ids)
