# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

from com.vrte_app import *
import concurrent.futures
import time


class SomeIpGateway(VrteApp):
    """someip_domain_gateway daemon app."""

    def __init__(self, path="/opt/vrte/bin/someip_domain_gateway"):
        super().__init__("someip_gw", path)
        self._state_on_run = AppState.STARTING
        # self.registerStdoutCallback(self._checkRunning)
        self.executor = concurrent.futures.ThreadPoolExecutor()

    def run(self, run_func, print_output, log_file):
        """Run function override to set app to 'running' after a certain time."""
        self.executor.submit(self._delay_and_set_running, 3)
        super().run(run_func, print_output, log_file)

    def _delay_and_set_running(self, delay):
        time.sleep(delay)
        self.state = AppState.RUNNING

    def _check_running(self, line):
        """Stdout callback to check whether someip domain gateway is successfully running."""
        # Only check if we are not running yet
        if self.state != AppState.RUNNING:
            if "Error reporting someip domain gateway" in line:
                self.state = AppState.RUNNING
