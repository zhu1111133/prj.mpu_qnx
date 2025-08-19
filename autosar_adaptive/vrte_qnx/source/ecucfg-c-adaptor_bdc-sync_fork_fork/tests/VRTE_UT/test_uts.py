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

import globals as cfg
from pytatoo import SshClient
from pytatoo.fs.fs_remote_scp import FsRemoteScp
from pathlib import Path
import pytest
import testkit

DEBUG = False

@pytest.mark.parametrize("test", testkit.find_in(cfg.ut_bin_dir))
def test_ut(test):
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = test
    dirs = []
    # copy config files to target
    if name == "LogCfgAdaptor_UT":
        arxml_dir = cfg.root_dir.joinpath("tests", "VRTE_UT", "ar-21-11", name, "etc")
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
        arxml_dir = cfg.root_dir.joinpath("tests", "VRTE_UT", "ar-21-11", "LogCfgAdaptor_UT", "etc")
        dirs = [
            "cfg_default",
            "cfg_good",
        ]

    for etc_dir in dirs:
        arxml_path = arxml_dir.joinpath(etc_dir)

        machine_dslpath = cfg.root_dir.joinpath("src", "ecucfgdsl", "LOG_MACHINE.ecucfgdsl")
        swcl_dslpath = cfg.root_dir.joinpath("src", "ecucfgdsl", "LOG_SWCL.ecucfgdsl")

        # Re-set dsl to custom dsl for specific test case
        if etc_dir == "cfg_mismatch_swcl_fcname":
            swcl_dslpath = cfg.root_dir.joinpath("src", "ecucfgdsl_corrupted", "LOG_SWCL_CORRUPTED.ecucfgdsl")
        if etc_dir == "cfg_mismatch_machine_fcname":
            machine_dslpath = cfg.root_dir.joinpath("src", "ecucfgdsl_corrupted", "LOG_MACHINE_CORRUPTED.ecucfgdsl")

        testkit.generate_flatcfg_bin_file(
            arxml_path=arxml_path, dest_dir_name=f"{name}/{etc_dir}", machine_dslpath = machine_dslpath, swcl_dslpath = swcl_dslpath
        )

        dlt_cfg_path = f"/tmp/etc/{name}/{etc_dir}/dltd"
        with SshClient(connection_details) as ssh:
            ssh.exec_command(f"mkdir -p {dlt_cfg_path}")

        cfg_path_on_host = cfg.flatcfg_dir.joinpath(name, etc_dir, "flexiblesafety", "dltd_*.bin")
        with FsRemoteScp(connection_details) as scp_client:
            scp_client.upload(local_path=cfg_path_on_host, remote_path=Path(f'{dlt_cfg_path}'))

        # cfg_without_daemonconfig: not deploy daemon log config
        # cfg_machine: not deploy daemon log config
        # cfg_empty_swcl_config: deploy a special bin
        if (not "cfg_machine" in etc_dir) and (not "cfg_without_daemonsink" in etc_dir) and (not "cfg_empty_swcl_config" in etc_dir):
            cfg_path_on_host = cfg.flatcfg_dir.joinpath(name, etc_dir, "swcl*", "log_*dltd__*.bin")
            with FsRemoteScp(connection_details) as scp_client:
                scp_client.upload(local_path=cfg_path_on_host, remote_path=Path(f'{dlt_cfg_path}'))

        # cfg_multiple_processes: deploy swwcl log config
        # cfg_without_daemonconfig: deploy swwcl log config
        if "cfg_multiple_processes" in etc_dir or "cfg_without_daemonsink" in etc_dir:
            cfg_path_on_host = cfg.flatcfg_dir.joinpath(name, etc_dir, "swcl", "log_processa__*.bin")
            with FsRemoteScp(connection_details) as scp_client:
                scp_client.upload(local_path=cfg_path_on_host, remote_path=Path(f'{dlt_cfg_path}'))

        # cfg_empty_swcl_config: deploy a special bin
        if "cfg_empty_swcl_config" in etc_dir:
            src=arxml_path.joinpath("swcl", "log_dltd__swcl_flatcfg.bin")
            dest=f"{dlt_cfg_path}" # remove dltd path
            with FsRemoteScp(connection_details) as scp_client:
                scp_client.upload(local_path=src, remote_path=Path(dest))

    # set env variables
    args = ["--gtest_output=xml:" + report_dir + name + "_report.xml", ""]

    exit_status, stdout, stder = testkit.run_tests_app(name, test_path, args, env, connection_details)
    if DEBUG:
        print("STDERR:\n", stder)
        print("STDOUT:\n", stdout)

    assert exit_status == 0
