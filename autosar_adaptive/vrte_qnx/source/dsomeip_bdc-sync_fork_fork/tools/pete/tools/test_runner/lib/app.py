# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

from enum import Enum
import os


class AppState(Enum):
    """Enum representing the current state of the app."""
    INIT = 0
    STARTING = 1
    RUNNING = 2
    TERMINATED = 3


class App:
    """App abstraction class for easier app handling."""
    def __init__(self, name, path, args="", gtest=""):
        # Name used for console & log output
        self.name = name
        # Path to the executable
        self.path = path
        # The arguments passed with the app execution
        self.args = args
        # Is the app a gtest
        self.gtest = gtest
        # State of the app
        self.state = AppState.INIT
        # Execution future
        self.future = None
        # Exit status, when the app is terminated
        self.exit_status = None
        # Environment, we add some common paths to PATH by default
        self.environment = {
            "PATH": "$PATH:/bin:/usr/bin:/proc/boot",
            "LD_LIBRARY_PATH": "$LD_LIBRARY_PATH"
        }
        # Working directory (default is the path of the app)
        self.working_dir = os.path.dirname(self.path)
        # Internal flag to signal an abort request for the app
        self._abort = False
        # Initial state after calling the run function
        self._state_on_run = AppState.RUNNING
        # Callback function for processing the app's stdout
        self._stdout_callback = None

    def abort(self):
        """Trigger abortion of a running app."""
        self.abort = True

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
        self.environment[key] = value

    def append_env_var(self, key, value):
        """Append a key value pair to the environment."""
        if key not in self.environment:
            self.environment[key] = value
        else:
            self.environment[key] += ":" + value

    def set_working_dir(self, working_dir):
        """Set the working directory of the app."""
        self.working_dir = working_dir

    def run(self, run_func, print_output=False, log_file=None):
        """Run the app and block until it finishes."""
        self.abort = False
        # Assemble the full command
        cmds = list()
        cmds.append("cd " + self.working_dir)
        for key in self.environment:
            cmds.append("export " + key + "=" + self.environment[key])
        # Always merge stderr into stdout, we are not interested in
        # looking at both pipes individually
        if self.gtest == "true":
            self.args += " --gtest_output=xml:/opt/logs/xml/"
        cmds.append(self.path + " " + self.args + " 2>&1")
        cmd = "; ".join(cmds)
        app_prefix = "[" + self.name + "]"
        self.state = self._state_on_run
        self.exit_status = run_func(cmd,
            print_output=print_output,
            console_prefix=app_prefix,
            log_file=log_file,
            # TODO: Not working yet
            #checkAbortCallback=self._getAbortFlag,
            check_abort_callback=None,
            stdout_callback=self._stdout_callback)
        self.state = AppState.TERMINATED
        return self.exit_status

    def start(self, thread_executor, run_func, print_output=False, log_file=None):
        """Start the app non-blocking with the given threadExecutor."""
        self.future = thread_executor.submit(
            self.run, run_func, print_output=print_output, log_file=log_file)
