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
# deploy_to_target.sh
# ----------------------------------------------------------
# Script that is used to execute the test(s)
# 
# Arguments (necessary):
# f $VAR    Testfolder name, containing the test binaries
# h         Display help message
# i $IP     The IP address of the current target
# m $VAR    VAR = The current machine (needed for arrays)
# t $HW     $HW = target hardware
# p $VAR    VAR = 1 :Purge all "unnecessary" VRTE binaries from the target (cleans up space)
#
#####################################################################################################################

#####################################################################################################################
# show_help()
# ----------------------------------------------------------
# Displays the options the user has in this script
#####################################################################################################################
show_help()
{
    echo "Deploy files to real target HW

Usage: ${0##*/} {options} {build_operation}

Necessary options are:
    -f <VAR>        VAR = Testfolder name, containing the test binaries
    -h              Display this help message and exit  
    -i <IP>         The IP address of the current target
    -m <VAR>        VAR = The current machine (needed for arrays)
    -x <HW>         HW = Target hardware. Possibilities:
                    HW = xavier (runs aarch64 binaries)
                    HW = vcup (runs aarch64 binaries)
    -p <VAR>        Purge all "unnecessary" VRTE binaries from the target (cleans up space)
                    VAR != 1 (do not purge)
                    VAR = 1 (purge)
"
    exit 0
}

#####################################################################################################################
# setup_global_vars()
# ----------------------------------------------------------
# Sets up all necessary variables and paths which are to be used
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

    # Initialise the testapps_folder
    testapps_folder=""

    # Variable to purge all "unnecessary" VRTE binaries from the target (cleans up space)
    purge_other_vrte_bins=0
}

#####################################################################################################################
# check_parameters()
# ----------------------------------------------------------
# Makes sure that the selected parameters by the user are correct
#
# Output
# If no error occurs, will return "0"
#####################################################################################################################
check_parameters()
{
    # Check if selected hardware is valid
    COMMONTOOLS_search_and_set_hw $target_hw
    if [ $? -ne 0 ]; then
        COMMONTOOLS_error_exit "Selected Hardware \"$target_hw\" is not supported!"
    fi
    
    if [ "$target_type" != "$target_type_HW" ]; then
        COMMONTOOLS_error_exit "Target type is not a real HW target!"
    fi

    # Re-initialise the folders
    TestframeworkCFG_GEN_setup_BuildAndInstall_folders  

    # Setup the parameters for the real HW
    TestframeworkCFG_GEN_setup_RealHW

    # Check testapps-folder has been passed correctly
    if [ "$testapps_folder" == "" ]; then
        COMMONTOOLS_error_exit "No test-apps folder defined for $deploy_to_target_filename"
    fi

    # Check the connection to the target
    local timeout_ping=120
    # Timeout (in seconds) for connecting to the target
    echo "Checking connection to target $ip_address (max. $timeout_ping seconds)... "

    local timeout_flag=1
    while [ $timeout_ping -ge 0 ]; do
        # Ping target-IP address
        ping -c 1 -w 1 $ip_address 1>/dev/null 2>/dev/null
        if [ $? -eq 0 ]; then
            # Ping successful, clear the timeout-flag
            timeout_flag=0
            timeout_ping=0
            echo
            echo "Target ready!"
        fi
        # Ping not successfull, continue timeout-countdown
        echo -ne "Seconds until time-out: $timeout_ping\033[0K\r"
        ((timeout_ping--))
    done

    if [ $timeout_flag -ne 0 ]; then
        # If there is no reply from the target, we need to exit 
        COMMONTOOLS_error_exit "NO REPLY FROM TARGET! CHECK NETWORK SETTINGS"
    else 
        # The target was successfully started
        echo "Target ready"
    fi
}

