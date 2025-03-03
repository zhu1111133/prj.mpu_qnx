# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

"""
Helper class to ascertain that application/process has started successfully
"""

import time
from pathlib import PurePosixPath
import lib.utils as utils

class StartupWatcher:

    app_name = ''
    search_string = ''
    log_file_name = ''

    # The log file with name f_log_file_name is expected to be in the "/tmp" folder on the target.
    def __init__(self, f_ssh_client, f_app_name, f_search_string, f_log_file_name):
        self.ssh_client = f_ssh_client
        self.app_name = f_app_name
        self.search_string = f_search_string
        self.log_file_name = f_log_file_name

    def waitForStartupMsg(self):
        log_file = PurePosixPath('/tmp') / self.log_file_name
        try:
            utils.wait_for_string(self.ssh_client, log_file, string=self.search_string, timeout=120.0, time_between_checks=0.333)
            print (f'{self.app_name} started successfully')
            time.sleep(2) # Sleep for 2 seconds to ensure that the DoIP plugin has started successfully
            return True
        except TimeoutError:
            print (f'{self.app_name} failed to start. Aborting.')
            return False

# This function is defined for polling rb_dm logs as this is required at multiple places
def waitForRbDmStartupMsg(f_ssh_client):
    """
    This log is printed in ApplicationStateManagementAdapterVRTE::onRunningStateEntered( ), signalling that rb-dm has finished the startup phase.
    Since rb_dm is not started by ExM in the CT/BT setup, this ERROR log is always printed.
    """
    return StartupWatcher(f_ssh_client, "rb_dm", "Could not report DM State as Running to ExM", 'rb_dm2.log').waitForStartupMsg()

def waitForValidationTestAppStartupMsg(f_ssh_client):
    return StartupWatcher(f_ssh_client, "RbdiagServiceValidationTestApp", "rbdiag_service_validation_test_app::main Could not report CombinationApplication as Running to ExM", 'RbdiagServiceValidationTestApp.log').waitForStartupMsg()

def waitForUdsServiceTestAppStartupMsg(f_ssh_client):
    return StartupWatcher(f_ssh_client, "RbdiagUdsservicesTestApp", "Could not report CombinationApplication as Running to ExM", 'RbdiagUdsservicesTestApp.log').waitForStartupMsg()

def waitForUcmTestAppStartupMsg(f_ssh_client):
    return StartupWatcher(f_ssh_client, "RbdiagUdsservicesTestApp_UCM", "Could not report CombinationApplication as Running to ExM", 'RbdiagUdsservicesTestApp_UCM.log').waitForStartupMsg()

def waitForDemEventInfoTestAppStartupMsg(f_ssh_client):
    return StartupWatcher(f_ssh_client, "RbdiagEventmanagementTestApp_EventInfo", "Could not report RbdiagEventmanagementTestApp as Running to ExM", 'RbdiagEventmanagementTestApp_EventInfo.log').waitForStartupMsg()

def waitForDemConditionsTestAppStartupMsg(f_ssh_client):
    return StartupWatcher(f_ssh_client, "RbdiagEventmanagementTestApp_Conditions", "Could not report RbdiagEventmanagementTestApp as Running to ExM", 'RbdiagEventmanagementTestApp_Conditions.log').waitForStartupMsg()

# This function is defined for polling log file of RbdiagEventmanagementTestApp
def waitForDemTestAppStartupMsg(f_ssh_client):
    return StartupWatcher(f_ssh_client, "RbdiagEventmanagementTestApp", "Could not report RbdiagEventmanagementTestApp as Running to ExM", 'RbdiagEventmanagementTestApp.log').waitForStartupMsg()

# Wait for startup of sw binaries under test (rb_dm, test apps)
# We wait for rb_dm and RbdiagEventmanagementTestApp to be ready. RbdiagEventmanagementTestApp is the last app to be started in startup sequence.
def waitForStartupOfSwBinUnderTest(f_ssh_client):
    startup_functions = [waitForRbDmStartupMsg, waitForValidationTestAppStartupMsg, waitForUdsServiceTestAppStartupMsg, waitForUcmTestAppStartupMsg, waitForDemEventInfoTestAppStartupMsg, waitForDemTestAppStartupMsg, waitForDemConditionsTestAppStartupMsg]
    for f in startup_functions:
        result = f(f_ssh_client)
        if not result:
            return False
    return True
