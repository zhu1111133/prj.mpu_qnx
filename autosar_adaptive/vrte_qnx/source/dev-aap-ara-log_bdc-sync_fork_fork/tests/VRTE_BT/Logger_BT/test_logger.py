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
from pytatoo import SshClient
import heap_tracer
import testkit

def test_logger():
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "Logger_BT"

    args = [f"--gtest_output=xml:{report_dir}{name}_report.xml", ""]

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    exit_status, _, _ = testkit.run_tests_app(name=name, path=test_path, args=args, env=env, connection_details=connection_details)

    assert exit_status == 0
    env.update(heap_tracer.finish(ht_state))


def test_logger_wo_dltd():
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "Logger_BT"

    args = [f"--gtest_output=xml:{report_dir}{name}_report.xml", ""]

    # NOTE: the idea is to temporarily rename the dlt folder inside the image into a strange name to check log behaviour without dltd set-up
    ssh_client = SshClient(connection_details)
    ssh_client.connect()
    t = ssh_client.get_transport()
    with t.open_session() as common_session:
        try:
            common_session.get_pty()
            common_session.invoke_shell()
            _ = testkit.read_until(common_session, b"# ")  # This helps getting the right stderr
            common_session.sendall(
                "mv /opt/vrte/dev-aap-dlt /opt/vrte/dev-aap-dlt-tmp\n" # This is not required to be changed when changing IPC path
            )
            _ += testkit.read_until(common_session, b"# ")
            print("disable dltd is successful")
        except Exception as ex:
            print(f"disable dltd has ERROR: {ex}!!!!")
            pass

    exit_status, _, stderr = testkit.run_tests_app(name=name, path=test_path, args=args, env=env, connection_details=connection_details)

    # NOTE: below is to check even without dltd set-up, some logs won't appear, unless remmote mode is set
    assert not re.search(
        re.escape(
            "FifoTransport: mkdir(" + testkit.IPC_PATH + ") failed:No such file or directory"
        ),
        stderr,
    )
    assert not re.search(
        re.escape("ConnectReadOnly: Opening in unexpeced state"), stderr
    )
    assert not re.search(
        re.escape("Setup: Transport in illegal state, shutting down control thread"),
        stderr,
    )
    assert not re.search(
        re.escape("run: Transport in illegal state, shutting down control thread"),
        stderr,
    )

    # reverse to normal dltd set-up
    with t.open_session() as common_session:
        try:
            common_session.get_pty()
            common_session.invoke_shell()
            _ = testkit.read_until(common_session, b"# ")
            common_session.sendall(
                "mv /opt/vrte/dev-aap-dlt-tmp /opt/vrte/dev-aap-dlt\n"
            ) # This is not required to be changed when changing IPC path
            _ += testkit.read_until(common_session, b"# ")
            print("reenable dltd is successful")
        except Exception as ex:
            print(f"reenable dltd has ERROR: {ex}!!!!")
            pass

    assert exit_status == 0
