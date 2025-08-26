#!/usr/bin/env python3
# =============================================================================================
# C O P Y R I G H T
# ---------------------------------------------------------------------------------------------
# (c) [2022-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =============================================================================================

import testkit
import globals as cfg
from pytatoo import SshClient
from pytatoo.fs.fs_remote_scp import FsRemoteScp
from pathlib import Path

def test_LogCfgAdaptorMisMatchConfig():
    name = "LogCfgAdaptorMisMatchConfig_BT"
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    etc_dir="dltd"
    dest_dir_name=f"{name}/{etc_dir}"
    dest_dir = cfg.flatcfg_dir.joinpath(dest_dir_name)
    cfg_path = f"/tmp/etc/{name}"

    machine_dslpath = cfg.root_dir.joinpath("src", "ecucfgdsl_corrupted", "LOG_MACHINE_CORRUPTED.ecucfgdsl")
    swcl_dslpath = cfg.root_dir.joinpath("src", "ecucfgdsl", "LOG_SWCL.ecucfgdsl")
    arxml_path = cfg.root_dir.joinpath("tests", "VRTE_BT", "LogCfgAdaptorMisMatchConfig_BT", "etc")
    testkit.generate_flatcfg_bin_file(
            arxml_path=arxml_path, dest_dir_name=f"{name}/{etc_dir}", machine_dslpath = machine_dslpath, swcl_dslpath = swcl_dslpath
        )

    # copy config files to target
    dlt_cfg_path = f"/tmp/etc/{name}/{etc_dir}"
    with SshClient(connection_details) as ssh:
        ssh.exec_command(f"mkdir -p {dlt_cfg_path}")
    cfg_path_on_host_dltd = cfg.flatcfg_dir.joinpath(name, etc_dir, "flexiblesafety", "dltd_*.bin")
    cfg_path_on_host_logdlt = cfg.flatcfg_dir.joinpath(name, etc_dir, "swcl*", "log_*dltd__*.bin")
    with FsRemoteScp(connection_details) as scp_client:
        scp_client.upload(local_path=cfg_path_on_host_dltd, remote_path=Path(f'{dlt_cfg_path}'))
        scp_client.upload(local_path=cfg_path_on_host_logdlt, remote_path=Path(f'{dlt_cfg_path}'))

    # set env variables
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = f"{cfg_path}/{etc_dir}"
    args = ["--gtest_output=xml:" + report_dir + name + "_report.xml", ""]

    exit_status, stdout, stderr = testkit.run_tests_app(name, test_path, args, env, connection_details)
    assert exit_status == 0
    assert len(str(stdout)) != 0
