#!/usr/bin/env python3
# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

import funtatoo.globals as cfg
from funtatoo import utils


def test_log_cfg_adaptor_mismatch_config(connect_to_target):
    name = "LogCfgAdaptorMisMatchConfig_BT"
    client, env, path, report_dir = connect_to_target

    # generate flatcfg bin files
    json_dir = cfg.root_dir.joinpath("tests", "VRTE_BT", name, "json")
    utils.generate_flatcfg_bin_file(json_path=json_dir, dest_dir_name=name)

    # copy config files to target
    dlt_cfg_path = f"/tmp/etc/{name}"
    utils.exec_cmd_on_target(client, f"mkdir -p {dlt_cfg_path}")
    cfg_path_on_host = cfg.flatcfg_dir.joinpath(name, "dltd")
    utils.transfer_to_target(client=client, src=cfg_path_on_host, dest=dlt_cfg_path)

    # set env variables
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = f"{dlt_cfg_path}/dltd"
    args = [f"--gtest_output=xml:{report_dir}{name}_report.xml", ""]
    exit_status, stdout, _ = utils.run_test(
        client, env=env, path=path, name=name, args=args
    )

    assert exit_status == 0
    assert len(stdout)
