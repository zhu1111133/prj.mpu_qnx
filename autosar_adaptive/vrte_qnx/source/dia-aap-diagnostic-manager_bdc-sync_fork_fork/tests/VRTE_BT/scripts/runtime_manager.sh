#!/bin/sh

# @copyright 2024 ETAS GmbH. All rights reserved.

# **********************************************************************************************************************
# *
# *  \brief This script uses the functions of runtime_utilities.sh to handle application and daemon restarts
# *         and simulate powerloss via system signals.
# *         Supported list of command line arguments to control target and restart behavior is defined
# *         at the bottom of this script.
# *
# *         Usage:
# *             sh runtime_manager.sh [options]
# *         Options:
# *             -f, --force
# *                             Force restart via SIGKILL system signal
# *                             Must be first parameter to take effect!
# *             -a, --all
# *                             Restart daemon and all test applications
# *             -d, --daemon
# *                             Restart daemon only
# *             -e, --eventmanagementTestApp
# *                             Restart EventManagementTestApps
# *             -s, --serviceValidationTestApp
# *                             Restart ServiceValidationTestApp
# *             -su, --stopUdsServicesTestApp
# *                             Stop RbdiagUdsServicesTestApps
# *             -t, --startupTest
# *                             Run startup procedure to initialize all communication, daemon and test applications for boot
# *             -u, --udsservicesTestApp
# *                             Restart UDSServicesTestApps
# *             -x SIZE, --startupSafeExecution SIZE
# *                             Run DM start in safe execution context with SIZE KB of stack are exclusively reserved
# *
# *         Remarks:
# *         - Kill functions are only available as needed by system test suites
# *         - Used platform specific callouts defined in helper functions section below
# *         - Startup sequence executed in startup_test() and startup_safe_execution() were taken over from previously used
# *           startup_test.sh and startup_safe_execution.sh scripts which are replaced with this one
# *
# **********************************************************************************************************************

# include utilities file
. /opt/vrte/etc/runtime_utilities.sh

########################################################################################################################
########################################### MAIN SCRIPT STARTS HERE ####################################################
########################################################################################################################

while [ $# -gt 0 ]; do
  case "$1" in
    -f | --force)
        # -f flag must be placed as first argument in order to get active for all following options
        echo "Adding forced kill flag"
        KILL_OPTS="${KILL_OPTS} -s SIGKILL"
        shift
        ;;
    -a | --all)
        kill_daemon
        kill_udsServicesTestApps
        kill_eventManagementTestApps
        kill_serviceValidationTestApp
        start_udsServicesTestApps
        start_eventManagementTestApps
        start_serviceValidationTestApp
        start_daemon
        shift
        ;;
    -d | --daemon)
        kill_daemon
        start_daemon
        shift
        ;;
    -u | --udsservicesTestApp)
        kill_udsServicesTestApps
        start_udsServicesTestApps
        shift
        ;;
    -e | --eventmanagementTestApp)
        kill_eventManagementTestApps
        start_eventManagementTestApps
        shift
        ;;
    -s | --serviceValidationTestApp)
        kill_serviceValidationTestApp
        start_serviceValidationTestApp
        shift
        ;;
    -su | --stopUdsServicesTestApp)
        kill_udsServicesTestApps
        shift
        ;;
    -t | --startupTest)
        startup_test
        shift
        ;;
    -x | --startupSafeExecution)
        startup_safe_execution $2
        shift
        shift
        ;;
    *)
        echo "### invalid option: $1"
        shift
        break
        ;;
  esac
done
