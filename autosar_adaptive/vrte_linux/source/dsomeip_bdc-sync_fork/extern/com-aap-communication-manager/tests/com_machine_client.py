import logging
import time
from typing import List
from signal import Signals
from pytatoo.app import App, AppState
from pytatoo.machine_client import MachineClient
from pytatoo.machine_config import MachineConfig

logger = logging.getLogger(__name__)

# global daemon_shutdown_failure
daemon_shutdown_failure: bool = False

class ComMachineClient(MachineClient):
    def __init__(self, machine_conifg: MachineConfig, print_machine_prefix: bool = True):
        super().__init__(machine_conifg, print_machine_prefix)
    
    # We need to overwirte this function in order to terminate apps if they cannot be shutdown nicely.
    def kill_apps(self, app_list: List[App], signal: Signals = Signals.SIGTERM):
        for app in app_list:
            if app.state == AppState.RUNNING:
                if app.future is None:
                    raise Exception('Call abort without corresponding start().')
                
                assert app.pid is not None
                cmd = "kill -s " + signal.name + " " + app.pid
                app.ssh_client.exec_command(cmd, get_pty=False)
                logger.info("%s: Aborting app %s", self.prefix, app.name)

                try:
                    # Wait 10 seconds for the result
                    app.exit_status = app.future.result(10)
                except:
                    # Create core dump because app did not shutdown nicely
                    logger.error("%s: Crashing app %s because it did not shut down", self.prefix, app.name)
                    cmd = "kill -s " + Signals.SIGABRT.name + " " + app.pid
                    app.ssh_client.exec_command(cmd, get_pty=False)
                    app.exit_status = -1
                    global daemon_shutdown_failure
                    daemon_shutdown_failure = True

                app.future = None
                app.state = AppState.TERMINATED
                logger.debug("%s: %s is killed.", self.prefix, app.name)
            else:
                logger.debug("%s: Trying to kill %s which is not running!", self.prefix, app.name)

def check_daemon_shutdown_failure() -> bool:
    global daemon_shutdown_failure
    failure = daemon_shutdown_failure
    daemon_shutdown_failure = False
    return failure
