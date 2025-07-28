#!/usr/bin/env python3
# ============================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------------------
# (c) [2023-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ============================================================================================

import re
import typing
from operator import mul
import testkit
from file_logging_test import FileLoggingTest
from pytatoo import DltMessage, DltReader
from pytatoo.dlt.filter import DltFilterAppId
from typing import List


DEBUG = False
FileLoggingTest.use_custom_dlt_conf = True
VRTE_SYNC_BEHAVIOR = 2  # ON_DAEMON_EXIT (the sync behavior configured for file sink)


def verify_console_logs(
    test_app: FileLoggingTest, test_app_id: str, logs_enabled: bool = True
):
    if logs_enabled:
        assert (
            re.search(
                r"ECU1 {} CTX1 log info V 1 \[Pattern # 1\]".format(test_app_id),
                test_app.stdout,
            )
            is not None
        )
        assert (
            re.search(
                r"ECU1 {} CTX2 log info V 1 \[Pattern # 2\]".format(test_app_id),
                test_app.stdout,
            )
            is not None
        )
    else:
        assert (
            re.search(
                r"ECU1 {} CTX1 log info V 1 \[Pattern # 1\]".format(test_app_id),
                test_app.stdout,
            )
            is None
        )
        assert (
            re.search(
                r"ECU1 {} CTX2 log info V 1 \[Pattern # 2\]".format(test_app_id),
                test_app.stdout,
            )
            is None
        )


def verify_remote_logs(
    test_app: FileLoggingTest, dlt_reader, test_app_id: str, logs_enabled: bool = True
):

    app_messages: List[DltMessage] = dlt_reader.get_list_filtered(filters=[DltFilterAppId(filters_app_id=test_app_id)])

    if logs_enabled:
        assert (
            testkit.check_dlt_messages(
                app_messages,
                ["Pattern # 1", "Pattern # 2"],
                DEBUG,
            )
            is True
        )
    else:
        assert (
            testkit.check_dlt_excluded_messages(
                app_messages,
                ["Pattern # 1", "Pattern # 2"],
                DEBUG,
            )
            is True
        )


# NOTE: this function will work with num_mgs=2
def verify_file_logs(
    test_app: FileLoggingTest, test_app_id: str, update_match: typing.List
):
    num_msgs = 2

    test_app.verify_file_logging(
        startup_match=f"vrte_sync_behavior={VRTE_SYNC_BEHAVIOR}",
        daemon_match=r"Leaving DLT daemon",
        update_match=update_match,
        file_match={
            "match": [f"{test_app_id}.dlt"],
            "notmatch": [f"{test_app_id}_1.dlt"],
        },
    )

    # verify file log messages
    assert len(test_app.file_msgs) == num_msgs
    assert re.search(r"Pattern # 1", test_app.file_msgs[0]) is not None
    assert re.search(r"Pattern # 2", test_app.file_msgs[1]) is not None


def test_file_logging_all_with_ctx():
    """Test case for All Sinks WithCtx"""

    # ContextID: CTX1, CTX2 / AppID: FLAY
    # Target Sinks: Console, Remote, File

    test_name = "FileLoggingAllWithCtx_BT"
    test_app_id = "FLAY"
    test_app = FileLoggingTest(test_name, DEBUG)

    msg_size = 60
    num_msgs = 2
    update_match = list(
        map(mul, [msg_size] * num_msgs, range(1, num_msgs + 1))
    )  # [60, 120]

    my_dlt_reader = DltReader()

    # execute test
    test_app.execute_test(my_dlt_reader)

    # verify console logs
    verify_console_logs(test_app=test_app, test_app_id=test_app_id)

    # verify file logs
    verify_file_logs(
        test_app=test_app, test_app_id=test_app_id, update_match=update_match
    )

    # verify remote logs
    verify_remote_logs(test_app=test_app, dlt_reader=my_dlt_reader, test_app_id=test_app_id)

def test_file_logging_all_no_ctx():
    """Test case for All Sinks Without Ctx"""

    # ContextID: Not Defined in ARXML / AppID: FLAN
    # Target Sinks: Console, Remote, File

    test_name = "FileLoggingAllNoCtx_BT"
    test_app_id = "FLAN"
    test_app = FileLoggingTest(test_name, DEBUG)

    msg_size = 60
    num_msgs = 2
    update_match = [
        msg_size * num_msgs
    ]  # no context is defined updated size is size of all msgs streamed without ctx defined

    my_dlt_reader = DltReader()

    # execute test
    test_app.execute_test(my_dlt_reader)

    # verify console logs
    verify_console_logs(test_app=test_app, test_app_id=test_app_id)

    # verify file logging
    verify_file_logs(
        test_app=test_app, test_app_id=test_app_id, update_match=update_match
    )

    # verify remote logs
    verify_remote_logs(test_app=test_app, dlt_reader=my_dlt_reader, test_app_id=test_app_id)

