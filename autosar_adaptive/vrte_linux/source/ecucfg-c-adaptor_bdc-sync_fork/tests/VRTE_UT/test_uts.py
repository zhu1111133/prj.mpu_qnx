#!/usr/bin/env python3
# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © [2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

import funtatoo.globals as cfg
import pytest
from funtatoo import utils


@pytest.mark.parametrize("test", sorted(utils.find_in(cfg.ut_bin_dir), reverse=True))
def test_ut(connect_to_target, test):
    name = test

    client, env, path, report_dir = connect_to_target

    dirs = []
    # copy config files to target
    if name == "LogCfgAdaptor_UT":
        json_dir = cfg.root_dir.joinpath("tests", "VRTE_UT", "ar-21-11", name, "etc")
        dirs = [
            "cfg_default",
            "cfg_good",
            "cfg_without_daemonsink",
            "cfg_without_daemonconfig",
            "cfg_mismatch_swcl_fcname",
            "cfg_no_logsink",
            "cfg_machine",
            "cfg_multiple_processes",
            "cfg_empty_swcl_config",
            "cfg_multiple_swcl",
            "cfg_mismatch_machine_fcname",
        ]
    if name == "LogCfgAdaptorParameterized_UT":
        json_dir = cfg.root_dir.joinpath("tests", "VRTE_UT", "ar-21-11", name, "etc")
        dirs = [
            "cfg_default",
            "cfg_good",
        ]
    for etc_dir in dirs:
        json_path = json_dir.joinpath(etc_dir)
        utils.generate_flatcfg_bin_file(
            json_path=json_path, dest_dir_name=f"{name}/{etc_dir}"
        )

        dlt_cfg_path = f"/tmp/etc/{name}/{etc_dir}"
        utils.exec_cmd_on_target(client, f"mkdir -p {dlt_cfg_path}")
        cfg_path_on_host = cfg.flatcfg_dir.joinpath("LogCfgAdaptor_UT", etc_dir, "dltd")
        utils.transfer_to_target(
            client=client, src=cfg_path_on_host, dest=dlt_cfg_path
        )

        if "cfg_empty_swcl_config" in etc_dir:
            utils.transfer_to_target(
                client=client,
                src=json_path.joinpath("swcl", "log_dltd__swcl_flatcfg.bin"),
                dest=f"{dlt_cfg_path}/dltd",
            )

    # set env variables
    args = [f"--gtest_output=xml:{report_dir}{name}_report.xml", ""]
    exit_status, _, _ = utils.run_test(client, env=env, path=path, name=name, args=args)

    assert exit_status == 0
