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

import time
import logging
from exceptions import UnknownOSError
import heap_tracer
from dlt_daemon import DltDaemon
from dlt_system import DltSystem
from pytatoo import DltMessage, DltReader
from pytatoo.dlt.filter import DltFilterAppId
from typing import List
import testkit

# time to wait for dltreader to get the logs from dlt-daemon in seconds
WAIT_FOR_DLT_READER = 10

def test_remote_sink():
    """ RemoteSinkCustomIPC_BT test verification """
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "RemoteSinkCustomIPC_BT"

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    # cleanup for dlt-daemon pipe
    testkit.exec_cmd_on_target(connection_details=connection_details, cmd=testkit.get_rm_ipc_cmd())

    # copy dlt config file to target
    dlt_cfg_path = testkit.copy_dltd_cfg_to_target(connection_details=connection_details, test_name=name)

    # copy ecu config files for app to target
    cfg_path = testkit.copy_app_cfg_to_target(connection_details=connection_details, test_name=name)

    # ipc path
    custom_ipc_path = "/opt/vrte/etc/"

    # start dlt daemon process on the target
    dlt_daemon = DltDaemon(connection_details, cfg_file_path=dlt_cfg_path, custom_ipc_path=custom_ipc_path)
    dlt_daemon.start()
    assert dlt_daemon.dlt_daemon.is_running() is True

    dlt_system = DltSystem(connection_details, cfg_file_path=dlt_cfg_path, custom_ipc_path=custom_ipc_path)
    dlt_system.start()
    assert dlt_system.dlt_system.is_running() is True

    my_dlt_reader = DltReader()
    my_dlt_reader.connect()

    # wait_for_message(dlt_daemon, "~Send log-level to context: SYS:JOUR", name)

    # set env variables & pass args to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    env["DLT_PIPE_DIR"] = custom_ipc_path

    exit_status, stdout, _ = testkit.run_tests_app(name=name, path=test_path, args=[], env=env, connection_details=connection_details)

    del env['DLT_PIPE_DIR']
    assert exit_status == 0
    assert len(stdout) != 0

    target_info = testkit.get_variant_data()
    if target_info.get('domain') == "VRTEonQNX":
        command = f"echo \"testmessage for RemoteSinkCustomIPC_BT.\" > /dev/slog2/stdout"
    elif target_info.get('domain') == "VRTEonLinux":
        command = f"logger \"testmessage for RemoteSinkCustomIPC_BT.\""
    else:
        logging.error(
            "target domain name doesn't match with VRTEonQNX or VRTEonLinux"
        )
        raise UnknownOSError("Unknown operating system")

    exit_status, stdout_str, _ = testkit.exec_cmd_on_target(connection_details, command)

    time.sleep(WAIT_FOR_DLT_READER)
    my_dlt_reader.shutdown()

    # kill the dlt daemon process
    dlt_system.kill()
    assert dlt_system.dlt_system.is_running() is False

    dlt_daemon.kill()
    assert dlt_daemon.dlt_daemon.is_running() is False

    app_messages: List[DltMessage] = my_dlt_reader.get_list_filtered(filters=[DltFilterAppId(filters_app_id='RSBT')])
    dltd_messages: List[DltMessage] = my_dlt_reader.get_list_filtered(filters=[DltFilterAppId(filters_app_id='DLTD')])


    if target_info.get('domain') == "VRTEonQNX":
        system_messages: List[DltMessage] = my_dlt_reader.get_list_filtered(filters=[DltFilterAppId(filters_app_id='QSYM')])
    elif target_info.get('domain') == "VRTEonLinux":
        system_messages: List[DltMessage] = my_dlt_reader.get_list_filtered(filters=[DltFilterAppId(filters_app_id='SYS')])
    else:
        logging.error(
            "target domain name doesn't match with VRTEonQNX or VRTEonLinux"
        )
        raise UnknownOSError("Unknown operating system")

    assert len(system_messages) > 0
    assert testkit.check_dlt_messages(system_messages, ["testmessage for RemoteSinkCustomIPC_BT."]) is True
    assert testkit.check_dlt_messages(app_messages, ["Warn log # 60"]) is True
    assert (
        testkit.check_dlt_messages(
            dltd_messages,
            [
                "Unregistered ApID 'RSBT'",
                "ApplicationID 'RSBT' registered for PID.*, Description=RSBT_applicationDescription",
            ],
        )
        is True
    )

    env.update(heap_tracer.finish(ht_state))
