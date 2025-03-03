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


def test_lib_queue_size_large(connect_to_target):

    name = "LibQueueSize_Large_BT"
    client, env, path, _ = connect_to_target

    # copy ecu config files for Injection_SCT to target
    cfg_path = utils.copy_app_cfg_to_target(client=client, test_name=name)

    # set env variables & pass args to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    env["ENABLE_INTERNAL_LOG"] = "ON"

    exit_status, stdout, _ = utils.run_test(client, env=env, path=path, name=name)

    assert exit_status == 0
    assert len(stdout) != 0


def test_lib_queue_size_small(connect_to_target):

    name = "LibQueueSize_Small_BT"
    client, env, path, _ = connect_to_target

    # copy ecu config files for Injection_SCT to target
    cfg_path = utils.copy_app_cfg_to_target(client=client, test_name=name)

    # set env variables & pass args to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    env["ENABLE_INTERNAL_LOG"] = "ON"

    exit_status, stdout, _ = utils.run_test(client, env=env, path=path, name=name)

    assert exit_status == 0
    assert len(stdout) != 0
