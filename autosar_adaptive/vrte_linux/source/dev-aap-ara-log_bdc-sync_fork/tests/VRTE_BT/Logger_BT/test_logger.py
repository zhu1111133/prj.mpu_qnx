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

import pytest
from funtatoo.utils import read_until, run_test


def test_logger(connect_to_target):

    name = "Logger_BT"
    client, env, path, report_dir = connect_to_target

    args = [f"--gtest_output=xml:{report_dir}{name}_report.xml", ""]

    exit_status, _, _ = run_test(client, env=env, args=args, path=path, name=name)

    assert exit_status == 0


@pytest.mark.skipif(True, reason="rework on the test verification is required")
def test_logger_wo_dltd(connect_to_target, ssh_client):

    name = "Logger_BT"
    client, env, path, report_dir = connect_to_target

    args = [f"--gtest_output=xml:{report_dir}{name}_report.xml", ""]

    # NOTE: the idea is to temporarily rename the dlt folder inside the image into a strange name to check log behaviour without dltd set-up
    t = ssh_client.get_transport()
    with t.open_session() as common_session:
        try:
            common_session.get_pty()
            common_session.invoke_shell()
            _ = read_until(common_session, b"# ")  # This helps getting the right stderr
            common_session.sendall(
                "mv /opt/vrte/dev-aap-dlt /opt/vrte/dev-aap-dlt-tmp\n"
            )
            _ += read_until(common_session, b"# ")
            print("disable dltd is successful")
        except Exception as ex:
            print(f"disable dltd has ERROR: {ex}!!!!")
            pass

    exit_status, _, stderr = run_test(client, env=env, args=args, path=path, name=name)
    # NOTE: below is to check even without dltd set-up, some logs won't appear, unless remmote mode is set
    assert not re.search(
        re.escape(
            "FifoTransport: mkdir(/tmp) failed:No such file or directory"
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
            _ = read_until(common_session, b"# ")
            common_session.sendall(
                "mv /opt/vrte/dev-aap-dlt-tmp /opt/vrte/dev-aap-dlt\n"
            )
            _ += read_until(common_session, b"# ")
            print("reenable dltd is successful")
        except Exception as ex:
            print(f"reenable dltd has ERROR: {ex}!!!!")
            pass

    assert exit_status == 0
