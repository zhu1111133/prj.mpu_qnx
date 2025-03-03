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
from funtatoo import globals as cfg
from funtatoo import utils


@pytest.mark.parametrize("test", utils.find_in(cfg.ut_bin_dir))
def test_ut(connect_to_target, test):

    name = test
    client, env, path, report_dir = connect_to_target

    # copy config files to target
    if name in ["log_config_flatcfg_UT", "log_channel_config_flatcfg_UT"]:
        dirs = ["cfg_good"]
        if name == "log_config_flatcfg_UT":
            dirs.extend(
                [
                    "cfg_default",
                    "cfg_wrong_version",
                    "cfg_empty_userconfig",
                    "cfg_no_dltcontext",
                    "cfg_no_dltsink",
                    "cfg_dup_mode"
                    ]
            )

        json_dir = cfg.root_dir.joinpath("tests", "VRTE_UT", name, "etc")
        for etc_dir in dirs:
            json_path = json_dir.joinpath(etc_dir)
            utils.generate_flatcfg_bin_file(
                json_path=json_path, dest_dir_name=f"{name}/{etc_dir}"
            )

            dlt_cfg_path = f"/tmp/etc/{name}/{etc_dir}"
            utils.exec_cmd_on_target(client, f"mkdir -p {dlt_cfg_path}")
            cfg_path_on_host = cfg.flatcfg_dir.joinpath(name, etc_dir, "dltd")
            utils.transfer_to_target(
                client=client, src=cfg_path_on_host, dest=dlt_cfg_path
            )

    args = [f"--gtest_output=xml:{report_dir}{name}_report.xml", ""]

    # logmanager_UT is skipped only to achieve codecoverage in internal_log.cpp
    if name == "logmanager_UT" and "ENABLE_INTERNAL_LOG" in env:
        del env["ENABLE_INTERNAL_LOG"]
        utils.exec_cmd_on_target(client, "unset ENABLE_INTERNAL_LOG")
    else:
        env["ENABLE_INTERNAL_LOG"] = "ON"

    # added to improve code coverage
    if name == "logchannel_config_default_UT":
        del env["ENABLE_INTERNAL_LOG"]

    exit_status, _, _ = utils.run_test(client, env=env, path=path, name=name, args=args)

    assert exit_status == 0
