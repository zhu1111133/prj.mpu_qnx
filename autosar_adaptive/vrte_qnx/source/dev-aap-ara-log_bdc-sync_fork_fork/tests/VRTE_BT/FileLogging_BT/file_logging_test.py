#!/usr/bin/env python3
# =============================================================================================
# C O P Y R I G H T
# ---------------------------------------------------------------------------------------------
# (c) [2023-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =============================================================================================

import os
import re
import time
import globals as cfg
from dlt_daemon import DltDaemon
import heap_tracer
import testkit

SLEEP_TIME = 10


def check_update_size(test_name="", check_size_list=None):
    """
    Check the expected update size and the actual updated size.
    """
    if check_size_list is None:
        check_size_list = []

    # Background: with the help of loghook.cpp, everytime fsync happens,
    # message is written into rb-dltd.log
    with open(
        f"{cfg.test_dir}/{test_name}/rb-dltd-err.log", "r", encoding="utf-8"
    ) as log_file:
        dic_list: list = []
        # From rb-dltd-err.log, collecting all related log
        for line in log_file.readlines():
            if "DEBUG" in line:
                continue
            if re.match(r"^func=" ,line) is None:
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
        # from collected related log messages, we filter synch information: file amount and size
        for dic in dic_list:
            func_name = dic["func"]
            if func_name == "fopen":
                if ".dlt" in dic["filename"]:
                    # get number of file
                    fileno = int(dic["fileno"])
            elif func_name == "fflush":
                if fileno == int(dic["fileno"]):
                    # get sync file size
                    update_size = int(dic["updated_size"])
                    # Remove duplicates
                    if not update_size_list or update_size_list[-1] != update_size:
                        update_size_list.append(update_size)
            elif func_name in ["fwrite", "fsync"]:
                pass
            else:
                print("unexpected funcname " + func_name)

    # verify size
    result = True
    for num, check_size in enumerate(check_size_list):
        if num < len(update_size_list):
            if check_size != update_size_list[num]:
                result = False
                break
        else:
            print("[ERROR] Can't find fileLogging")
            print("[DEBUG] dic_list: ", dic_list)
            result = False
            break
    return result

class FileLoggingTest:
    """File Logging Class"""

    use_custom_dlt_conf = False

    def __init__(self, test_name, debug=False):
        self.test_name = test_name
        self.connection_details = testkit.create_connection_details()
        self.env, self.test_path, self.test_report_dir = testkit.initialize_test_environment()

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
        # cleanup for dlt-daemon pipe
        testkit.exec_cmd_on_target(self.connection_details, cmd=testkit.get_rm_ipc_cmd())

        if FileLoggingTest.use_custom_dlt_conf:
            cwd = str(testkit.get_current_src_path())
            dlt_etc_dir = "/opt/vrte/dev-aap-dlt/etc"
            testkit.copy_to_target(self.connection_details, f"{cwd}/dlt_message_filter.conf", dlt_etc_dir)

            testkit.exec_cmd_on_target(self.connection_details, "chmod 755 /opt/vrte/dev-aap-dlt/etc/*")

        # copy dlt config file to target
        self.dlt_cfg_path = testkit.copy_dltd_cfg_to_target(
            self.connection_details, test_name=self.test_name
        )

        # copy libloghook.so to target
        hook_lib = cfg.bt_bin_dir.joinpath("lib", "libloghook.so")
        testkit.copy_to_target(self.connection_details, hook_lib, self.dlt_cfg_path)

        # setup for dlt-daemon
        testkit.exec_cmd_on_target(self.connection_details, f"mkdir -p /tmp/{self.test_name}") # This is not required to be changed when changing IPC path
        testkit.exec_cmd_on_target(self.connection_details, f"rm -rf /tmp/{self.test_name}/*") # This is not required to be changed when changing IPC path

    def _start_dltd(self):
        # start dlt daemon process on the target
        self.dlt_daemon = DltDaemon(self.connection_details, cfg_file_path=self.dlt_cfg_path)
        self.dlt_daemon.dlt_daemon.process_configuration.append_to_environment_variable(
            name="LD_PRELOAD", value=f"{self.dlt_cfg_path}/libloghook.so"
        )
        self.dlt_daemon.start()
        assert self.dlt_daemon.dlt_daemon.is_running() is True

    def _setup_test_app(self):
        # copy flatcfg config files required for the test app to target
        self.app_cfg_path = testkit.copy_app_cfg_to_target(
            self.connection_details, test_name=self.test_name
        )

        # set env variables & pass args to run the test
        self.env["ECUCFG_ENV_VAR_ROOTFOLDER"] = self.app_cfg_path

    def _kill_dtld(self):
        # kill the dlt daemon process
        self.dlt_daemon.kill()
        assert self.dlt_daemon.dlt_daemon.is_running() is False

    def _get_logs(self):
        # collect the logs
        self.dltd_log_dir = str(cfg.test_dir_name) + f"/{self.test_name}"
        self.app_logs_dir = f"{self.dltd_log_dir}/app_logs"
        os.makedirs(self.app_logs_dir, exist_ok=True)
        self.dlt_daemon.get_logs(self.dltd_log_dir)
        testkit.copy_to_host(
            self.connection_details, f"/tmp/{self.test_name}", self.app_logs_dir, ".*", True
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
        2. Verifies the total synch message size with respect to usecase.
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
        for file_name in os.listdir(f"{self.app_logs_dir}"):
            print(f"file_name:{file_name}")
            if file_name.endswith(".dlt"):
                for msg in DltFileReader(f"{self.app_logs_dir}/{file_name}"):
                    self.file_msgs.append(str(msg))

        if self.debug:
            print("File Log Messages: ", self.file_msgs)

    def wait_for_dlt_daemon(self):
        # flag to break waiting loop
        is_daemon_ready = False

        # get path and create path
        self.dltd_log_dir = str(cfg.test_dir_name) + f"/{self.test_name}"
        self.app_logs_dir = f"{self.dltd_log_dir}/app_logs"
        os.makedirs(self.app_logs_dir, exist_ok=True)

        # wait loop
        count = 0
        while (not is_daemon_ready and count < 10):
            count = count + 1
            self.dlt_daemon.get_logs(self.dltd_log_dir)
            path = self.dltd_log_dir + "/rb-dltd.log"
            with open(path, "r", encoding="utf-8") as file:
                content = file.read()
                if "~Switched to send direct state." in content: # This means dlt daemon is ready
                    print('... dlt daemon is ready ... ')
                    is_daemon_ready = True
                else:
                    print('...waiting for dlt daemon to start ...')
                    time.sleep(SLEEP_TIME)
        if (count >= 10):
            print('ERROR: ... Wait too long, return ... ')


    def execute_test(self, my_dlt_reader):
        """
        Function to execute the test program.
        """

        # start dlt-daemon
        self._start_dltd()

        my_dlt_reader.connect()

        # wait dlt-daemon startup
        self.wait_for_dlt_daemon()

        ht_state = heap_tracer.start(self.test_name, self.connection_details, self.test_path, self.test_report_dir)
        self.env.update(heap_tracer.get_env(ht_state))


        self.exit_status, self.stdout, self.stderr = testkit.run_tests_app(
            name=self.test_name, path=self.test_path, args=[], env=self.env, connection_details=self.connection_details
        )

        assert self.exit_status == 0

        time.sleep(SLEEP_TIME)
        my_dlt_reader.shutdown()

        # kill dlt-daemon
        self._kill_dtld()

        # get app logs from target
        self._get_logs()

        self.env.update(heap_tracer.finish(ht_state))