def test_file_logging_console_file_with_ctx():
    """Test case for Console & File Sinks WithCtx"""

    # ContextID: CTX1, CTX2 / AppID: FCFY
    # Target Sinks: Console, File

    test_name = "FileLoggingConsoleFileWithCtx_BT"
    test_app_id = "FCFY"
    test_app = FileLoggingTest(test_name, DEBUG)

    msg_size = 60
    num_msgs = 2
    update_match = list(
        map(mul, [msg_size] * num_msgs, range(1, num_msgs + 1))
    )  # [60, 120]

    my_dlt_reader = DltReader()

    # execute test
    test_app.execute_test(my_dlt_reader)

    # verify console logs
    verify_console_logs(test_app=test_app, test_app_id=test_app_id)

    # verify file logs
    verify_file_logs(
        test_app=test_app, test_app_id=test_app_id, update_match=update_match
    )

    # verify that remote logs should not appear
    verify_remote_logs(test_app=test_app, dlt_reader=my_dlt_reader, test_app_id=test_app_id, logs_enabled=False)

def test_file_logging_console_file_no_ctx():
    """Test case for Console & File Sinks Without Ctx"""

    # ContextID: Not Defined in ARXML / AppID: FCFN
    # Target Sinks: Console, File

    test_name = "FileLoggingConsoleFileNoCtx_BT"
    test_app_id = "FCFN"
    test_app = FileLoggingTest(test_name, DEBUG)

    msg_size = 60
    num_msgs = 2
    update_match = [
        msg_size * num_msgs
    ]  # no context is defined updated size is size of all msgs streamed without ctx defined

    my_dlt_reader = DltReader()

    # execute test
    test_app.execute_test(my_dlt_reader)

    # verify console logs
    verify_console_logs(test_app=test_app, test_app_id=test_app_id)

    # verify file logging
    verify_file_logs(
        test_app=test_app, test_app_id=test_app_id, update_match=update_match
    )

    # verify that remote logs should not appear
    verify_remote_logs(test_app=test_app, dlt_reader=my_dlt_reader, test_app_id=test_app_id, logs_enabled=False)

def test_file_logging_remote_file_with_ctx():
    """Test case for Remote & File Sinks WithCtx"""

    # ContextID: CTX1, CTX2 / AppID: FRFY
    # Target Sinks: Remote, File

    test_name = "FileLoggingRemoteFileWithCtx_BT"
    test_app_id = "FRFY"
    test_app = FileLoggingTest(test_name, DEBUG)

    msg_size = 60
    num_msgs = 2
    update_match = list(
        map(mul, [msg_size] * num_msgs, range(1, num_msgs + 1))
    )  # [60, 120]

    my_dlt_reader = DltReader()

    # execute test
    test_app.execute_test(my_dlt_reader)

    # verify file logs
    verify_file_logs(
        test_app=test_app, test_app_id=test_app_id, update_match=update_match
    )

    # verify that console logs should not appear
    verify_console_logs(test_app=test_app, test_app_id=test_app_id, logs_enabled=False)

    # verify remote logs
    verify_remote_logs(test_app=test_app, dlt_reader=my_dlt_reader, test_app_id=test_app_id)

def test_file_logging_remote_file_no_ctx():
    """Test case for Remote & File Sinks Without Ctx"""

    # ContextID: Not Defined in ARXML / AppID: FRFN
    # Target Sinks: Remote, File

    test_name = "FileLoggingRemoteFileNoCtx_BT"
    test_app_id = "FRFN"
    test_app = FileLoggingTest(test_name, DEBUG)

    msg_size = 60
    num_msgs = 2
    update_match = [
        msg_size * num_msgs
    ]  # no context is defined updated size is size of all msgs streamed without ctx defined

    my_dlt_reader = DltReader()

    # execute test
    test_app.execute_test(my_dlt_reader)

    # verify file logs
    verify_file_logs(
        test_app=test_app, test_app_id=test_app_id, update_match=update_match
    )

    # verify that console logs should not appear
    verify_console_logs(test_app=test_app, test_app_id=test_app_id, logs_enabled=False)

    # verify remote logs
    verify_remote_logs(test_app=test_app, dlt_reader=my_dlt_reader, test_app_id=test_app_id)

