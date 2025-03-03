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
import time

from funtatoo import utils
from funtatoo.dlt_daemon import DltDaemon
from pytatoo import DltReceive

# time to wait for dltreceive to get the logs from dlt-daemon in seconds
WAIT_FOR_DLT_RECEIVE = 3
DEBUG = True


def verify_console_logs(stdout):
    """ Verify logs for console sink where loglevel is kInfo"""

    assert not re.search(r"Ctx1 LoggingWithoutDltContext with Verbose level", stdout)
    assert not re.search(r"Ctx1 LoggingWithoutDltContext with Debug level", stdout)
    assert re.search(r"Ctx1 LoggingWithoutDltContext with Info level", stdout)
    assert re.search(r"Ctx1 LoggingWithoutDltContext with Warn level", stdout)
    assert re.search(r"Ctx1 LoggingWithoutDltContext with Error level", stdout)
    assert re.search(r"Ctx1 LoggingWithoutDltContext with Fatal level", stdout)

    assert not re.search(r"Ctx2 LoggingWithoutDltContext with Verbose level", stdout)
    assert not re.search(r"Ctx2 LoggingWithoutDltContext with Debug level", stdout)
    assert re.search(r"Ctx2 LoggingWithoutDltContext with Info level", stdout)
    assert re.search(r"Ctx2 LoggingWithoutDltContext with Warn level", stdout)
    assert re.search(r"Ctx2 LoggingWithoutDltContext with Error level", stdout)
    assert re.search(r"Ctx2 LoggingWithoutDltContext with Fatal level", stdout)


def verify_remote_logs(remote_output):
    """ Verify logs for remote sink where loglevel is kError"""

    assert (
        utils.check_dlt_included_messages(
            remote_output,
            ["Ctx2 LoggingWithoutDltContext with Error level", "Ctx2 LoggingWithoutDltContext with Fatal level", "Ctx1 LoggingWithoutDltContext with Error level", "Ctx1 LoggingWithoutDltContext with Fatal level"],
            DEBUG,
        )
        is True
    )

    assert (
        utils.check_dlt_excluded_messages(
            remote_output,
            [
                "Ctx1 LoggingWithoutDltContext with Verbose level",
                "Ctx1 LoggingWithoutDltContext with Debug level",
                "Ctx1 LoggingWithoutDltContext with Info level",
                "Ctx1 LoggingWithoutDltContext with Warn level",
                "Ctx2 LoggingWithoutDltContext with Verbose level",
                "Ctx2 LoggingWithoutDltContext with Debug level",
                "Ctx2 LoggingWithoutDltContext with Info level",
                "Ctx2 LoggingWithoutDltContext with Warn level",
            ],
            DEBUG,
        )
        is True
    )


def test_logging_without_dltcontext(connect_to_target, get_dlt):
    """ LoggingWithoutDltContext_BT test verification """

    name = "LoggingWithoutDltContext_BT"
    client, env, path, _ = connect_to_target

    # cleanup for dlt-daemon pipe
    utils.exec_cmd_on_target(client=client, cmd="rm -rf /tmp/dev-aap-dlt")

    # copy dlt config file to target
    dlt_cfg_path = utils.copy_dltd_cfg_to_target(client=client, test_name=name)

    # copy ecu config files for app to target
    cfg_path = utils.copy_app_cfg_to_target(client=client, test_name=name)

    # start dlt daemon process on the target
    dlt_daemon = DltDaemon(client=client, cfg_file_path=dlt_cfg_path)
    dlt_daemon.start()
    assert dlt_daemon.is_running is True

    dlt: DltReceive = get_dlt
    dlt.start_trace()

    # set env variables & pass args to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    exit_status, stdout, _ = utils.run_test(client, env=env, path=path, name=name)

    if DEBUG:
        print("CONSOLE OUTPUT:\n", stdout)

    assert exit_status == 0
    assert len(stdout) != 0

    time.sleep(WAIT_FOR_DLT_RECEIVE)
    dlt.stop_trace()

    # kill the dlt daemon process
    dlt_daemon.kill()
    assert dlt_daemon.is_running is False

    app_messages = dlt.get_messages(app_id="LWDC")

    verify_console_logs(stdout)
    verify_remote_logs(app_messages)
