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

import re
import testkit
import globals as cfg
from pytatoo.fs.fs_remote_scp import FsRemoteScp
from pathlib import Path

def do_test_get_log_and_trace_instantiation(out):
    """verify test results"""

    assert not re.search(
        r"ERROR in log_cfg_load(): Loading the configuration failed with error", out
    )
    assert not re.search(
        r"ERROR in log_cfg_load(): No SW Cluster found or \
            Getting the list of SW Clusters failed with error",
        out,
    )
    assert not re.search(
        r"ERROR in log_cfg_load_daemon(): Loading the configuration failed with error",
        out,
    )
    assert not re.search(
        r"ERROR in log_cfg_load_daemon(): An invalid parameter was passed to a method",
        out,
    )

    # Configuration values for the whole daemon
    assert re.search(r"vrte_offline_storage_cache_size: 30000", out)
    assert re.search(r"vrte_offline_log_storage_delimiter: _", out)
    assert re.search(r"vrte_offline_log_storage_timestamp: 0", out)
    assert re.search(r"ecu_id: ECU1", out)
    assert re.search(r"num_log_sinks: 1", out)

    # Values for specific Sinks
    assert re.search(r"sinks\[0\]->vrte_specific_size: 0", out)
    assert re.search(r"sinks\[0\]->vrte_max_no_files: 0", out)
    # LOGCFG_LOGSTORAGE_SYNC_ON_MSG is 1, default, on message sync
    assert re.search(r"sinks\[0\]->vrte_sync_behavior: 1", out)
    assert re.search(r"sinks\[0\]->vrte_max_file_size: 0", out)
    assert re.search(r"sinks\[0\]->vrte_overwrite_strategy: DISCARD_NEW", out)
    assert re.search(
        r"sinks\[0\]->dls_default_log_threshold: 3", out
    )  # LOGCFG_LOG_WARN is 0x03
    assert re.search(r"sinks\[0\]->dls_non_verbose_mode: false", out)
    assert re.search(
        r"sinks\[0\]->log_category: 2", out
    )  # LOGCFG_LOG_MODE_FILE is 2
    assert re.search(r"sinks\[0\]->dls_path: <NULL>", out)
    assert re.search(r"sinks\[0\]->dls_context_id: <NULL>", out)
    assert re.search(r"sinks\[0\]->dls_context_description: <NULL>", out)
    assert re.search(r"sinks\[0\]->dls_application_id: <NULL>", out)
    assert re.search(r"sinks\[0\]->dls_application_description: <NULL>", out)


def test_LogCfgAdaptorDefaultConfig():
    name = "LogCfgAdaptorDefaultConfig_BT"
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

    # testGetLogAndTraceInstantiation
    do_test_get_log_and_trace_instantiation(str(stdout))
