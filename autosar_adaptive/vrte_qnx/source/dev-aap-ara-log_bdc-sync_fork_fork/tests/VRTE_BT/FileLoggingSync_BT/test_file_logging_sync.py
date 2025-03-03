#!/usr/bin/env python3
#==============================================================================================
# C O P Y R I G H T
#----------------------------------------------------------------------------------------------
# (c) [2022-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#==============================================================================================

import os
import re
import globals as cfg
from dlt_daemon import DltDaemon
from pathlib import Path
import heap_tracer
import testkit

DEBUG = False
SLEEP_TIME = 3


def check_update_size(test_name="", check_size_list=None):
    """
    Check the expected update size and the actual updated size.
    """
    if check_size_list is None:
        check_size_list = []

    with open(f"{cfg.test_dir}/{test_name}/rb-dltd-err.log", "r", encoding="utf-8") as log_file:
        dic_list: list = []
        for line in log_file.readlines():
            if "DEBUG" in line:
                continue
            if re.match(r"^func=" ,line) is None:
                continue
            line = line.rstrip("\n")
            data = line.split(" ")
            dic: dict = {}
            for element in data:
                (key, value) = element.split('=')
                dic[key] = value
            dic_list.append(dic)
        fileno = -1
        update_size = 0
        update_size_list = []
        for dic in dic_list:
            func_name = dic["func"]
            if func_name == "fopen":
                if ".dlt" in dic["filename"]:
                    fileno = int(dic["fileno"])
            elif func_name == "fflush":
                if fileno == int(dic["fileno"]):
                    update_size = int(dic["updated_size"])
                    # Remove duplicates
                    if not update_size_list or update_size_list[-1] != update_size:
                        update_size_list.append(update_size)
            elif func_name in ["fwrite", "fsync"]:
                pass
            else:
                print("unexpected funcname " + func_name)

    result = True
    for num, check_size in enumerate(check_size_list):
        if check_size != update_size_list[num]:
            result = False
            break
    return result

def check_file_logging(app_logs_dir, exist_files, non_exist_files):
    """
    Check existance of the file logging
    """
    result = True
    for exist_file in exist_files:
        my_file = Path(f"{app_logs_dir}/{exist_file}")
        result = result and my_file.is_file()
    for non_exist_file in non_exist_files:
        my_file = Path(f"{app_logs_dir}/{non_exist_file}")
        result = result and (not my_file.is_file())
    return result

