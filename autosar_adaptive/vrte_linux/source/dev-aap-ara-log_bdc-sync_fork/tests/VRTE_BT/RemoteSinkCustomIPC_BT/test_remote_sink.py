#!/usr/bin/env python3
#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

import time
# import logging
# import os

from funtatoo import utils
# from funtatoo import globals as cfg
from pytatoo import DltReceive
from framework import utils_extend
from framework import dlt_daemon_extend
from framework import dlt_system
from funtatoo.utils import get_target_info
# from funtatoo.exceptions import UnknownOSError

# time to wait for dltreceive to get the logs from dlt-daemon in seconds
WAIT_FOR_DLT_RECEIVE = 10
# SLEEP_TIME = 3

# def wait_for_message(dlt_daemon, msg, name): # msg could be "~Switched to send direct state."
#     # flag to break waiting loop
#     is_daemon_ready = False

#     # get path and create path
#     dltd_log_dir = str(cfg.test_dir_name) + f"/{name}"
#     app_logs_dir = f"{dltd_log_dir}/app_logs"
#     os.makedirs(app_logs_dir, exist_ok=True)

#     # wait loop
#     while (not is_daemon_ready):
#         dlt_daemon.get_logs(dltd_log_dir)
#         path = dltd_log_dir + "/rb-dltd.log"
#         with open(path, "r", encoding="utf-8") as file:
#             content = file.read()
#             if msg in content: # This means dlt daemon is ready
#                 print(msg, " is received!!!")
#                 is_daemon_ready = True
#             else:
#                 print("... waiting for msg: ", msg," ...")
#                 time.sleep(SLEEP_TIME)
#                 # TODO: create a break point after n times of try


def test_remote_sink(connect_to_target, get_dlt):
    """ RemoteSinkCustomIPC_BT test verification """

    name = "RemoteSinkCustomIPC_BT"
    client, env, path, _ = connect_to_target

    # cleanup for dlt-daemon pipe
    utils.exec_cmd_on_target(client=client, cmd=utils_extend.get_rm_ipc_cmd())

    # copy dlt config file to target
    dlt_cfg_path = utils.copy_dltd_cfg_to_target(client=client, test_name=name)

    # copy ecu config files for app to target
    cfg_path = utils.copy_app_cfg_to_target(client=client, test_name=name)

    # ipc path
    custom_ipc_path = "/opt/vrte/etc/"

    # start dlt daemon process on the target
    dlt_daemon = dlt_daemon_extend.DltDaemon(client=client, cfg_file_path=dlt_cfg_path, custom_ipc_path=custom_ipc_path)
    dlt_daemon.start()
    assert dlt_daemon.is_running is True

    dlt_system_instance = dlt_system.DltSystem(client=client, cfg_file_path=dlt_cfg_path, custom_ipc_path=custom_ipc_path)
    dlt_system_instance.start()
    assert dlt_system_instance.is_running is True

    dlt: DltReceive = get_dlt
    dlt.start_trace()

    # wait_for_message(dlt_daemon, "~Send log-level to context: SYS:JOUR", name)

    # set env variables & pass args to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    env["DLT_PIPE_DIR"] = custom_ipc_path
    exit_status, stdout, _ = utils.run_test(client, env=env, path=path, name=name)
    del env['DLT_PIPE_DIR']
    assert exit_status == 0
    assert len(stdout) != 0

    time.sleep(WAIT_FOR_DLT_RECEIVE)
    dlt.stop_trace()

    # kill the dlt daemon process
    dlt_system_instance.kill()
    assert dlt_system_instance.is_running is False

    dlt_daemon.kill()
    assert dlt_daemon.is_running is False

    app_messages = dlt.get_messages(app_id="RSBT")
    dltd_messages = dlt.get_messages(app_id="DLTD")
    target_info = get_target_info()
    if target_info.domain == "VRTEonQNX":
        system_messages = dlt.get_messages(app_id="QSYM")
    elif target_info.domain == "VRTEonLinux":
        system_messages = dlt.get_messages(app_id="SYS")
    else:
        logging.error(
            "target domain name doesn't match with VRTEonQNX or VRTEonLinux"
        )
        raise UnknownOSError("Unknown operating system")

    assert len(system_messages) > 0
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
