#!/bin/bash

#********************************************************************************************************************
#*                                                                                                                  *
#* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.                                                *
#* The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
#* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
#* All rights reserved in the event of the grant of a patent, utility model or design.                              *
#*                                                                                                                  *
#********************************************************************************************************************

#####################################################################################################################
# setup_global_vars()
# ----------------------------------------------------------
# Sets up the variables used by this script
#####################################################################################################################
setup_global_vars()
{
    # Current directory
    CUR_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" >/dev/null 2>&1 && pwd )"
    # Path to the test framework configuration file
    test_framework_cfg_dir="$CUR_DIR/../.."
    . $test_framework_cfg_dir/test_framework_cfg.sh 
    # Call the framework configuration
    TestframeworkCFG_PRJ_setup_variables

    # Load the network configuration
    TestframeworkCFG_GEN_load_network_cfg

    # log file
    temp_log_file="$CUR_DIR/_tmp_log.log"
}

#####################################################################################################################
# deploy_files_to_targets()
# ----------------------------------------------------------
# Deploys all test files
# Uses do_tests.sh (kills everything once everything is launched)
#####################################################################################################################
deploy_files_to_targets()
{
    # Launch do_tests.sh, wait for test to start, then stop the test
    $do_tests_filename -x $target_hw $test_name &> $temp_log_file &
    do_tests_pid=$!

    # Timeout for deploying files -  set to 180 seconds
    timeout_deploy=180

    echo "Preparing files for $test_name"
    while ! grep -E "$start_pf_apps_string" $temp_log_file > /dev/null
    do
        sleep 1s
        echo -n "."
        # Error handling:
        if grep -E "Test $test_name has not been built! Skipping ..." $temp_log_file > /dev/null; then 
            cancel_script "$test_name Test has not been built"
        fi
        # Timeout handling:
        ((timeout_deploy--))
        if [ $timeout_deploy -lt 1 ]; then
            cancel_script "File deployment has timed out!"
        fi
    done
    echo ""
    echo "Files for $test_name prepared"

    # Kill the processes
    kill_processes
}

#####################################################################################################################
# cancel_script()
# ----------------------------------------------------------
# Cancels everything and kills all processes
#####################################################################################################################
cancel_script()
{
    # Kill the processes
    kill_processes
    # Remove the log file
    rm -rf $temp_log_file
    # Give out error message, then quit
    COMMONTOOLS_error_exit "$1"
}

#####################################################################################################################
# kill_processes()
# ----------------------------------------------------------
# Kills the do_tests.sh related processes
#####################################################################################################################
kill_processes()
{
    kill $do_tests_pid &> /dev/null
    wait $do_tests_pid &>/dev/null
    pgrep qemu | xargs kill &> /dev/null
    pgrep -x ssh | xargs kill &> /dev/null
}

#####################################################################################################################
# calculate_machines_and_windows()
# ----------------------------------------------------------
# Checks how many machines and windows per machine are needed
#####################################################################################################################
calculate_machines_and_windows()
{

    # Get the number of machines that were started from the temporary log file
    number_machines=$(grep "$starting_machine_string" $temp_log_file  | wc -l)

    # Remove the the temporary log file
    rm -rf $temp_log_file

    # Iteration variable
    local iter=0
    # Go over all IDs
    while [ $iter -lt $number_machines ]; do
        # Current ID
        id=$((start_id + iter))
        # Get folder locations of the vm
        TestframeworkCFG_GEN_setup_QEMU
        # Remove the log files
        rm -rf $vm_share_logs_host; mkdir -p $vm_share_logs_host

        # Get the number of binaries per machine
        local number_of_binaries=$(find $vm_share_vrte_bins_host -type f ! -name "*.*" | wc -l)
        local number_of_testapps=$(find $vm_share_testapps_host -type f ! -name "*.*" | wc -l)

        total_apps+=($((number_of_binaries + number_of_testapps)))

        # Increase the iteration variable
        ((iter++))
    done 
    
    # Check which machine has more binaries --> this is the amount of windows that will be opened per machine
    max_windows=0
    for no_apps in ${total_apps[@]}; do
        if [ $max_windows -lt $no_apps ]; then
            max_windows=$no_apps
        fi
    done
}


#####################################################################################################################
# main()
#####################################################################################################################

# Setup the variables
setup_global_vars
 
# Remove options processed by the getopts from the parameters list
test_name=$1

# Deploy all the files
deploy_files_to_targets

# Check how many machines and windows are needed
calculate_machines_and_windows

# Start the machines
$qemu_start_filename -n $number_machines -w $max_windows
