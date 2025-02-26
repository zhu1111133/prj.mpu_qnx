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

import os
import re
import time

from funtatoo import utils
from funtatoo.dlt_daemon import DltDaemon
from pytatoo import DltReceive
from funtatoo import globals as cfg

# time to wait for dltreceive to get the logs from dlt-daemon in seconds
WAIT_FOR_DLT_RECEIVE = 3
DEBUG = True


def verify_console_logs(console_output):
    """ Verify logs for console sink where loglevel is kInfo"""

    assert not re.search(r"Ctx1 Logging with Verbose level", console_output)
    assert not re.search(r"Ctx1 Logging with Debug level", console_output)
    assert re.search(r"Ctx1 Logging with Info level", console_output)
    assert re.search(r"Ctx1 Logging with Warn level", console_output)
    assert re.search(r"Ctx1 Logging with Error level", console_output)
    assert re.search(r"Ctx1 Logging with Fatal level", console_output)

    assert not re.search(r"Ctx2 Logging with Verbose level", console_output)
    assert not re.search(r"Ctx2 Logging with Debug level", console_output)
    assert not re.search(r"Ctx2 Logging with Info level", console_output)
    assert not re.search(r"Ctx2 Logging with Warn level", console_output)
    assert re.search(r"Ctx2 Logging with Error level", console_output)
    assert re.search(r"Ctx2 Logging with Fatal level", console_output)

def verify_remote_logs(remote_output):
    """ Verify logs for remote sink where loglevel is kError"""

    assert (
        utils.check_dlt_included_messages(
            remote_output,
            [
                "Ctx1 Logging with Error level",
                "Ctx1 Logging with Fatal level",
                "Ctx2 Logging with Info level",
                "Ctx2 Logging with Warn level",
                "Ctx2 Logging with Error level",
                "Ctx2 Logging with Fatal level",
            ],
            DEBUG,
        )
        is True
    )

    assert (
        utils.check_dlt_excluded_messages(
            remote_output,
            [
                "Ctx1 Logging with Verbose level",
                "Ctx1 Logging with Debug level",
                "Ctx1 Logging with Info level",
                "Ctx1 Logging with Warn level",
                "Ctx2 Logging with Verbose level",
                "Ctx2 Logging with Debug level",
            ],
            DEBUG,
        )
        is True
    )
def test_logging_with_multiple_sinks(connect_to_target, get_dlt):
    """ LoggingWithMultipleSinks_BT test verification """

    name = "LoggingWithMultipleSinks_BT"
    use_custom_dlt_conf = True
    debug = True
    client, env, path, _ = connect_to_target

    # cleanup for dlt-daemon pipe
    utils.exec_cmd_on_target(client=client, cmd="rm -rf /tmp/dev-aap-dlt")

    # copy dlt config file to target
    dlt_cfg_path = utils.copy_dltd_cfg_to_target(client=client, test_name=name)

    # copy ecu config files for app to target
    cfg_path = utils.copy_app_cfg_to_target(client=client, test_name=name)

    if use_custom_dlt_conf:
        cwd = str(utils.get_current_src_path())
        dlt_etc_dir = "/opt/vrte/dev-aap-dlt/etc"
        utils.transfer_to_target(client, f"{cwd}/dlt.conf", dlt_etc_dir)

        utils.exec_cmd_on_target(client, "chmod 755 /opt/vrte/dev-aap-dlt/etc/*")

    # start dlt daemon process on the target
    dlt_daemon = DltDaemon(client=client, cfg_file_path=dlt_cfg_path)
    dlt_daemon.start()
    assert dlt_daemon.is_running is True

    dlt: DltReceive = get_dlt
    dlt.start_trace()

    # set env variables & pass args to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    exit_status, console_output, _ = utils.run_test(client, env=env, path=path, name=name)

    if DEBUG:
        print("CONSOLE LOG OUTPUT :\n", console_output)

    assert exit_status == 0
    assert len(console_output) != 0

    time.sleep(WAIT_FOR_DLT_RECEIVE)
    dlt.stop_trace()

    # kill the dlt daemon process
    dlt_daemon.kill()
    assert dlt_daemon.is_running is False

    if debug:
        dltd_log_dir = str(cfg.test_dir_name) + f"/{name}"
        if not os.path.exists(dltd_log_dir):
            os.mkdir(dltd_log_dir)
        dlt_daemon.get_logs(dltd_log_dir)

        print("rb-dltd.log:")
        with open(f"{dltd_log_dir}/rb-dltd.log", 'r') as file:
            for line in file:
                print(line)

        print("rb-dltd-err.log:")
        with open(f"{dltd_log_dir}/rb-dltd-err.log", 'r') as file:
            for line in file:
                print(line)

    remote_output = dlt.get_messages(app_id="LWMS")

    if DEBUG:
        print("REMOTE LOG OUTPUT:\n", remote_output)

    verify_console_logs(console_output)
    verify_remote_logs(remote_output)
