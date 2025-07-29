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

import typing
import logging
from pathlib import Path
from dlt_daemon import DltDaemon
import pytatoo
import testkit
import os
from framework import globals as cfg

class FunTest:
    """
    FunTest class
    """

    # pylint: disable=too-many-instance-attributes
    name: str
    args: typing.List
    env_variables: typing.List
    test_path: Path
    test_report_dir: Path
    app_cfg_path: Path
    dlt_cfg_path: Path
    timeout: int
    timeout_no_assertion: int
    connection_details: pytatoo.ConnectionDetails
    dlt_daemon: DltDaemon
    exit_status: int
    outlog: str
    errlog: str
    logger: logging.Logger

    def __init__(self, connection_details, env, test_path, report_dir, **kwargs):
        prop_defaults = {
            "name": "",
            "args": [""],
            "env_variables": None,
            "test_path": "",
            "test_report_dir": "",
            "app_cfg_path": "",
            "dlt_cfg_path": "",
            "timeout": 0,
            "timeout_no_assertion": 1200,
        }

        for prop, default in prop_defaults.items():
            setattr(self, prop, kwargs.get(prop, default))

        self.exit_status = -1
        self.outlog, self.errlog = "", ""

        self.connection_details = connection_details
        self.env_variables = env
        self.test_path = test_path
        self.test_reportd_dir = report_dir

        self.logger = logging.getLogger()

    def __repr__(self):
        out = []
        for key, value in self.__dict__.items():
            out.append(f"{key}: {value}")
        return "\n".join(out)

    def _run_dlt_daemon(self):
        # copy dlt config file to target
        dlt_cfg_path = testkit.copy_dltd_cfg_to_target(
            connection_details=self.connection_details, test_name=self.name
        )

        # start dlt daemon process on the target
        if not self.dlt_cfg_path:
            self.dlt_cfg_path = dlt_cfg_path

        self.dlt_daemon = DltDaemon(self.connection_details, cfg_file_path=self.dlt_cfg_path)
        self.dlt_daemon.start()
        assert self.dlt_daemon.dlt_daemon.is_running() is True

    def _kill_dlt_daemon(self):
        self.dlt_daemon.kill()
        assert self.dlt_daemon.dlt_daemon.is_running() is False

    def run(self, run_dltd: bool = False, debug: bool = False):
        if run_dltd:
            self._run_dlt_daemon()

        # set the time limit for test execution
        if self.timeout > 0:
            self.logger.info(
                "Timeout for test execution is set to %d seconds", self.timeout
            )
            testkit.mark_timeout(self.timeout)

        # copy ecu config files for app to target
        app_cfg_path = testkit.copy_app_cfg_to_target(
            connection_details=self.connection_details, test_name=self.name
        )
        # set env variables & pass args to run the test
        if not self.app_cfg_path:
            self.app_cfg_path = app_cfg_path
        self.env_variables["ECUCFG_ENV_VAR_ROOTFOLDER"] = self.app_cfg_path

        if self.test_report_dir:
            self.args.append(
                f"--gtest_output=xml:{self.test_report_dir}{self.name}_report.xml"
            )

        self.exit_status, self.outlog, self.errlog = testkit.run_tests_app(
            name=self.name,
            path=self.test_path,
            args=self.args,
            env=self.env_variables,
            timeout=self.timeout_no_assertion,
            connection_details=self.connection_details
        )

        if run_dltd:
            self._kill_dlt_daemon()
            if debug:
                dltd_log_dir = str(cfg.test_dir_name) + f"/{self.name}"
                if not os.path.exists(dltd_log_dir):
                    os.mkdir(dltd_log_dir)
                self.dlt_daemon.get_logs(dltd_log_dir)

                print("rb-dltd.log:")
                with open(f"{dltd_log_dir}/rb-dltd.log", 'r') as file:
                    for line in file:
                        print(line)

                print("rb-dltd-err.log:")
                with open(f"{dltd_log_dir}/rb-dltd-err.log", 'r') as file:
                    for line in file:
                        print(line)

        if debug:
            self.logger.info(repr(self))
