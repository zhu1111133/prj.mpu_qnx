import logging
from typing import List
from signal import Signals
from pytatoo.target.app import App, AppState
from pytatoo.target.machine_client import MachineClient
from pytatoo.target.connection_details import ConnectionDetails

logger = logging.getLogger(__name__)

############################################################################
# Functionality will be integrated into pytatoo itself with story 42400.
# TODO remove this Extension as soon as available within pytatoo.
############################################################################


# global daemon_shutdown_failure
daemon_shutdown_failure: bool = False

class ComMachineClient(MachineClient):
    def __init__(self, connection_details: ConnectionDetails, print_machine_prefix: bool = True, auto_purge: bool = False):
        super().__init__(connection_details, print_machine_prefix, auto_purge)
    
    # We need to overwirte this function in order to terminate apps if they cannot be shutdown nicely.
    def kill_apps(self, app_list: List[App], signal: Signals = Signals.SIGTERM, timeout=None):
        for app in app_list:
            if app.state == AppState.RUNNING:
                if app._App__future is None:
                    raise Exception('Call abort without corresponding start().')
                
                assert app._App__pid is not None
                cmd = "kill -s " + signal.name + " " + app._App__pid
                app._App__ssh_client.exec_command(cmd, get_pty=False)
                logger.info("%s: Aborting app %s", self.prefix, app.name)

                try:
                    # Wait 10 seconds for the result
                    app._App__exit_status = app._App__future.result(10)
                except:
                    # Create core dump because app did not shutdown nicely
                    logger.error("%s: Crashing app %s because it did not shut down", self.prefix, app.name)
                    cmd = "kill -s " + Signals.SIGABRT.name + " " + app._App__pid
                    app._App__ssh_client.exec_command(cmd, get_pty=False)
                    app._App__exit_status = -1
                    global daemon_shutdown_failure
                    daemon_shutdown_failure = True

                app._App__future = None
                app._App__state = AppState.TERMINATED
                logger.debug("%s: %s is killed.", self.prefix, app.name)
            else:
                logger.debug("%s: Trying to kill %s which is not running!", self.prefix, app.name)

def check_daemon_shutdown_failure() -> bool:
    global daemon_shutdown_failure
    failure = daemon_shutdown_failure
    daemon_shutdown_failure = False
    return failure
