# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

from .app_config import AppConfig

import os
from concurrent.futures import Future
from enum import Enum


class AppState(Enum):
    """Enum representing the current state of the app."""
    INIT = 0
    STARTING = 1
    RUNNING = 2
    TERMINATED = 3


class App:
    """App abstraction class for easier app handling."""

    def __init__(self, app_config: AppConfig):
        # TODO: Doesn't really make sense to expand AppConfig here
        # Name used for console & log output
        self.name = app_config.name
        # Path to the executable
        self.path = app_config.exe_path
        # The arguments passed with the app execution
        self.args = app_config.args
        # Environment, we add some common values by default
        self.env = app_config.env
        self.append_env_var("PATH", "$PATH:/bin:/usr/bin:/proc/boot")
        self.append_env_var("LD_LIBRARY_PATH", "$LD_LIBRARY_PATH")
        # Attributes to describe the app further
        self.attributes = app_config.attributes
        # State of the app
        self.state = AppState.INIT
        # Execution future
        self.future: Future = None
        # Exit status, when the app is terminated
        self.exit_status: int = -1
        # Working directory (default is the path of the app)
        self.working_dir = os.path.dirname(self.path)
        # Initial state after calling the run function
        self._state_on_start = AppState.RUNNING
        # Callback function for processing the app's stdout
        self._stdout_callback = None

    def abort(self):
        """Trigger abortion of a running app."""
        self._abort = True

    def _get_abort_flag(self):
        """Internal function to retrieve the abort flag of the app."""
        return self._abort

    def _get_stdout_callback(self):
        """Internal function to retrieve the stdout callback function."""
        return self._stdout_callback

    def register_stdout_callback(self, cbk_function):
        """Register a callback, which is called when new stdout lines are available."""
        self._stdout_callback = cbk_function

    def set_env_var(self, key, value):
        """Set a key value pair in the environment."""
        self.env[key] = value

    def append_env_var(self, key, value):
        """Append a key value pair to the environment."""
        if key not in self.env:
            self.env[key] = value
        else:
            self.env[key] += ":" + value

    def set_working_dir(self, working_dir):
        """Set the working directory of the app."""
        self.working_dir = working_dir

    def start(self):
        """
        Function to notify the app it's started.
        
        TODO: Not really nice
        """
        self.state = AppState.RUNNING
