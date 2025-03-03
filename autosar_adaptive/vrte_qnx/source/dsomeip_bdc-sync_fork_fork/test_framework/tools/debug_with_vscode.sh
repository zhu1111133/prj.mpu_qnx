#!/bin/bash

#********************************************************************************************************************
#*                                                                                                                  *
#* COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.                                                *
#* The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
#* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
#* All rights reserved in the event of the grant of a patent, utility model or design.                              *
#*                                                                                                                  *
#********************************************************************************************************************

#####################################################################################################################
# debug_with_vscode.sh
# ----------------------------------------------------------
# Prepares VSCode for debugging a certain target
#
#####################################################################################################################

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

    # setup where install folders are
    TestframeworkCFG_GEN_setup_BuildAndInstall_folders

    vscode_launch_folder="$root_folder/.vscode"
    vscode_launch_file="$vscode_launch_folder/launch.json"
}

#####################################################################################################################
# check_parameters()
# ----------------------------------------------------------
# Makes sure that the selected parameters by the user are correct
#####################################################################################################################
check_parameters()
{
    # Check that launch.json file exists
    if ! [ -d $vscode_launch_folder ]; then
        COMMONTOOLS_error_exit "\".vscode\" folder does not exist! Are you using VSCODE?"
    fi

    # Check that launch.json file exists
    if ! [ -f $vscode_launch_file ]; then
        cp -R $launch_json_debug_filename $vscode_launch_file
    fi

    # Check that a test name was specified
    if [ "$test_name_filter" == "" ]; then
        COMMONTOOLS_error_exit "No test name specified!"
    fi

    # Use the COMMONTOOLS_create_test_array function to check if the test has been built
    COMMONTOOLS_create_test_array

    COMMONTOOLS_warning "THIS WILL REPLACE YOUR CURRENT \".vscode/launch.json\" FILE!"
}

#####################################################################################################################
# prepare_json()
# ----------------------------------------------------------
# Prepares the launch.json file in vscode
#####################################################################################################################
prepare_json()
{
    . $root_folder/init_tools.sh > /dev/null
    general_file_location=$test_installation_folder/$test_type_folder/$test_name_filter"/bin/"
    # Find the binary location
    binary_location=$(find $general_file_location -name "*$main_test_exename*$test_type_folder" -type f)
    if [ "$binary_location" == "" ]; then
        COMMONTOOLS_error_exit "No test binary found! Binary filename should include \"$main_test_exename\" and \"$test_type_folder\""
    fi

    # Algorithm to find the location in the binary name:
    find_binary_machine_IP
    # Extract the binary name
    binary_name=${binary_location##*/}
    binary_folder=${binary_location%/*}
    binary_target_location="/root/$binary_name"  

    # Prepare the json values:
    program_value="./$binary_name"
    cwd_value="$binary_folder"
    miDebuggerPath_value="$QNX_HOST/usr/bin/ntox86_64-gdb"
    miDebuggerServerAddress_value="$binary_machine_IP:8000"
    connection_value="target qnx $miDebuggerServerAddress_value"
    file_location_value="file $binary_location"
    upload_value="upload $binary_location $binary_target_location"
}

#####################################################################################################################
# create_json()
# ----------------------------------------------------------
# Creates the launch.json file in vscode
#####################################################################################################################
create_json()
{
    cat > $vscode_launch_file << EOF
{
    // Use IntelliSense to learn about possible attributes.
    // Hover to view descriptions of existing attributes.
    // For more information, visit: https://go.microsoft.com/fwlink/?linkid=830387
    "version": "0.2.0",
    "configurations": [
        {
            "name": "DEBUG QNX - COM-TESTFRAMEWORK",
            "type": "cppdbg",
            "request": "launch",
            "program": "$program_value",
            "cwd": "$cwd_value",
            "stopAtEntry": false,
            "linux": {
                "MIMode": "gdb",
                "miDebuggerPath": "$miDebuggerPath_value",
                "miDebuggerServerAddress": "$miDebuggerServerAddress_value",
                "launchCompleteCommand": "exec-run",
                "customLaunchSetupCommands": [
                    {
                        "description": "Connecting to QNX qdebug",
                        "text": "$connection_value",
                        "ignoreFailures": false
                    },
                    {
                        "description": "Loading symbol table",
                        "text": "$file_location_value",
                        "ignoreFailures": true
                    },
                    {
                        "description": "Uploading",
                        "text": "$upload_value",
                        "ignoreFailures": true
                    },
                {
                    "description": "Set breakpoint in main",
                    "text": "b main",
                    "ignoreFailures": true
                }
            ]
            },
            "logging": {
                "engineLogging": true,
                "trace": true, 
                "traceResponse": true
            },
            "targetArchitecture": "x86_64"
        }
    ]
}
EOF
}


#####################################################################################################################
# check_target()
# ----------------------------------------------------------
# Checks if the target is ready
#####################################################################################################################
check_target()
{
    local target_ready=1

    echo "

    LAUNCH.JSON FILE ADAPTED!"
    
    # Check if target has been started yet
    ping -c 2 -w 5 $binary_machine_IP 1>/dev/null 2>/dev/null
    if [ $? -ne 0 ]; then
        # If there is no reply from the target, give out a warning
        COMMONTOOLS_warning "TARGET with IP address $binary_machine_IP not yet started! Launching now ..."
        # Start the target
        $qemu_target_filename -d -i $binary_machine_ID
        # Check if target is reachable
        ping -c 2 -w 5 $binary_machine_IP 1>/dev/null 2>/dev/null
        if [ $? -ne 0 ]; then       
            # Target is not ready for debugging, give out warning 
            COMMONTOOLS_warning "TARGET with IP address $binary_machine_IP not yet started! Please launch before debugging"
            target_ready=0
        fi
    fi
    
    if [ $target_ready -ne 0 ]; then
        echo "    TARGET READY FOR DEBUGGING!"
    fi
}

#####################################################################################################################
# find_binary_machine_IP()
# ----------------------------------------------------------
# Finds out on which IP address the binary should be launched on
#####################################################################################################################
find_binary_machine_IP()
{
    # Remove front part of string
    local shortened_path_to_bin=${binary_location##$general_file_location}
    # Remove last "/"
    local shortened_path_to_bin=${shortened_path_to_bin%/*}
    # Extract the machine number
    local cur_machine_name=${shortened_path_to_bin##$machine_names}
    # Convert the string into an int value
    local binary_machine=$((cur_machine_name+0))
    # Check that everything worked
    if [ $binary_machine -eq 0 ]; then
        COMMONTOOLS_error_exit "Something went wrong with extracting the machine on which the binary shall be launched"
    fi
    # Get the ID of the machine
    binary_machine_ID=$((binary_machine-1+start_id))
    # Get the IP address of the machine
    binary_machine_IP="$ip_base.$binary_machine_ID"
}


test_name_filter=$1

setup_global_vars

check_parameters

prepare_json

create_json

check_target