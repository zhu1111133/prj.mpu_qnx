########################################################################################################################
#
# \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################

"""
Helper class to ascertain that application/process has started successfully
"""
import lib.dia_rb_dm_logfile as rb_dm_logfile
import time


class StartupWatcher:

    app_name = ''
    search_string = ''
    log_file_name = ''

    def __init__(self, f_netConfig, f_app_name, f_search_string, f_log_file_name):
        self.netConfig = f_netConfig
        self.app_name = f_app_name
        self.search_string = f_search_string
        self.log_file_name = f_log_file_name

    def waitForStartupMsg(self):
        app_log = rb_dm_logfile.RbDmLogFile(self.log_file_name)
        wait_duration  = 0
        start_time = time.time()
        string_found = False
        while not string_found:
            string_found = (app_log.determine_num_of_occurrences_in_file(self.netConfig, self.search_string) != 0)
            if string_found:
                print ( "{:s} started successfully after {:f} seconds".format(self.app_name, (time.time() - start_time)))
                return True
            else:
                time.sleep(5)
                wait_duration = wait_duration + 5
            if wait_duration > 120:
                print ( "{:s} failed to start. Aborting.".format(self.app_name))
                return False

# This function is defined for polling rb_dm logs as this is required at multiple places
def waitForRbDmStartupMsg(f_netConfig):
    """
    This log is printed in ApplicationStateManagementAdapterVRTE::onRunningStateEntered( ), signalling that rb-dm has finished the startup phase.
    Since rb_dm is not started by ExM in the CT/BT setup, this ERROR log is always printed.
    """
    return StartupWatcher(f_netConfig, "rb_dm", "Could not report DM State as Running to ExM", 'rb_dm2.log').waitForStartupMsg()

def waitForValidationTestAppStartupMsg(f_netConfig):
    return StartupWatcher(f_netConfig, "RbdiagServiceValidationTestApp", "rbdiag_service_validation_test_app::main Could not report CombinationApplication as Running to ExM", 'RbdiagServiceValidationTestApp.log').waitForStartupMsg()

def waitForUdsServiceTestAppStartupMsg(f_netConfig):
    return StartupWatcher(f_netConfig, "RbdiagUdsservicesTestApp", "Could not report CombinationApplication as Running to ExM", 'RbdiagUdsservicesTestApp.log').waitForStartupMsg()

def waitForUcmTestAppStartupMsg(f_netConfig):
    return StartupWatcher(f_netConfig, "RbdiagUdsservicesTestApp_UCM", "Could not report CombinationApplication as Running to ExM", 'RbdiagUdsservicesTestApp_UCM.log').waitForStartupMsg()

def waitForExternalSessionTestAppStartupMsg(f_netConfig):
    return StartupWatcher(f_netConfig, "TesterPresentEventTestApp", "Could not report TesterPresentEventTestApp as Running to ExM", 'TesterPresentEventTestApp.log').waitForStartupMsg()

def waitForDemEventInfoTestAppStartupMsg(f_netConfig):
    return StartupWatcher(f_netConfig, "RbdiagEventmanagementTestApp_EventInfo", "Could not report RbdiagEventmanagementTestApp as Running to ExM", 'RbdiagEventmanagementTestApp_EventInfo.log').waitForStartupMsg()

def waitForDemConditionsTestAppStartupMsg(f_netConfig):
    return StartupWatcher(f_netConfig, "RbdiagEventmanagementTestApp_Conditions", "Could not report RbdiagEventmanagementTestApp as Running to ExM", 'RbdiagEventmanagementTestApp_Conditions.log').waitForStartupMsg()

# This function is defined for polling log file of RbdiagEventmanagementTestApp
def waitForDemTestAppStartupMsg(f_netConfig):
    return StartupWatcher(f_netConfig, "RbdiagEventmanagementTestApp", "Could not report RbdiagEventmanagementTestApp as Running to ExM", 'RbdiagEventmanagementTestApp.log').waitForStartupMsg()

# Wait for startup of sw binaries under test (rb_dm, test apps)
# We wait for rb_dm and RbdiagEventmanagementTestApp to be ready. RbdiagEventmanagementTestApp is the last app to be started in startup sequence.
def waitForStartupOfSwBinUnderTest(f_netConfig):
    startup_functions = [waitForRbDmStartupMsg, waitForValidationTestAppStartupMsg,  waitForUdsServiceTestAppStartupMsg, waitForUcmTestAppStartupMsg, waitForDemEventInfoTestAppStartupMsg, waitForDemTestAppStartupMsg,waitForExternalSessionTestAppStartupMsg, waitForDemConditionsTestAppStartupMsg]

    for f in startup_functions:
        result = f(f_netConfig)
        if not result:
            return False
    return True