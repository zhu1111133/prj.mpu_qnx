# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

from pete.lib.app import App, AppState
from pete.lib.app_config import AppConfig

import concurrent.futures
import time


class SomeIpGateway(App):
    """someip_domain_gateway daemon app."""

    def __init__(self, app_config: AppConfig):
        super().__init__(app_config)
        # self.registerStdoutCallback(self._checkRunning)
        self.executor = concurrent.futures.ThreadPoolExecutor()

    def start(self):
        """Start function override to set app to 'running' after a certain time."""
        self.state = AppState.STARTING
        self.executor.submit(self._delay_and_set_running, 3)

    def _delay_and_set_running(self, delay):
        """Wait delay seconds and then set the state to running."""
        # TODO: Should be asyncio & get rid of executor
        time.sleep(delay)
        self.state = AppState.RUNNING

    def _check_running(self, line):
        """
        Stdout callback to check whether someip domain gateway is successfully running.

        Currently not used, as the print output might be missing depending on log
        configuration.
        """
        # Only check if we are not running yet
        if self.state != AppState.RUNNING:
            if "Error reporting someip domain gateway" in line:
                self.state = AppState.RUNNING

    @classmethod
    def get(cls):
        app_config = AppConfig()
        app_config.name = "someip_gw"
        app_config.exe_path = "/opt/vrte/bin/someip_domain_gateway"
        someIpGateway = SomeIpGateway(app_config)
        someIpGateway.append_env_var("LD_LIBRARY_PATH", "/opt/vrte/lib")
        return someIpGateway
