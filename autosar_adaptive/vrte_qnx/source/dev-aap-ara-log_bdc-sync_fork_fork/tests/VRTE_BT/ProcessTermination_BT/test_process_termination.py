#!/usr/bin/env python3
# ====================================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------------
# (c) 2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ====================================================================================

import heap_tracer
from dlt_daemon import DltDaemon
from pytatoo import DltMessage, DltReader, SshClient
from pytatoo.dlt.filter import DltFilterAppId
import pytest
from typing import List
import time
import testkit

WAIT_FOR_DLT_READER = 3

@pytest.mark.parametrize("test_case",
                         ["positive", "negative_no_fifo"])

def test_process_termination(test_case):
    """ ProcessTermination_BT test verification """
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "ProcessTermination_BT"

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    # cleanup for dlt-daemon pipe
    testkit.exec_cmd_on_target(connection_details=connection_details, cmd=testkit.get_rm_ipc_cmd())

    # copy dlt config file to target
    dlt_cfg_path = testkit.copy_dltd_cfg_to_target(connection_details=connection_details, test_name=name)

    # copy ecu config files for app to target
    cfg_path = testkit.copy_app_cfg_to_target(connection_details=connection_details, test_name=name)

    # start dlt daemon process on the target
    dlt_daemon = DltDaemon(connection_details, cfg_file_path=dlt_cfg_path)
    dlt_daemon.start()
    assert dlt_daemon.dlt_daemon.is_running() is True

    my_dlt_reader = DltReader()
    my_dlt_reader.connect()

    # set env variables & pass args to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path

    # exit_status, stdout, _ = testkit.run_tests_app(name=name, path=test_path, args=[], env=env, connection_details=connection_details)

    env_var = testkit.env_command(env)

    ssh_client = SshClient(connection_details)
    ssh_client.connect()
    command = f"{env_var} echo $$; exec {test_path}{name}"
    _, stdout, _ = ssh_client.exec_command_non_blocking(
        command
    )

    # Waiting for opening dlt FIFO by application
    time.sleep(2)

    # kill the dlt daemon process before the dlt daemon termination for negative case
    if test_case == "negative_no_fifo":
        dlt_daemon.kill()

    # Waiting for termination of ProcessTermination_BT.
    timeout_expired: float = time.time() + 10.0
    while time.time() < timeout_expired:
        if stdout.channel.exit_status_ready():
            stdout.channel.recv_exit_status()
            break

        # Sleep for a short time to avoid busy waiting and yield to other threads.
        time.sleep(0.5)
    else:
        # No break occurred, timeout expired. Log application process is not terminated.
        assert False

    time.sleep(WAIT_FOR_DLT_READER)
    my_dlt_reader.shutdown()

    # kill the dlt daemon process for positive case
    if test_case == "positive":
        dlt_daemon.kill()

    assert dlt_daemon.dlt_daemon.is_running() is False

    app_messages: List[DltMessage] = my_dlt_reader.get_list_filtered(filters=[DltFilterAppId(filters_app_id="PTBT")])
    dltd_messages: List[DltMessage] = my_dlt_reader.get_list_filtered(filters=[DltFilterAppId(filters_app_id="DLTD")])

    assert testkit.check_dlt_messages(app_messages, ["Warn log # 0"]) is True
    # End of message is not sent by deleting log FIFO
    if test_case == "positive":
        assert testkit.check_dlt_messages(app_messages, ["Warn log # 4"]) is True
    else:
        # for negative_no_fifo test case
        assert testkit.check_dlt_messages(app_messages, ["Warn log # 4"]) is False

    # Show the remote log
    messages: List[DltMessage] = []
    messages += my_dlt_reader.get_list_filtered(filters=[DltFilterAppId(filters_app_id="PTBT")])
    messages += my_dlt_reader.get_list_filtered(filters=[DltFilterAppId(filters_app_id="DLTD")])
    for message in messages:
        print(
            message.extended_header.app_id
            + " "
            + message.extended_header.message_type_info_string
            + " "
            + message.payload.get_payload_as_string()
        )
    assert (
        testkit.check_dlt_messages(
            dltd_messages,
            [
                "ApplicationID 'PTBT' registered for PID.*, Description=PTBT_applicationDescription",
            ],
        )
        is True
    )

    env.update(heap_tracer.finish(ht_state))
