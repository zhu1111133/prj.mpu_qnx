#!/usr/bin/env python3
#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

import time

from funtatoo import utils
from funtatoo.dlt_daemon import DltDaemon
from pytatoo import DltReceive

# time to wait for dltreceive to get the logs from dlt-daemon in seconds
WAIT_FOR_DLT_RECEIVE = 3


def test_remote_sink(connect_to_target, get_dlt):
    """ RemoteSink_BT test verification """

    name = "RemoteSink_BT"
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
    assert exit_status == 0
    assert len(stdout) != 0

    time.sleep(WAIT_FOR_DLT_RECEIVE)
    dlt.stop_trace()

    # kill the dlt daemon process
    dlt_daemon.kill()
    assert dlt_daemon.is_running is False

    app_messages = dlt.get_messages(app_id="RSBT")
    dltd_messages = dlt.get_messages(app_id="DLTD")

    assert utils.check_dlt_messages(app_messages, ["Warn log # 60"]) is True
    assert (
        utils.check_dlt_messages(
            dltd_messages,
            [
                "Unregistered ApID 'RSBT'",
                "ApplicationID 'RSBT' registered for PID.*, Description=RSBT_applicationDescription",
            ],
        )
        is True
    )
