# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

from com.vrte_app import *


class RouDi(VrteApp):
    """RouDi daemon app."""
    def __init__(self, path="/opt/vrte/bin/RouDi"):
        super().__init__("roudi", path)
        self._state_on_run = AppState.STARTING
        self.register_stdout_callback(self._check_running)

    def _check_running(self, line):
        """Stdout callback to check whether RouDi is successfully running."""
        # Only check if we are not running yet
        if self.state != AppState.RUNNING:
            if "is ready for clients" in line:
                self.state = AppState.RUNNING
