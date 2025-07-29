#!/usr/bin/env python3
# ============================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------------------
# (c) [2021-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ============================================================================================

import os
import re
import time
import testkit
from  dlt_daemon import DltDaemon
import globals as cfg

def test_disable_logging():
    connection_details = testkit.create_connection_details()
    env, test_path, _ = testkit.initialize_test_environment()
    name="DisableLogging_CT"
    debug = True
    use_custom_dlt_conf = True
    sleep_time = 2

    # copy dlt config file to target
    dlt_cfg_path = testkit.copy_dltd_cfg_to_target(connection_details, test_name=name)

    # copy ecu config files for app to target
    cfg_path = testkit.copy_app_cfg_to_target(connection_details, test_name=name)

    # set custom dlt conf
    if use_custom_dlt_conf:
        cwd = str(testkit.get_current_src_path())
        dlt_etc_dir = "/opt/vrte/dev-aap-dlt/etc"
        testkit.copy_to_target(connection_details, f"{cwd}/dlt_message_filter.conf", dlt_etc_dir)

        testkit.exec_cmd_on_target(connection_details, "chmod 755 /opt/vrte/dev-aap-dlt/etc/*")

    # start dlt daemon process on the target
    dlt_daemon = DltDaemon(connection_details, cfg_file_path=dlt_cfg_path)
    dlt_daemon.start()
    assert dlt_daemon.dlt_daemon.is_running() is True

    # set env variables & pass args to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    args = ["localhost", "3490"]

    exit_status, outlog, errlog = testkit.run_tests_app(name=name, path=test_path, args=args, env=env, connection_details=connection_details)

    time.sleep(sleep_time)

    # kill dlt daemon process
    dlt_daemon.kill()
    assert dlt_daemon.dlt_daemon.is_running() is False

    if debug:
        print("STDOUT:\n", outlog)
        print("STDERR:\n", errlog)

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

    assert exit_status == 0
    assert len(outlog) != 0

    assert re.search(r"ECU1 DLCT CHNG log warn V 1 \[This log message should be discarded\]", outlog) is None
    assert re.search(r"ECU1 DLCT CHNG log warn V 1 \[This log message should be discarded\]", outlog) is None
    assert re.search(r"DisableLogging_CT: Logging is disabled, disablelogging is read from flatcfg config successfully", outlog) is not None
