#!/usr/bin/env python3
# ============================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------------------
# (c) [2022-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ============================================================================================

import pytest
import testkit
import globals as cfg
DEBUG=False

@pytest.mark.parametrize("test", testkit.find_in(cfg.ut_bin_dir))
def test_ut(test):
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = test

    # copy config files to target
    if name in ["logmanagerbase_Ext_UT", "log_channel_config_flatcfg_UT"]:
        dirs = ["cfg_good"]

        arxml_path_common = cfg.root_dir.joinpath("tests", "VRTE_UT", name, "etc")
        for etc_dir in dirs:
            arxml_path = arxml_path_common.joinpath(etc_dir)
            testkit.generate_flatcfg_bin_file(
                arxml_path=arxml_path, dest_dir_name=f"{name}/{etc_dir}"
            )

            dlt_cfg_path = f"/tmp/etc/{name}/{etc_dir}" # This is not required to be changed when changing IPC path
            testkit.exec_cmd_on_target(connection_details, f"mkdir -p {dlt_cfg_path}")
            cfg_path_on_host = cfg.flatcfg_dir.joinpath(name, etc_dir, "swcl","log_processa__swcl_flatcfg.bin")
            testkit.copy_to_target(
                connection_details=connection_details, src=cfg_path_on_host, dest=dlt_cfg_path
            )

    args = [f"--gtest_output=xml:{report_dir}{name}_report.xml", ""]

    # logmanager_UT is skipped only to achieve codecoverage in internal_log.cpp
    if name == "logmanager_UT" and "ENABLE_INTERNAL_LOG" in env:
        del env["ENABLE_INTERNAL_LOG"]
        testkit.exec_cmd_on_target(connection_details, "unset ENABLE_INTERNAL_LOG")
    else:
        env["ENABLE_INTERNAL_LOG"] = "ON"
        env["INTERNAL_LOG_LEVEL"] = "WARN"

    # added to improve code coverage
    if name == "logchannel_config_default_UT":
        del env["ENABLE_INTERNAL_LOG"]

    if name == "initcallbacks_UT":
        env["ENABLE_INTERNAL_LOG"] = "ON"
        env["INTERNAL_LOG_LEVEL"] = "INFO"

    exit_status, stdout_str, stderr_str = testkit.run_tests_app(name, test_path, args, env, connection_details)
    if DEBUG:
        print("STDOUT: ", stdout_str)
        print("STDERR: ", stderr_str)
    assert exit_status == 0