def test_file_logging_file_only_with_ctx():
    """Test case for File Sink WithCtx"""

    # ContextID: CTX1, CTX2 / AppID: FLFY
    # Target Sinks: File

    test_name = "FileLoggingFileOnlyWithCtx_BT"
    test_app_id = "FLFY"
    test_app = FileLoggingTest(test_name, DEBUG)

    msg_size = 60
    num_msgs = 2
    update_match = list(
        map(mul, [msg_size] * num_msgs, range(1, num_msgs + 1))
    )  # [60, 120]

    my_dlt_reader = DltReader()

    # execute test
    test_app.execute_test(my_dlt_reader)

    # verify file logs
    verify_file_logs(
        test_app=test_app, test_app_id=test_app_id, update_match=update_match
    )

    # verify that console logs should not appear
    verify_console_logs(test_app=test_app, test_app_id=test_app_id, logs_enabled=False)

    # verify that remote logs should not appear
    verify_remote_logs(test_app=test_app, dlt_reader=my_dlt_reader, test_app_id=test_app_id, logs_enabled=False)


def test_file_logging_file_only_no_ctx():
    """Test case for File Sink Without Ctx"""

    # ContextID: Not Defined in ARXML / AppID: FLFN
    # Target Sinks: File

    test_name = "FileLoggingFileOnlyNoCtx_BT"
    test_app_id = "FLFN"
    test_app = FileLoggingTest(test_name, DEBUG)

    msg_size = 60
    num_msgs = 2
    update_match = [
        msg_size * num_msgs
    ]  # no context is defined updated size is size of all msgs streamed without ctx defined

    my_dlt_reader = DltReader()

    # execute test
    test_app.execute_test(my_dlt_reader)

    # verify file logs
    verify_file_logs(
        test_app=test_app, test_app_id=test_app_id, update_match=update_match
    )

    # verify that console logs should not appear
    verify_console_logs(test_app=test_app, test_app_id=test_app_id, logs_enabled=False)

    # verify that remote logs should not appear
    verify_remote_logs(test_app=test_app, dlt_reader=my_dlt_reader, test_app_id=test_app_id, logs_enabled=False)


def test_file_logging_all_with_diif_loglevels():
    """Test case for All Sinks With Different LogLevels"""

    # ContextID: CTX1 / AppID: FLFY
    # Target Sinks: Console(DEBUG), Remote(INFO), File(ERROR)

    test_name = "FileLoggingAllWithDiffLogLevels_BT"
    test_app_id = "FADL"
    test_app = FileLoggingTest(test_name, DEBUG)

    msg_size = 105
    num_msgs = 2  # number of messages streamed to file
    update_match = [msg_size * num_msgs]

    log_messages = {
        "VERBOSE": "CTX1 FileLoggingAllWithDiffLogLevels_BT with Verbose level",
        "DEBUG": "CTX1 FileLoggingAllWithDiffLogLevels_BT with Debug level",
        "INFO": "CTX1 FileLoggingAllWithDiffLogLevels_BT with Info level",
        "WARN": "CTX1 FileLoggingAllWithDiffLogLevels_BT with Warn level",
        "ERROR": "CTX1 FileLoggingAllWithDiffLogLevels_BT with Error level",
        "FATAL": "CTX1 FileLoggingAllWithDiffLogLevels_BT with Fatal level",
    }

    my_dlt_reader = DltReader()

    # execute test
    test_app.execute_test(my_dlt_reader)

    ################## verify console logs  #################
    assert re.search(log_messages["DEBUG"], test_app.stdout) is not None
    assert re.search(log_messages["INFO"], test_app.stdout) is not None
    assert re.search(log_messages["WARN"], test_app.stdout) is not None
    assert re.search(log_messages["ERROR"], test_app.stdout) is not None
    assert re.search(log_messages["FATAL"], test_app.stdout) is not None

    # excluded logs
    assert re.search(log_messages["VERBOSE"], test_app.stdout) is None

    ################### verify file logs  ###################
    test_app.verify_file_logging(
        startup_match=f"vrte_sync_behavior={VRTE_SYNC_BEHAVIOR}",
        daemon_match=r"Leaving DLT daemon",
        update_match=update_match,
        file_match={
            "match": [f"{test_app_id}.dlt"],
            "notmatch": [f"{test_app_id}_1.dlt"],
        },
    )

    assert len(test_app.file_msgs) == num_msgs
    assert re.search(log_messages["ERROR"], test_app.file_msgs[0]) is not None
    assert re.search(log_messages["FATAL"], test_app.file_msgs[1]) is not None

    ################## verify remote logs  ##################
    app_messages: List[DltMessage] = my_dlt_reader.get_list_filtered(filters=[DltFilterAppId(filters_app_id=test_app_id)])

    assert (
        testkit.check_dlt_messages(
            app_messages,
            [
                log_messages["INFO"],
                log_messages["WARN"],
                log_messages["ERROR"],
                log_messages["FATAL"],
            ],
            DEBUG,
        )
        is True
    )

    # excluded logs
    assert (
        testkit.check_dlt_excluded_messages(
            app_messages,
            [
                log_messages["VERBOSE"],
                log_messages["DEBUG"],
            ],
            DEBUG,
        )
        is True
    )