class TestFileLoggingSync:
    """ File Logging Class """

    def execute_test(
        self,
        test_name,
        startup_match="",
        client_match="",
        daemon_match=re.compile("Leaving DLT daemon"),
        update_match=None,
        file_match=None,
    ):
        """
        Function to execute the test program.
        This function runs the test application, and reads the logs to verify the sync behavior.
        This function is called by each test case.
        """
        if update_match is None:
            update_match = []

        if file_match is None:
            file_match = {}

        connection_details = testkit.create_connection_details()
        env, test_path, report_dir = testkit.initialize_test_environment()

        ht_state = heap_tracer.start(test_name, connection_details, test_path, report_dir)
        env.update(heap_tracer.get_env(ht_state))

        # cleanup for dlt-daemon pipe
        testkit.exec_cmd_on_target(connection_details, cmd=testkit.get_rm_ipc_cmd())

        # copy dlt config file to target
        dlt_cfg_path = testkit.copy_dltd_cfg_to_target(connection_details, test_name=test_name)
        # copy libloghool.so to target to hook
        hook_lib = cfg.bt_bin_dir.joinpath("lib", "libloghook.so")
        testkit.copy_to_target(connection_details, hook_lib, f"{dlt_cfg_path}")

        # setup for dlt-daemon
        testkit.exec_cmd_on_target(connection_details, f"mkdir -p /tmp/{test_name}") # This is not required to be changed when changing IPC path
        testkit.exec_cmd_on_target(connection_details, f"rm -rf /tmp/{test_name}/*") # This is not required to be changed when changing IPC path

        # start dlt daemon process on the target
        dlt_daemon = DltDaemon(connection_details, cfg_file_path=dlt_cfg_path)
        dlt_daemon.dlt_daemon.process_configuration.append_to_environment_variable(
            name="LD_PRELOAD", value=f"{dlt_cfg_path}/libloghook.so"
        )
        dlt_daemon.start()
        assert dlt_daemon.dlt_daemon.is_running() is True

        # copy flatcfg config files required for the test app to target
        cfg_path = testkit.copy_app_cfg_to_target(connection_details, test_name=test_name)

        # set env variables & pass args to run the test
        env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
        exit_status, stdout, stderr = testkit.run_tests_app(name=test_name, path=test_path, args=[], env=env, connection_details=connection_details)

        assert exit_status == 0
        assert len(stdout) != 0
        # kill the dlt daemon process
        dlt_daemon.kill()
        assert dlt_daemon.dlt_daemon.is_running() is False
        # collect the logs
        dltd_log_dir = str(cfg.test_dir_name) + f"/{test_name}"
        app_logs_dir = f"{dltd_log_dir}/app_logs"
        os.makedirs(app_logs_dir, exist_ok=True)
        dlt_daemon.get_logs(dltd_log_dir)
        testkit.copy_to_host(connection_details, f"/tmp/{test_name}/", app_logs_dir, ".*", True)

        if DEBUG:
            print("STDOUT:\n", stdout)
            print("STDERR:\n", stderr)

            print("rb-dltd.log:")
            with open(f"{dltd_log_dir}/rb-dltd.log", 'r', encoding="utf-8") as file:
                for line in file:
                    print(line)

            print("rb-dltd-err.log:")
            with open(f"{dltd_log_dir}/rb-dltd-err.log", "r") as file:
                for line in file:
                    print(line)

        # assert check sync parameter.
        with open(f"{dltd_log_dir}/rb-dltd.log", 'r', encoding="utf-8") as file:
            rb_dltd_out = file.read()
            assert re.search(startup_match, rb_dltd_out) is not None
            assert re.search(daemon_match, rb_dltd_out) is not None

        # assert check log.
        assert re.search(client_match, stdout) is not None

        # assert check update size for each sync configuration
        assert check_update_size(test_name, update_match)

        # check file name
        match_count = 0
        nomatch_count = 0
        with open(f"{dltd_log_dir}/rb-dltd-err.log", 'r', encoding="utf-8") as file:
            for file_name in file_match["match"]:
                if re.search(file_name, file.read()):
                    match_count += 1
                file.seek(0)
            for file_name in file_match["notmatch"]:
                if not re.search(file_name, file.read()):
                    nomatch_count += 1
                file.seek(0)
        # assert check the matched file name
        assert match_count == len(file_match["match"])
        # assert check the unmatched file name
        assert nomatch_count == len(file_match["notmatch"])

        env.update(heap_tracer.finish(ht_state))


    def test_file_logging_sync_on_msg(self):
        """ File logging test for Sync Behaviour On message """
        self.execute_test(
            "FileLoggingSyncOnMsg_BT",
            startup_match="vrte_sync_behavior=1",
            client_match=r"ECU1 LFOM LTOF log warn V 1 \[Warn log # 3\]",
            daemon_match=r"Leaving DLT daemon",
            update_match=[61, 122, 183],
            file_match={"match": ["LFOM.dlt"], "notmatch": ["LFOM_1.dlt"]},
        )

    def test_file_logging_sync_on_daemon_exit(self):
        """ File logging test for Sync Behaviour On Daemon Exit """

        self.execute_test(
            "FileLoggingSyncOnDaemonExit_BT",
            startup_match="vrte_sync_behavior=2",
            client_match=r"ECU1 LFDA LTOF log info V 1 \[Info log # 3\]",
            daemon_match=r"Leaving DLT daemon",
            update_match=[183],
            file_match={"match": ["LFDA.dlt"], "notmatch": ["LFDA_1.dlt"]},
        )

    def test_file_logging_sync_on_specific_size(self):
        """ File logging test for Sync Behaviour On Specific size """

        self.execute_test(
            "FileLoggingSyncOnSpecificSize_BT",
            startup_match="vrte_sync_behavior=16",
            client_match=r"ECU1 LFSS LTOF log warn V 2 \[Warn log # 30\]",
            daemon_match=r"Leaving DLT daemon",
            update_match=[455, 910, 1365, 1820],
            file_match={"match": ["LFSS.dlt"], "notmatch": ["LFSS_1.dlt"]},
        )

    def test_file_logging_sync_on_file_size(self):
        """ Test case for Sync Behaviour On File size """

        self.execute_test(
            "FileLoggingSyncOnFileSize",
            startup_match="vrte_sync_behavior=32",
            client_match=r"ECU1 LFFS LTOF log warn V 2 \[Warn log # 80\]",
            daemon_match=r"Leaving DLT daemon",
            update_match=[975, 1950, 2925],
            file_match={
                "match": ["LFFS_1.dlt", "LFFS_2.dlt", "LFFS_3.dlt"],
                "notmatch": ["LFFS_0.dlt", "LFFS_4.dlt"],
            },
        )

    def test_file_logging_discard_old(self):
        """ File logging test for overwriting stratergy discard old """

        self.execute_test(
            "FileLoggingDiscardOld_BT",
            startup_match="vrte_sync_behavior=32",
            client_match=r"ECU1 LFDO LTOF log warn V 2 \[Warn log # 160\]",
            daemon_match=r"Leaving DLT daemon",
            update_match=[975, 1950, 2925, 3900, 4875, 5850, 6825, 7800, 8775, 9750],
            file_match={
                "match": ["LFDO_1.dlt", "LFDO_2.dlt", "LFDO_3.dlt",
                "LFDO_4.dlt", "LFDO_5.dlt", "LFDO_6.dlt",
                "LFDO_7.dlt", "LFDO_8.dlt", "LFDO_9.dlt",
                "LFDO_10.dlt"],
                "notmatch": [],
            },
        )

        # check .dlt file
        dltd_log_dir = str(cfg.test_dir_name) + "/FileLoggingDiscardOld_BT"
        app_logs_dir = f"{dltd_log_dir}/app_logs"
        exist_files = ["LFDO_8.dlt", "LFDO_9.dlt", "LFDO_10.dlt"]
        non_exist_files = ["LFDO_1.dlt", "LFDO_2.dlt", "LFDO_3.dlt",
                "LFDO_4.dlt", "LFDO_5.dlt", "LFDO_6.dlt",
                "LFDO_7.dlt"]
        assert check_file_logging(app_logs_dir, exist_files, non_exist_files)


    def test_file_logging_discard_new(self):
        """ File logging test for overwriting stratergy discard new """

        self.execute_test(
            "FileLoggingDiscardNew_BT",
            startup_match="vrte_sync_behavior=32",
            client_match=r"ECU1 LFDN LTOF log warn V 2 \[Warn log # 160\]",
            daemon_match=r"Leaving DLT daemon",
            update_match=[975, 1950, 2925],
            file_match={
                "match": ["LFDN_1.dlt", "LFDN_2.dlt", "LFDN_3.dlt"],
                "notmatch": ["LFDN_4.dlt", "LFDN_5.dlt", "LFDN_6.dlt"],
            },
        )
        # check .dlt file
        dltd_log_dir = str(cfg.test_dir_name) + "/FileLoggingDiscardNew_BT"
        app_logs_dir = f"{dltd_log_dir}/app_logs"
        exist_files = ["LFDN_1.dlt", "LFDN_2.dlt", "LFDN_3.dlt"]
        non_exist_files = ["LFDN_4.dlt", "LFDN_5.dlt", "LFDN_6.dlt"]
        assert check_file_logging(app_logs_dir, exist_files, non_exist_files)
