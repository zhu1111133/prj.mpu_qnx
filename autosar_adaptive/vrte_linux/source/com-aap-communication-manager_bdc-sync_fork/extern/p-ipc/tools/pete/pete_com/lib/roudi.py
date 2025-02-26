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


class RouDi(App):
    """RouDi daemon app."""

    def __init__(self, app_config: AppConfig):
        super().__init__(app_config)
        self.register_stdout_callback(self._check_running)

    def _check_running(self, line):
        """Stdout callback to check whether RouDi is successfully running."""
        # Only check if we are not running yet
        if self.state != AppState.RUNNING:
            if "is ready for clients" in line:
                self.state = AppState.RUNNING

    def start(self):
        self.state = AppState.STARTING

    @classmethod
    def get(cls):
        app_config = AppConfig()
        app_config.name = "roudi"
        app_config.exe_path = "/opt/vrte/bin/RouDi"
        rouDi = RouDi(app_config)
        rouDi.append_env_var("LD_LIBRARY_PATH", "/opt/vrte/lib")
        return rouDi
