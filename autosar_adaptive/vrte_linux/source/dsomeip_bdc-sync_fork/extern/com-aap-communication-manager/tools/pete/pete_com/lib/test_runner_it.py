# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

import time

from pete.lib.test_config import TestConfig
from pete.lib.test_runner import TestRunner
from pete.lib.i_machine_server import IMachineServer

from pete.lib.Globals import test_logger
from pete.lib import Globals


class TestRunnerIt(TestRunner):
    """Common TestRunner class for COM integration tests."""

    def __init__(self, test_config: TestConfig, machine_server: IMachineServer):
        super().__init__(test_config, machine_server)
        # Set up the typical VRTE environment for the apps
        for machine_client in self.machine_clients:
            for app in machine_client.apps:
                app.append_env_var("LD_LIBRARY_PATH", "/opt/vrte/lib")

    def _get_test_apps(self):
        # COM "historical background" stuff:
        # All apps with attribute 'gtest' are required for evaluation,
        # the others we need to kill ungracefully.
        # TODO: add gtest xml arg here, should be an interceptor later
        test_app_list = list(filter(lambda x: ("gtest" in x.attributes), self.apps))
        if not test_app_list:
            test_logger.error("At least one test needs to have \"gtest\" attribute.")
            raise ValueError("At least one test needs to have \"gtest\" attribute.")
        return test_app_list

    def _start_test(self):
        test_logger.info(self.prefix + f"Starting test: {self.test_config.name}")
        # Add ecucfg env var to enable logging
        tgtEcuCfgRootDir = Globals.environment.token_replacer.replaceInString("${tgtEcuCfgRootDir}")
        delayed_machine_client = None
        for machine_client in self.machine_clients:
            for app in machine_client.apps:
                app.set_env_var("ECUCFG_ENV_VAR_ROOTFOLDER", tgtEcuCfgRootDir)
                # COM "historical background" stuff:
                # The app named app1 needs to start later due to time dependencies
                # TODO: Can we remove this now?
                if app.name == "app1":
                    delayed_app = app
                    delayed_machine_client = machine_client
                else:
                    machine_client.start_app(app, self.executor)
                self.apps.append(app)
        if delayed_machine_client:
            time.sleep(4)
            delayed_machine_client.start_app(delayed_app, self.executor)
