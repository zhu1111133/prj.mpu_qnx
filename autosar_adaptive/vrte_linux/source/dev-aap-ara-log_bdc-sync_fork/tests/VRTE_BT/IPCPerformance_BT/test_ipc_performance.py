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

import re
import signal
import subprocess

import paramiko
from funtatoo import utils
from funtatoo.dlt_daemon import DltDaemon


def get_performace_reports(client: paramiko.SSHClient):

    cwd = str(utils.get_current_src_path())
    utils.transfer_to_target(client, f"{cwd}/files/performance_test.sh", "/tmp")
    utils.exec_cmd_on_target(client, "chmod 755 /tmp/performance_test.sh")
    utils.exec_cmd_on_target(
        client, "/tmp/performance_test.sh > /tmp/performance_output.txt"
    )
    utils.transfer_to_host(client, "/tmp/performance_output.txt", f"{cwd}/files/")
    subprocess.call(f"python3 {cwd}/generate_performace_reports.py", shell=True)


def test_ipc_performance(connect_to_target):
    """ IPCPerformance_BT test verification """

    # arrange
    name = "IPCPerformance_BT"
    timeout = 50

    # NOTE: Recomended for local development only
    generate_performace_report = False

    # amount of messages that fit into the ringbuffer
    batch_count, loop_count = 100, 100
    client, env, test_path, _ = connect_to_target

    # copy dlt config file to target
    dlt_cfg_path = utils.copy_dltd_cfg_to_target(client=client, test_name=name)

    # copy ecu config files for app to target
    cfg_path = utils.copy_app_cfg_to_target(client=client, test_name=name)
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    env_var = utils.env_command(env)

    # start dlt daemon process on the target
    dlt_daemon = DltDaemon(client=client, cfg_file_path=dlt_cfg_path)
    dlt_daemon.start()
    assert dlt_daemon.is_running is True

    # act
    args = " ".join([str(batch_count), str(loop_count)])
    command = f"{env_var} {test_path}{name} {args}"
    utils.mark_timeout(timeout)
    print(f"Timeout for test execution is set to {timeout} seconds")
    exit_status, stdout_str, _ = utils.exec_cmd_on_target(client, command)

    # disable the alarm
    signal.alarm(0)

    if generate_performace_report:
        get_performace_reports(client)

    # kill dlt daemon process
    dlt_daemon.kill()
    assert dlt_daemon.is_running is False

    # assert
    assert exit_status == 0
    assert len(re.findall(r"Burst log .*", stdout_str)) == batch_count * loop_count
