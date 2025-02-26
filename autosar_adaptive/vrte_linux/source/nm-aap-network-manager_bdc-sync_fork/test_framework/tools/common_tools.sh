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
# common_tools.sh
# ----------------------------------------------------------
# Script that holds functions which can be used by multiple other scripts (needs to be sourced)
#
#####################################################################################################################

#####################################################################################################################
# COMMONTOOLS_create_test_array()
# ----------------------------------------------------------
# Creates the arrarys for testing and generating of files
# 
# Output:
# If an error occurs, a value != 0 is returned
#####################################################################################################################
COMMONTOOLS_create_test_array()
{
    # Return-value of function - initialise with value != 0
    local found_test=0

    export BUILD_CMAKE_ADDITIONAL="-DTESTING=ON"

    # Set test_name_filter and test_type_filter variables if they have not already been set
    if [ -z $test_name_filter ]; then 
        test_name_filter="$test_name_filter_init_val"
    fi
    if [ -z $test_type_filter ]; then 
        test_type_filter="$test_name_filter_init_val"
    fi

    # Sanity check: if both test name and test type were passed, give out an error message
    if [ "$test_name_filter" != "$test_name_filter_init_val" ] && [ "$test_type_filter" != "$test_name_filter_init_val" ]; then
        COMMONTOOLS_error_exit "Specified certain test TYPE AND NAME! Please only choose one"
    fi

    TestframeworkCFG_PRJ_setup_Test_folders

    # Check if the test_type_folder_array has been set
    COMMONTOOLS_check_if_variable_set "test_type_folder_array"

    local cur_array_index=0
    
    # Go through all test-type folders
    for test_type_folder in ${test_type_folder_array[@]}; do   
        # Check if a test was specified by the user
        if [ "$test_name_filter" == "$test_name_filter_init_val" ]; then
            # Was NO certain type of test specified OR is the type of test that was specified the current folder?
            if [ "$test_type_filter" == "$test_name_filter_init_val" ] || [ "$test_type_filter" == "$test_type_folder" ]; then 
                # No specific test selected, build every test
                for d in $test_installation_folder/$test_type_folder/*/ ; do
                    local test_name=$(basename $d)
                    if [[ $test_name != *"*"* ]]; then
                        test_array+=($test_name)
                    fi 
                done
                found_test=1
            fi
        else
            # check if the user-specified test is in this test-type
            if [ -d "$test_installation_folder/$test_type_folder/$test_name_filter" ]; then
                test_array+=($test_name_filter)         
                found_test=1
                break;
            fi
        fi
        ((cur_array_index++))
    done

    if [ $found_test -ne 1 ]; then
        # Give out error message and exit if no test name or type as specified was found
        if [ "$test_type_filter" != "$test_name_filter_init_val" ]; then 
            COMMONTOOLS_error_exit "Test type named \"$test_type_filter\" does not exist!"
        else 
            COMMONTOOLS_error_exit "Test named \"$test_name_filter\" does not exist!"
        fi
    fi
}

#####################################################################################################################
# COMMONTOOLS_check_if_variable_set()
# ----------------------------------------------------------
# Copies files from one location to another according to a configuration
#
# Arguments:
# 1. The variable which needs to be checked
#####################################################################################################################
COMMONTOOLS_check_if_variable_set()
{
    local var_array=("$@")
    for sel_var in ${var_array[@]}; do
        if [ -z ${!sel_var} ]; then 
            COMMONTOOLS_error_exit "$sel_var not set in the configuration file!"
        fi
    done 
}

#####################################################################################################################
# COMMONTOOLS_scan_cfg_file()
# ----------------------------------------------------------
# Scans a configuration file
#
# Arguments:
# 1. The type of config file
#       "startup" --> configuration for the apps which need to be started before any test application (e.g. RouDi)
# 2. The destination folder
#####################################################################################################################
COMMONTOOLS_scan_cfg_file()
{
    # Store the function arguments in local variables
    local cp_dest_Folder=$2
    if [ "$1" == "startup_cfg" ]; then 
        # Get the configuration for predeployment
        TestframeworkCFG_GEN_startup_config_keywords
        cfg_file=$startup_cfg_file
    else 
        # Get the configuration for predeployment
        TestframeworkCFG_PRJ_predeploy_cfg
        cfg_file=$predeploy_cfg_file
    fi 

    # Check if configuration exists, if not then exit with error message
    if [ ! -f "$cfg_file" ]; then
        COMMONTOOLS_error_return "No configuration for files to be deployed"
    fi

    # Go through config file and check where the start is
    local line_number=0
    local start_line=0
    while IFS= read -r line; do
        ((line_number++))
        if [ "$line" == "###### START ######" ]; then
            # Store the line number in which the configuration begins
            start_line=$line_number
            line_number=0
            break
        fi
    done < $cfg_file

    # If the beginning of the configuration was not found exit with an error message
    if [ $start_line -eq 0 ]; then
        COMMONTOOLS_error_exit "Configuration file invalid!"
    fi

    # Call the internal functions for further processing
    if [ "$1" == "startup_cfg" ]; then 
        # Get the configuration for predeployment
        startup_script_preperation $start_line
    else 
        # Get the configuration for predeployment
        deploy_files_preperation $start_line $cp_dest_Folder
    fi 
}

#####################################################################################################################
# COMMONTOOLS_kill_processes()
# ----------------------------------------------------------
# Stops all VMs and exits with an error message
#
# Arguments:
# 1     Remote IP-address
# 2     The current machine that is used
# 3     Array containing the processes that shall be killed
#####################################################################################################################
COMMONTOOLS_kill_processes()
{    
    local l_ip=$1
    local machine=$2
    # Get the third argument --> the array with processes that shall be killed
    shift 2
    local slayn_processes_array=("$@")

    echo "Killing processes and checking that they have ended ... "

    for cur_process in ${slayn_processes_array[@]}; do 
        local check_process_result=" "
        echo "Killing $cur_process on $l_ip ... "
        ssh $remote_user@$l_ip -p $remote_port "slay -s SIGKILL $cur_process"
        while [ "$check_process_result" != "" ]; do
            echo "Waiting for $cur_process to end ... "
            check_process_result=$(ssh $remote_user@$l_ip -p $remote_port "$realhw_proc_boot_path/pidin -p $cur_process | ${realhw_grep_path_array[$machine]}/grep $cur_process")
            if [ "$check_process_result" != "" ]; then
                echo -n "."
            fi
            sleep 1s
        done
    done
}

#####################################################################################################################
# COMMONTOOLS_warning()
# ----------------------------------------------------------
# Displays a warning message in a uniform format 
#
# Arguments:
# 1. The warning message to be displayed
#####################################################################################################################
COMMONTOOLS_warning()
{
    warn_msg "$1"
}

#####################################################################################################################
# COMMONTOOLS_error_exit()
# ----------------------------------------------------------
# Displays an error message in a uniform format and exits the script
#
# Arguments:
# 1. The error message to be displayed
#####################################################################################################################
COMMONTOOLS_error_exit()
{
    error_msg "$1"
    exit 1
}

#####################################################################################################################
# COMMONTOOLS_error_return()
# ----------------------------------------------------------
# Displays an error message in a uniform format and returns a value != 0
#
# Arguments:
# 1. The error message to be displayed
#####################################################################################################################
COMMONTOOLS_error_return()
{
    error_msg "$1"
    return 255
}

#####################################################################################################################
# COMMONTOOLS_search_and_set_hw()
# ----------------------------------------------------------
# Checks if given hardware is supported
#
# Arguments:
# 1. The hardware name
#####################################################################################################################
COMMONTOOLS_search_and_set_hw()
{
    get_index $1 "${supported_hw[@]}"
    if [ $? -ne 255 ]; then
        target_hw=$1

        # Pre-set target-type to virtual machine
        target_type=$target_type_VM

        # Check if a real target hardware is used
        case $target_hw in        
            $xavier_hw_string)        
                # Setup necessary variables here
                target_type=$target_type_HW
                ;;
                
            $vcup_hw_string)
                # Setup necessary variables here
                target_type=$target_type_HW
                ;;            
        esac  

        # return success
        return 0
    fi

    # error not supported hw
    return 1
}

#####################################################################################################################
# COMMONTOOLS_search_and_set_loglevel()
# ----------------------------------------------------------
# Checks if given loglevel is supported
#
# Arguments:
# 1. The lov level
#####################################################################################################################
COMMONTOOLS_search_and_set_loglevel()
{
    # set LOG_LEVEL
    export LOG_LEVEL=$1
    if [ $LOG_LEVEL = "fatal" ]; then
        # return success
        return 0
    elif [ $LOG_LEVEL = "error" ]; then
        # return success
        return 0
    elif [ $LOG_LEVEL = "warn" ]; then
        # return success
        return 0
    elif [ $LOG_LEVEL = "info" ]; then
        # return success
        return 0
    elif [ $LOG_LEVEL = "debug" ]; then
        # return success
        return 0
    elif [ $LOG_LEVEL = "verbose" ]; then
        # return success
        return 0
    else
        # error not supported loglevel
        return 1
    fi
}


#####################################################################################################################
# COMMONTOOLS_check_if_tool_installed()
# ----------------------------------------------------------
# Checks if a given tool is installed and installs it for the user if necessary
#
# Arguments:
# 1. The name of the requested tool
#####################################################################################################################
COMMONTOOLS_check_if_tool_installed()
{
    # Is the tool not installed?
    if ! type "$1" &> /dev/null; then
        # Give out error message
        error_msg "$1 needs to be installed to continue. Installing..."
        # Check which tool needs installing
        case $1 in
            "brctl")
                sudo apt-get install bridge-utils
                ;;
            "dos2unix")
                sudo apt-get install dos2unix
                ;;
            "expect")
                sudo apt-get install expect
                ;;
            "ssh-askpass")
                sudo apt-get install ssh-askpass-gnome ssh-askpass
                ;;
            "sshpass")
                sudo apt-get install sshpass
                ;;
            "tmux")
                sudo apt-get install tmux
                ;;
            "tunctl")
                sudo apt-get install uml-utilities
                ;;
            "qemu-system-x86_64")
                sudo apt-get update 
                sudo apt-get install qemu-kvm
                ;;
            "wmctrl")
                sudo apt-get install wmctrl
                ;;
            "xmllint")
                sudo apt-get install libxml2-utils
                ;;
            "xterm")
                sudo apt-get install xterm
                ;;
            *)
                # Tool name is unknown, give out error message
                COMMONTOOLS_error_exit "REQUESTED TOOL UNKNOWN!"
                ;;
        esac    
    fi
}

#####################################################################################################################
# INTERNAL FUNCTIONS (these should not be called from outside this script)
#####################################################################################################################


#####################################################################################################################
# deploy_files_preperation()
# ----------------------------------------------------------
# Copies files from one location to another according to a configuration
#
# Arguments:
# 1. The start line of the configuration
# 2. The destination folder
#####################################################################################################################
deploy_files_preperation()
{
    # Store the function arguments in local variables
    local start_line=$1
    local cp_dest_Folder=$2

    # remove old folder, and recreate
    rm -rf $cp_dest_Folder

    local line_number=0;
    # Go through the config file again and parse the configuration parameters and copy the files into their destination
    while IFS= read -r line; do
        ((line_number++))
        if [ $line_number -gt $start_line ]; then
            # Alternate between the copy source and destination
            if ((($line_number-$start_line)%2 == 1)); then
                # Copy source:
                local source=$line
            else
                # Copy destination:
                # Create a folder 
                mkdir -p "$cp_dest_Folder$line"
                # Copy the files
                cp -R $source "$cp_dest_Folder$line"
                # Check that there were no errors when copying the files, if so, exit with an error message
                if [ $? -ne 0 ]; then
                    echo "ERROR copying files. Please check configuration" 1>&2
                    exit 1
                fi
            fi
        fi
    done < $cfg_file

    rm -rf $cfg_file
}

#####################################################################################################################
# startup_script_preperation()
# ----------------------------------------------------------
# Creates the startup script with necessary plattform components
#
# Arguments:
# 1. The start line of the configuration
#####################################################################################################################
startup_script_preperation()
{
    # Store the function arguments in local variables
    local start_line=$1

    local line_number=0
    local app_counter=0
    
    local startup_cfg_app=""
    local startup_srcname_cfg=""
    local startup_waitstr_cfg=""

    while IFS= read -r line; do
        ((line_number++))
        if [ $line_number -gt $start_line ]; then
            # Check if the current line is a configuration for an application
            extract_keyword $appname_cfg
            if [ $? -eq 0 ]; then 
                if [ "$startup_cfg_app" != "" ]; then 
                    # We have scanned a new application, print out everything from the previously scanned app
                    create_test_setup_block 
                fi
                # Reset all values
                startup_srcname_cfg=""
                unset startup_cfg_args
                unset startup_cfg_envvar
                startup_waitstr_cfg=""
                # Assign the new application name
                startup_cfg_app=$key_value

                # dSomeip json files of gw/sd : fs_id should be sequential by cmake install environment of each tests
                local fs_id=$(($cur_machine_cnt+1))
                local dsomeip_json_folder="$test_folder/$machine_names$fs_id/config/"
                if [ "$startup_cfg_app" == "arapipcd" ]; then
                    # Set path to ecucfg files
                    startup_cfg_envvar+="ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/etc/config/ar-21-11 "
                    # some int tests do not have a some ip config at all - this can be seen if no json files as below
                    # are present. If there is no some ip config, the dsomeip config variable is not set, this results
                    # in dsomeip not being started at all and a facade implementation is used instead that does
                    # nothing if the code somehow calls someip functionality.
                    #local dsomeip_json_name=$(find $dsomeip_json_folder -name "*.json" -type f -printf '%f\n' 2> /dev/null)
                    #if [ "$dsomeip_json_name" != "" ]; then
                    #    startup_cfg_envvar+="DSOMEIP_CONFIGURATION=$vm_share_remote_testapps_vsomeip_cfg/$dsomeip_json_name"
                    #fi
                    startup_cfg_envvar+=" PROCESSIDENTIFIER=$startup_cfg_app"
                elif [ "$startup_cfg_app" == "rb-nm" ]; then
                    # Set path to ecucfg files
                    startup_cfg_envvar+="ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/etc/config/ar-21-11 "
                    local nm_json_name=$(find $dsomeip_json_folder -name "nm_config.json" -type f -printf '%f\n' 2> /dev/null)
                    if [ "$nm_json_name" == "" ]; then
                        local no_nm_json_name=$(find $dsomeip_json_folder -name "no_nm_config.json" -type f -printf '%f\n' 2> /dev/null)
                        if [ "$no_nm_json_name" == "no_nm_config.json" ]; then
                            startup_cfg_envvar+="NM_CONFIGURATION=$vm_share_remote_testapps_vsomeip_cfg/nm_config.json"
                        fi
                    elif [ "$nm_json_name" != "" ]; then
                        startup_cfg_envvar+="NM_CONFIGURATION=$vm_share_remote_testapps_vsomeip_cfg/$nm_json_name"
                    fi
                    startup_cfg_envvar+=" PROCESSIDENTIFIER=rb_nm "
                    #startup_cfg_envvar+=" PROCESSIDENTIFIER=$startup_cfg_app"
                fi

                if [[ "${key_value}" =~ .*"someip_domain_gateway".* ]]; then
                    if [ "$someip_gw_name" != "" ]; then
                        startup_cfg_app=$someip_gw_name
                    else 
                        someip_gw_name=$key_value
                    fi
                fi
            fi
            # Check if the current line is a configuration for an argument
            extract_keyword $srcname_cfg
            if [ $? -eq 0 ]; then 
                startup_srcname_cfg=$key_value
            fi
            # Check if the current line is a configuration for an argument
            extract_keyword $args_cfg
            if [ $? -eq 0 ]; then 
                startup_cfg_args+=($key_value)
            fi
            # Check if the current line is a configuration for an environment variable
            extract_keyword $envvar_cfg
            if [ $? -eq 0 ]; then 
                startup_cfg_envvar+=($key_value)
            fi
            # Check if the current line is a configuration for the waitstring
            extract_keyword $waitstr_cfg "with_quotes"
            if [ $? -eq 0 ]; then 
                startup_waitstr_cfg=$key_value
            fi
        fi
    done < $cfg_file

    # Print out everything from the last scanned app
    create_test_setup_block  

    rm -rf $cfg_file
}

create_test_setup_block()
{
    # Check that a wait-string was configured
    if [ "$startup_waitstr_cfg" == "" ]; then 
        COMMONTOOLS_error_exit "NO WAIT-STRING CONFIGURED FOR $startup_cfg_app!"
    fi

    # Set up the log file for the application
    log_file=$current_target_logs_folder/$startup_cfg_app".log"

    # Add the current application settings to the test_setup.sh file
    create_test_setup_block_sub >> $testapps_folder/$target_test_execution_script  
}

create_test_setup_block_sub()
{
    echo "###########################################
# ${startup_cfg_app^^} :
###########################################"

    for envvar in ${startup_cfg_envvar[@]}; do 
        echo "# Set environment variable
send \"export $envvar \r\""
    done 
    echo "# Remove log file
# Start $startup_cfg_app and pipe output to logfile
send \"$startup_cfg_app ${startup_cfg_args[@]} > $log_file 2>&1 & \r\"

# Wait for $startup_cfg_app to start
puts \"$echo_str Waiting for $startup_cfg_app to start\"
"
    # Judge string if the loglevel is more detail than "warn" in someip_domain_gateway.
# TODO:
# When the arapipcd side log can be output, remove the comment out below together with the correction of startup_cfg_file.
#    if [ $startup_cfg_app = "RouDi" ] || [ $LOG_LEVEL = "verbose" ] || [ $LOG_LEVEL = "debug" ]; then
#        echo "# Loop variable set to true (will be set to false once expect string was printed)
#set testvar true
#while { false != \$testvar } {
#    puts \"WAITING\"
#    sleep 4
#    send \"grep \\\"${startup_waitstr_cfg::-1}\\\" $log_file \r\" 
#    expect_background {
#        \"$startup_waitstr_cfg\" { set testvar false }
#    }
#}
#puts \"$echo_str Started $startup_cfg_app successfully\""
#    else
	    echo "sleep 4
# Not checking that string was printed"
#    fi
 
    echo "sleep 1"
}

extract_keyword()
{
    local keyword=$1
    key_value=""
    # Get the length of the keyword
    local keyword_length=${#keyword}
    ((keyword_length++))
    if [[ ${line:0:$keyword_length} == "$keyword=" ]]; then 
        # Extract only the value of the keyword
        key_value=$(echo $line | cut -c $((keyword_length+1))-)
        if [ "$2" != "with_quotes" ]; then 
            # Remove any double quotes from the keyword (if wanted)
            key_value=$(echo "$key_value" | cut -d'"' -f 2)
        fi
        return 0
    fi

    return 1
}

#####################################################################################################################
# get_index()
# ----------------------------------------------------------
# Checks the index of a given name in an array
#
# Arguments:
# 1. The name
# 2. The array
#####################################################################################################################
get_index()
{
    local search_string=$1
    shift
    local get_index_local_array=("$@")
    for i in ${!get_index_local_array[@]}
    do
        [[ "${get_index_local_array[$i]}" = "$search_string" ]] && return $i
    done
    return 255
}

#####################################################################################################################
# error_msg()
# ----------------------------------------------------------
# Displays an error message in a uniform format without exiting or returning
#
# Arguments:
# 1. The error message to be displayed
#####################################################################################################################
error_msg()
{
    if [ "$1" != "" ]; then
        echo "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" 1>&2
        echo " ERROR: $1" 1>&2
        echo "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" 1>&2
    fi
}

#####################################################################################################################
# warn_msg()
# ----------------------------------------------------------
# Displays an warning message in a uniform format without exiting or returning
#
# Arguments:
# 1. The warning message to be displayed
#####################################################################################################################
warn_msg()
{
    if [ "$1" != "" ]; then
        echo "######################################################################################################################" 1>&2
        echo " WARNING: $1" 1>&2
        echo "######################################################################################################################" 1>&2
    fi
}

#####################################################################################################################