#####################################################################################################################
# strip_files()
# ----------------------------------------------------------
# Executes the strip tool
#
# Arguments:
# 1     The current test application folder for a given machine
#####################################################################################################################
strip_files()
{
    echo "Stripping files for machine FS$(($cur_machine_cnt+1)) ... "
    # set the FSx machine folder
    local tmp_testapps_folder=$testapps_folder"/../__tmp"
    #create a folder to store the files temporarily
    mkdir -p -m 777 $tmp_testapps_folder

    # leave only shared libraries inside testappsfolder FSx
	mv $testapps_folder/config/ $tmp_testapps_folder/
	# Move Shell scripts
	    mv -f $testapps_folder/*".sh" $tmp_testapps_folder/

	# call the strip tool
	if [ $target_hw == $vcup_hw_string ]; then
	    echo "stripping vcup files in folder $testapps_folder"
	    $strip_tool_path/$strip_tool_aarch64 --strip-all $testapps_folder/*
	elif [ "$target_hw" == $xavier_hw_string ]; then
	    echo "TODO: not implemented yet for xavier: files might not fit in hw!"
	fi

	# move the files back
	mv $tmp_testapps_folder/* $testapps_folder/
	# delete the tmp_testapps_folder folder
	rm -R $tmp_testapps_folder
}

#####################################################################################################################
# deploy_to_target_hw()
# ----------------------------------------------------------
# strips the binaries and deploys them on hardware
#####################################################################################################################
deploy_to_target_hw()
{   
    # Check if sshpass is installed
    COMMONTOOLS_check_if_tool_installed "sshpass"
    # Remove previous SSH keys
    echo "Copying SSH key ... "
    sshpass -p $remote_user_password ssh-copy-id $remote_user@$ip_address -p $remote_port

    # Check if target shall be cleaned up
    if [ $purge_other_vrte_bins -eq 1 ]; then
        # Remove other VRTE binaries from target (frees up space)
        echo "Cleaning target (removes other VRTE binaries) ..."
        local temp_vrte_folder=${realhw_remote_vrte_folder[$cur_machine_cnt]}_tmp
        # Create temporary folder
        ssh $remote_user@$ip_address -p $remote_port "mkdir -p $temp_vrte_folder"
        # Move all folders that shall be kept into a temporary folder
        for cur_folder in ${realhw_vrte_remaining_folders[@]}; do
            ssh $remote_user@$ip_address -p $remote_port "mv -f ${realhw_remote_vrte_folder[$cur_machine_cnt]}/$cur_folder $temp_vrte_folder"
        done
    
        # Remove exiting tests and create a new folder
        echo "Creating folder on target-HW ... "
        ssh $remote_user@$ip_address -p $remote_port "rm -rf ${realhw_remote_vrte_folder[$cur_machine_cnt]}" &> /dev/null
        ssh $remote_user@$ip_address -p $remote_port "mv $temp_vrte_folder/* ${realhw_remote_vrte_folder[$cur_machine_cnt]}/ && rm -rf $temp_vrte_folder && mkdir -p ${realhw_remote_logsfolder[$cur_machine_cnt]}"	
    else
        # Remove exiting tests and create a new folder
        echo "Creating folder on target-HW ... "
        ssh $remote_user@$ip_address -p $remote_port "rm -rf ${realhw_remote_appsfolder[$cur_machine_cnt]} && mkdir -p ${realhw_remote_logsfolder[$cur_machine_cnt]}"
    fi

    # Kill the plattform processes
    local plattform_processes=( "rb-exmd" "someip_domain_gateway" "RouDi" )
    COMMONTOOLS_kill_processes $ip_address $cur_machine_cnt "${plattform_processes[@]}"

    # Remove the shared memory for vsomeip
    echo "Removing (previous) shared memory for VSOMEIP ..."
    ssh $remote_user@$ip_address -p $remote_port "rm -f /dev/shmem/vsomeip"

    # Remove the "share" folder on the device to free up some space on the target
    ssh $remote_user@$ip_address -p $remote_port "rm -rf ${realhw_remote_vrte_folder[$cur_machine_cnt]}/share"

    # strips the files for all machines for this test
    strip_files $testapps_folder

    # copy the contents to the remote location
    echo "Transferring files to target-HW ... "
    scp -r -p $testapps_folder/. $remote_user@$ip_address:${realhw_remote_appsfolder[$cur_machine_cnt]}
    if [ $? -ne 0 ]; then 
        COMMONTOOLS_error_exit "Could not copy files to target!"
    fi

    # Set access rights
    echo "Setting access rights ... "
    ssh $remote_user@$ip_address -p $remote_port "find ${realhw_remote_appsfolder[$cur_machine_cnt]}/. -type f -exec chmod 777 {} \;"
}

#####################################################################################################################
# main()
#####################################################################################################################

# Setup Variables
setup_global_vars
    
# Parse the short-form arguments
while getopts "m:f:hi:p:x:" opt; do
    case $opt in
        # Testfolder name, containing the test binaries
        f)
            testapps_folder=$OPTARG
            ;;
        # Display help message for user
        h)
            show_help
            ;;
        # Testfolder name, containing the test binaries
        i)
            ip_address=$OPTARG
            ;;
        # The current machine (needed for arrays)
        m)
            cur_machine_cnt=$OPTARG
            ;;
        # Purge other VRTE binaries on the target HW
        p)
            purge_other_vrte_bins=$OPTARG
            ;;
        # Target hw
        x)
            target_hw=$OPTARG
            ;;
    esac
done

check_parameters

deploy_to_target_hw