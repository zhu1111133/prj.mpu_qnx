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

import re
import signal
import subprocess

import pytatoo
import heap_tracer
from dlt_daemon import DltDaemon
import testkit

def get_performace_reports(connection_details: pytatoo.ConnectionDetails):

    cwd = str(testkit.get_current_src_path())
    testkit.copy_to_target(connection_details, f"{cwd}/files/performance_test.sh", "/tmp") # This is not required to be changed when changing IPC path
    testkit.exec_cmd_on_target(connection_details, "chmod 755 /tmp/performance_test.sh") # This is not required to be changed when changing IPC path
    testkit.exec_cmd_on_target(
        connection_details, "/tmp/performance_test.sh > /tmp/performance_output.txt"
    ) # This is not required to be changed when changing IPC path
    testkit.copy_to_host(connection_details, "/tmp/performance_output.txt", f"{cwd}/files/") # This is not required to be changed when changing IPC path
    subprocess.call(f"python3 {cwd}/generate_performace_reports.py", shell=True)


def test_ipc_performance():
    """ IPCPerformance_BT test verification """

    # arrange
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()

    name = "IPCPerformance_BT"
    timeout = 50

    # NOTE: Recomended for local development only
    generate_performace_report = False

    # amount of messages that fit into the ringbuffer
    batch_count, loop_count = 100, 100

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    # copy dlt config file to target
    dlt_cfg_path = testkit.copy_dltd_cfg_to_target(connection_details, test_name=name)

    # copy ecu config files for app to target
    cfg_path = testkit.copy_app_cfg_to_target(connection_details, test_name=name)
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    env_var = testkit.env_command(env)

    # start dlt daemon process on the target
    dlt_daemon = DltDaemon(connection_details, cfg_file_path=dlt_cfg_path)
    dlt_daemon.start()
    assert dlt_daemon.dlt_daemon.is_running() is True

    # act
    args = " ".join([str(batch_count), str(loop_count)])
    command = f"{env_var} {test_path}{name} {args}"
    testkit.mark_timeout(timeout)
    print(f"Timeout for test execution is set to {timeout} seconds")
    exit_status, stdout_str, _ = testkit.exec_cmd_on_target(connection_details, command)

    # disable the alarm
    signal.alarm(0)

    if generate_performace_report:
        get_performace_reports(connection_details)

    # kill dlt daemon process
    dlt_daemon.kill()
    assert dlt_daemon.dlt_daemon.is_running() is False

    # assert
    assert exit_status == 0
    assert len(re.findall(r"Burst log .*", stdout_str)) == batch_count * loop_count

    env.update(heap_tracer.finish(ht_state))

