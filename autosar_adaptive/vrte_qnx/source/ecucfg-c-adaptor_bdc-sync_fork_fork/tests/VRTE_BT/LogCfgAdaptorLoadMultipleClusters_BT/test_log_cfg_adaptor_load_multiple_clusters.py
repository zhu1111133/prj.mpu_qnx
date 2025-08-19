#!/usr/bin/env python3
# =============================================================================================
# C O P Y R I G H T
# ---------------------------------------------------------------------------------------------
# (c) [2023-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =============================================================================================

import testkit
import globals as cfg
from pytatoo.fs.fs_remote_scp import FsRemoteScp
from pathlib import Path

def test_LogCfgAdaptorLoadMultipleClusters():
    name = "LogCfgAdaptorLoadMultipleClusters_BT"
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()

    etc_dir="dltd"
    dest_dir_name=f"{name}/{etc_dir}"
    dest_dir = cfg.flatcfg_dir.joinpath(dest_dir_name)
    cfg_path = f"/tmp/etc/{name}"

    with FsRemoteScp(connection_details) as scp_client:
                scp_client.upload(local_path=dest_dir, remote_path=Path(cfg_path))

    # set env variables
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = f"{cfg_path}/{etc_dir}"

    args = ["--gtest_output=xml:" + report_dir + name + "_report.xml", ""]
    exit_status, stdout, stder = testkit.run_tests_app(name, test_path, args, env, connection_details)

    assert exit_status == 0
    assert len(str(stdout)) != 0
