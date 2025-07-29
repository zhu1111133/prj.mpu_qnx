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

import os
import re
import time

from pathlib import Path
from funtatoo import utils
from funtatoo import globals as cfg
from funtatoo.dlt_daemon import DltDaemon

SLEEP_TIME = 3


def check_update_size(test_name="", check_size_list=None):
    """
    Check the expected update size and the actual updated size.
    """
    if check_size_list is None:
        check_size_list = []

    with open(
        f"{cfg.test_dir}/{test_name}/rb-dltd-err.log", "r", encoding="utf-8"
    ) as log_file:
        dic_list: list = []
        for line in log_file.readlines():
            if "DEBUG" in line:
                continue
            line = line.rstrip("\n")
            data = line.split(" ")
            dic: dict = {}
            for element in data:
                (key, value) = element.split("=")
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


class FileLoggingTest:
    """File Logging Class"""

    use_custom_dlt_conf = False

    def __init__(self, connect_to_target, get_dlt, test_name, debug=False):
        self.test_name = test_name
        self.client, self.env, self.test_path, self.args = connect_to_target
        self.dlt_receive = get_dlt

        self.dlt_cfg_path = None
        self.app_cfg_path = None
        self.dlt_daemon = None

        self.exit_status = None
        self.stdout = None
        self.stderr = None

        self.file_msgs = None

        self.dltd_log_dir = None
        self.app_logs_dir = None
        self.debug = debug

        self._setup_dltd()
        self._setup_test_app()

    def _setup_dltd(self):        
        # clenup for dlt-daemon pipe
        utils.exec_cmd_on_target(self.client, f"rm -rf /tmp/dev-aap-dlt")

        if FileLoggingTest.use_custom_dlt_conf:
            cwd = str(utils.get_current_src_path())
            dlt_etc_dir = "/opt/vrte/dev-aap-dlt/etc"
            utils.transfer_to_target(self.client, f"{cwd}/dlt.conf", dlt_etc_dir)
            utils.transfer_to_target(self.client, f"{cwd}/dlt_message_filter.conf", dlt_etc_dir)

            utils.exec_cmd_on_target(self.client, "chmod 755 /opt/vrte/dev-aap-dlt/etc/*")

        # copy dlt config file to target
        self.dlt_cfg_path = utils.copy_dltd_cfg_to_target(
            client=self.client, test_name=self.test_name
        )

        # copy libloghook.so to target
        hook_lib = cfg.bt_bin_dir.joinpath("lib", "libloghook.so")
        utils.transfer_to_target(self.client, hook_lib, self.dlt_cfg_path)

        # setup for dlt-daemon
        utils.exec_cmd_on_target(self.client, f"mkdir -p /tmp/{self.test_name}")
        utils.exec_cmd_on_target(self.client, f"rm -rf /tmp/{self.test_name}/*")

    def _start_dltd(self):
        # start dlt daemon process on the target
        self.dlt_daemon = DltDaemon(client=self.client, cfg_file_path=self.dlt_cfg_path)
        self.dlt_daemon.dlt_daemon.env_variables.append(
            ("LD_PRELOAD", f"{self.dlt_cfg_path}/libloghook.so")
        )
        self.dlt_daemon.start()
        assert self.dlt_daemon.is_running is True

    def _setup_test_app(self):
        # copy flatcfg config files required for the test app to target
        self.app_cfg_path = utils.copy_app_cfg_to_target(
            client=self.client, test_name=self.test_name
        )

        # set env variables & pass args to run the test
        self.env["ECUCFG_ENV_VAR_ROOTFOLDER"] = self.app_cfg_path

    def _kill_dtld(self):
        # kill the dlt daemon process
        self.dlt_daemon.kill()
        assert self.dlt_daemon.is_running is False

    def _get_logs(self):
        # collect the logs
        self.dltd_log_dir = str(cfg.test_dir_name) + f"/{self.test_name}"
        self.app_logs_dir = f"{self.dltd_log_dir}/app_logs"
        os.makedirs(self.app_logs_dir, exist_ok=True)
        self.dlt_daemon.get_logs(self.dltd_log_dir)
        utils.transfer_to_host(
            self.client, f"/tmp/{self.test_name}/*", self.app_logs_dir
        )

        if self.debug:
            print("STDOUT:\n", self.stdout)
            print("STDERR:\n", self.stderr)

            print("rb-dltd.log:")
            with open(
                f"{self.dltd_log_dir}/rb-dltd.log", "r", encoding="utf-8"
            ) as file:
                for line in file:
                    print(line)

            print("rb-dltd-err.log:")
            with open(f"{self.dltd_log_dir}/rb-dltd-err.log", "r") as file:
                for line in file:
                    print(line)

    def _verify_file_logging_data(
        self, startup_match, client_match, daemon_match, update_match, file_match
    ):
        # assert check sync parameter.
        with open(f"{self.dltd_log_dir}/rb-dltd.log", "r", encoding="utf-8") as file:
            rb_dltd_out = file.read()
            assert re.search(startup_match, rb_dltd_out) is not None
            assert re.search(daemon_match, rb_dltd_out) is not None

        # assert check log.
        assert re.search(client_match, self.stdout) is not None

        # assert check update size for each sync configuration
        assert check_update_size(self.test_name, update_match)

        # check file name
        match_count = 0
        nomatch_count = 0
        with open(
            f"{self.dltd_log_dir}/rb-dltd-err.log", "r", encoding="utf-8"
        ) as file:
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

    def verify_file_logging(
        self,
        startup_match="",
        client_match="",
        daemon_match=re.compile("Leaving DLT daemon"),
        update_match=None,
        file_match=None,
    ):
        """
        1. Verifies that DLTD has loaded with correct synch behavior and has sucessfully terminated.
        2. Verifies the file size for each log message written to file.
        3. Verifies the logs are written to correct file.
        4. Get the log messages written into dlt file.
        """

        if update_match is None:
            update_match = []

        if file_match is None:
            file_match = {}

        self._verify_file_logging_data(
            startup_match, client_match, daemon_match, update_match, file_match
        )

        # TODO: Write custom class to read data from .dlt file
        from pydlt import DltFileReader

        self.file_msgs = []
        for file_name in os.listdir(self.app_logs_dir):
            if file_name.endswith(".dlt"):
                for msg in DltFileReader(f"{self.app_logs_dir}/{file_name}"):
                    self.file_msgs.append(str(msg))

        if self.debug:
            print("File Log Messages: ", self.file_msgs)

    def execute_test(self):
        """
        Function to execute the test program.
        """

        # start dlt-daemon
        self._start_dltd()

        # start dlt trace
        self.dlt_receive.start_trace()

        # wait dlt-daemon startup
        time.sleep(SLEEP_TIME)
        
        self.exit_status, self.stdout, self.stderr = utils.run_test(
            self.client, env=self.env, path=self.test_path, name=self.test_name
        )
        assert self.exit_status == 0

        # stop dlt trace
        time.sleep(SLEEP_TIME)
        self.dlt_receive.stop_trace()

        # kill dlt-daemon
        self._kill_dtld()

        # get app logs from target
        self._get_logs()
