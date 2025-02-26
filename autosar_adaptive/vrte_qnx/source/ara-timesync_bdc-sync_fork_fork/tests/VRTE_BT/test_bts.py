#!/usr/bin/env python3
# =============================================================================================
# C O P Y R I G H T
# ---------------------------------------------------------------------------------------------
# (c) [2021-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =============================================================================================

import pytest
import random
import time
import testkit
import globals as cfg
from ara_tsync_daemon import AraTsyncDaemon
from pytatoo import SshClient
from pytatoo.fs.fs_remote_scp import FsRemoteScp
from pathlib import Path

DELTA = 4
DEBUG = False

tests_using_general_config = ["Daemon_TimeoutMonitoring_BT", "tsync-ptp-lib_BT", "Lib_SynchronizedTimeBaseConsumer_BT", "Lib_SynchronizedTimeBaseProvider_BT"]
tests_using_unique_config = ["TsyncDaemonConfig_BT"]

def get_tests():
    tests = testkit.find_in(cfg.bt_bin_dir)
    random.shuffle(tests)

    return tests


def setup_target(connection_details, name: str, ara_tsync_cfg_path = "/opt/vrte/etc"):
    """ setup target for Daemon_TimeoutMonitoring_BT with tsync daemon running """

    # start tsync daemon process on the target
    ara_tsync_daemon = AraTsyncDaemon(connection_details, cfg_file_path=ara_tsync_cfg_path)
    ara_tsync_daemon.start()
    assert ara_tsync_daemon.ara_tsync_daemon.is_running() is True

    return ara_tsync_daemon


@pytest.mark.parametrize("test", get_tests())
def test_bt(test):
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    
    # Flag used to kill ara-timesync daemon after the tests requiring it are done executing
    is_tsyncd_running = False

    if test in tests_using_unique_config:
        etc_dir="tsyncd"
        dest_dir_name=f"{test}/{etc_dir}"
        dest_dir = cfg.flatcfg_dir.joinpath(dest_dir_name)
        cfg_path = f"/tmp/etc/{test}"

        with SshClient(connection_details) as ssh:
                    ssh.exec_command(f"mkdir -p {cfg_path}")
        with FsRemoteScp(connection_details) as scp_client:
                    scp_client.upload(local_path=dest_dir, remote_path=Path(f'{cfg_path}'))

        # set env variable and execute test
        env["ECUCFG_ENV_VAR_ROOTFOLDER"] = f"{cfg_path}/{etc_dir}"
    elif test in tests_using_general_config:
        model_folder = "rb-tsyncd"
        etc_dir="tsyncd"
        dest_dir_name=f"{test}/{etc_dir}"
        dest_dir = cfg.flatcfg_dir.joinpath(dest_dir_name)
        cfg_path = f"/tmp/etc/{model_folder}"

        with SshClient(connection_details) as ssh:
                    ssh.exec_command(f"mkdir -p {cfg_path}")
        with FsRemoteScp(connection_details) as scp_client:
                    scp_client.upload(local_path=dest_dir, remote_path=Path(f'{cfg_path}'))

        env["ECUCFG_ENV_VAR_ROOTFOLDER"] = f"{cfg_path}/{etc_dir}"
        ara_tsync_daemon = setup_target(connection_details, test, ara_tsync_cfg_path = f"{cfg_path}/{etc_dir}")
        time.sleep(DELTA)
        is_tsyncd_running = True
   
    # Default logic for all tests
    args = ["--gtest_output=xml:" + report_dir + test + "_report.xml", ""]
    exit_status, stdout, stderr = testkit.run_tests_app(test, test_path, args, env, connection_details)

    if is_tsyncd_running == True:
        ara_tsync_daemon.kill()
        is_tsyncd_running = False
        assert ara_tsync_daemon.ara_tsync_daemon.is_running() is False

    assert exit_status == 0
