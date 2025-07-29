#!/usr/bin/env python3
# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © [2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

import time
import re

from funtatoo import utils
from funtatoo.dlt_daemon import DltDaemon
from pytatoo import DltReceive

# time to wait for dltreceive to get the logs from dlt-daemon in seconds
WAIT_FOR_DLT_RECEIVE = 3
DEBUG = False


def test_read_config_with_create_logger(connect_to_target, get_dlt):
    """ReadConfigWithCreateLogger_BT test verification"""

    # arrange
    name = "ReadConfigWithCreateLogger_BT"
    app_id = "RCCL"
    client, env, test_path, _ = connect_to_target

    excluded_msgs = [
        "CTBI: verbose message before initialize",
    ]

    included_msgs = [
        "CTBI: debug message before initialize",
        "CTBI: fatal message before initialize",
        "CTBI: info message after initialize",
        "CTBI: warn message after initialize",
        "CTAI: warn message after initialize",
    ]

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
    exit_status, stdout, stderr = utils.run_test(
        client, env=env, path=test_path, name=name
    )
    assert exit_status == 0
    assert len(stdout) != 0

    time.sleep(WAIT_FOR_DLT_RECEIVE)
    dlt.stop_trace()

    # kill the dlt daemon process
    dlt_daemon.kill()
    assert dlt_daemon.is_running is False

    if DEBUG:
        print("STDOUT:\n", stdout)
        print("STDERR:\n", stderr)

    for msg in excluded_msgs:
        assert re.search(msg, stdout) is None

    for msg in included_msgs:
        assert re.search(msg, stdout) is not None

    app_messages = dlt.get_messages(app_id=app_id)
    assert utils.check_dlt_included_messages(app_messages, included_msgs, DEBUG) is True
    assert utils.check_dlt_excluded_messages(app_messages, excluded_msgs, DEBUG) is True
