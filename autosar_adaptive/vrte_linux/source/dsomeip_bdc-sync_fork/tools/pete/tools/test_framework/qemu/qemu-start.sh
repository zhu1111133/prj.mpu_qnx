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
# qemu-start.sh
# ----------------------------------------------------------
# Script that is used to start a number of virtual machines (VM). 
# Will deploy files (defined by a configuration file) to the VMs.
# 
# Stores the IP addresses of the VMs that where started in a file.
# 
# Arguments:
# d $ARG    $ARG != 0 run QEMU as deamon
#           $ARG = 0 do not run QEMU as deamon
# h         Display help message
# k $ARG    Kill VM with ID = $ARG
# n $ARG    $ARG number of VMs that shall be started
# p         Do not pre-deploy files to a VM
# v         verbose output
# w $ARG    $ARG = number of windows that shall additionally be opened of the VM
#
#####################################################################################################################

#####################################################################################################################
# show_help()
# ----------------------------------------------------------
# Displays the options the user has in this script
#####################################################################################################################
show_help()
{
    echo "Start multiple virtual machines with qemu

Options are:
    -d <VAL>        VAL != 0  --> Run qemu as deamon 
                    VAL  = 0  --> Do not run qemu as deamon 
    -h              Display this help message and exit  
    -k <ID>         Kill VM with selected ID
    -n <VAL>        VAL = number of VMs that shall be started (cannot be used with -s)
    -s <VAL>        VAL = the index of a single machine to be started (cannot be used with -n)
    -p              Do not pre-deploy files to a VM
                    By default active
    -v              Verbose output
                    By default not active
    -w <WINDOWS>    Number of windows that shall be opened of each VM 
                    By default is set to 1
"
    exit 0
}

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
            
    # Set default values for user input options:
    # Flag to NOT pre-deploy files to the VMs
    no_predeploy_check=1
    # Number of VMs that shall be started
    number_of_machines=1
    # Path to the dependencies of the project
    libFolder=""
    # Flag to print out 'verbose' --> 0
    verbose=0    
    # Surpress too much output to terminal (deactivate with 'verbose' option)
    term_output="null"   
    # Default setting if qemu should be started as deamon
    qemu_deamonised=0
    # Set the number of QEMU windows per VM to 1 
    qemu_number_of_windows=1
}

#####################################################################################################################
# check_parameters()
# ----------------------------------------------------------
# Checks that the parameters are set correctly
#####################################################################################################################
check_parameters()
{    
    # Check number of requested machines is valid
    if [ $number_of_machines -eq 0 ]; then
        # '0' number of machines is not valid
        COMMONTOOLS_error_exit "No number of machines given"
        exit 1
    elif [ $number_of_machines -gt $max_machines ]; then
        # More machines than are supported
        COMMONTOOLS_error_exit "Too many machines, maximum number is $max_machines"
    else
        # Valid number selected
        echo "" > /dev/$term_output
        echo "Starting $number_of_machines QNX images with QEMU" > /dev/$term_output
        echo "" > /dev/$term_output
    fi
    
    # Check number of requested machines is valid
    if [ $qemu_number_of_windows -eq 0 ]; then
        # '0' number of machines is not valid
        COMMONTOOLS_error_exit "Number of windows to be opened is 0"
        exit 1
    elif [ $qemu_number_of_windows -gt 20 ]; then
        # More machines than are supported
        COMMONTOOLS_error_exit "Too many windows, maximum number is 20"
    fi

    TestframeworkCFG_GEN_setup_BuildAndInstall_folders
    TestframeworkCFG_GEN_setup_QEMU
}

#####################################################################################################################
# start_machines()
# ----------------------------------------------------------
# Starts the number of machines given by the user
# Pre-deploys files to VMs if necessary
#####################################################################################################################
start_machines()
{
    # Initialise predeploy_flag to "0"
    predeploy_flag=0
    
    # Set the source and destination folder for the COMMONTOOLS_deploy_files_preperation
    # Temporary destination folder 
    predeploy_location_TEMP="$test_framework_dir/_TMP_predeploy_location"
        
    # Setup initial parameters
    end_id=$((${machine_start_id:-${start_id}}+$number_of_machines))
    id=${machine_start_id:-${start_id}}
    local xterm_cur_machine=0
    # Loop through the machines    
    while [ $id -lt $end_id ]; do
        
        echo "-------------------------"
        echo "$starting_machine_string $id"
        echo "-------------------------"
            
        # Start/Create target
        # Shall the target be deamonised?
        if [ $qemu_deamonised -eq 1 ]; then
            $qemu_target_filename -d -v $verbose -i $id -w $qemu_number_of_windows 
        else
            # Launch manually
            local machines_info="$xterm_cur_machine"x"$number_of_machines"
            $qemu_target_filename -v $verbose -i $id -w $qemu_number_of_windows -m $machines_info
        fi          
        # Did we have any errors? Exit!
        if [ $? -ne 0 ]; then
            COMMONTOOLS_error_exit "Could not start the QNX VM!"
        fi
        
        # Does the user want to predeploy files to the VM?
        if [ $no_predeploy_check -eq 1 ]; then
            # No predeploy_check requested --> do not predeploy the files
            echo "No pre-deployment of files!" > /dev/$term_output
        else            
            echo "----------------------" > /dev/$term_output
            echo " Pre-deployment check " > /dev/$term_output
            echo "----------------------" > /dev/$term_output
            # Check if files need to be pre-deployed
            predeploy_check
            # Store result of the check in predeploy_flag
            predeploy_flag=$?
            echo "preployment flag = $predeploy_flag" > /dev/$term_output
        fi  

        # Remove the temporary folder for pre-deploying files
        rm -rf $predeploy_location_TEMP   
        
        # Check if we can ping the target
        ping -c 2 -w 5 $ip_base.$id 1>/dev/null 2>/dev/null
        if [ $? -ne 0 ]; then
            # If there is no reply from the target, we need to exit 
            COMMONTOOLS_error_exit "NO REPLY FROM TARGET! CHECK NETWORK SETTINGS (qemu-setup_network.sh)"
        else 
            # The target was successfully started
            echo "Target ready"
        fi
        
        # Add to machine-IP array
        ip_array+=("$ip_base.$id")
        
        ((id++))
        ((xterm_cur_machine++))
    done
    
    # Finished starting the VMs
    echo "----------------------------------------------------------------------------------------------------------------------" > /dev/$term_output
    echo "Machine IPs that were started successfully:" > /dev/$term_output
    echo "----------------------------------------------------------------------------------------------------------------------" > /dev/$term_output
    echo ${ip_array[*]} > /dev/$term_output
    echo "----------------------------------------------------------------------------------------------------------------------" > /dev/$term_output
    
    # Remove the old output file containing the IPs of the started VMs
    rm -rf $ip_array_logfile
    # Write the IPs of the started VMs into a new output file
    for ip in ${ip_array[@]}; do
        echo $ip >> $ip_array_logfile
    done
    
    # Everything went ok, return "0"
    return 0
}

#####################################################################################################################
# predeploy_check()
# ----------------------------------------------------------
# Starts the number of machines given by the user
# Pre-deploys files to VMs if necessary
#
# Output
# If the return-value of this function is 0, the files do noe need to be pre-deployed
#####################################################################################################################
predeploy_check()
{
    # Return value of function --> initialise as '0' (= "don't pre-deploy")
    local retVal=0 

    # Re-initialise folders
    TestframeworkCFG_GEN_setup_QEMU

    # Copy pre-deploy files to temporary location
    COMMONTOOLS_scan_cfg_file "" $predeploy_location_TEMP

    # If not, create the folder
    if [ ! -d "$vm_share_vrte_host" ]; then
        echo "Folder for pre-deployed files does not exist" > /dev/$term_output
        mkdir -p $vm_share_vrte_host
    fi 
        
    # Check if the files which shall be pre-deployed have been updated
    if [ "$(diff -qr $vm_share_vrte_host $predeploy_location_TEMP)" != "" ] ; then
        echo "Files for pre-deployment have been updated"
        echo "Copying new files"
        # The files have been updated, remove the old ones
        rm -rf $vm_share_vrte_host
        mkdir -p $vm_share_vrte_host
        # Copy the new files
        cp -a $predeploy_location_TEMP"/." $vm_share_vrte_host
        # Make all files executable
        find $vm_share_vrte_host/. -type f -exec chmod 777 {} \;
        # The return value of the pre-deploy function is "1" (pre-deploy)
        retVal=1
    fi     
    
    # Return the return-value
    return $retVal
}

#####################################################################################################################
# stop_vm()
# ----------------------------------------------------------
# Kills the qemu process
#
# Arguments:
# 1     ID of the machine that shall be stopped    
#####################################################################################################################
stop_vm()
{   
    TestframeworkCFG_GEN_setup_QEMU
    
    # Get the specific PID of the selected VM / qemu process
    vm_qemu_pid="$machines_path/$1/qemupid"
    if [ -f "$vm_qemu_pid" ]; then
        # if the PID is available, send a SIGKILL signal
        kill -s SIGKILL $(cat $vm_qemu_pid) > /dev/null
        rm $vm_qemu_pid > /dev/null
        echo "Killed VM$1"
    else
        # PID is not available --> do nothing
        echo $vm_qemu_pid > /dev/null
        echo "VM$1 not running"
    fi    
}

#####################################################################################################################
# kill_vm()
# ----------------------------------------------------------
# Taken over from do_com_tests.sh
#####################################################################################################################
kill_vm()
{
    # like "nuke"
    echo "Nuking QEMU machines!"
    pgrep qemu-system | xargs kill &> /dev/null
    # TODO: Rest was here before, not sure if it could kill things we don't want to see dead
    # pgrep -x xterm | xargs kill &> /dev/null
    # pgrep -x tmux | xargs kill &> /dev/null
    # pgrep -x ssh | xargs kill &> /dev/null
    if [ "$do_scapy_tests" = "true" ]; then
        kill_docker_containers
    fi
}

#####################################################################################################################
# kill_docker_containers()
# ----------------------------------------------------------
# Kill all containers based on the com_test and scapy images to exclude interference
#####################################################################################################################
kill_docker_containers()
{
    RUNNING_CONTAINERS=$(docker ps --filter ancestor=com_test -q)
    RUNNING_CONTAINERS+=" $(docker ps --filter ancestor=$SCAPY_DOCKER_IMAGE -q)"
    retval=$?
    if [ $retval -ne 0 ]; then
        # User cannot run docker. Try to give permission.
        sudo groupadd docker
        sudo usermod -aG docker "$USER"
        echo "$USER added to \"docker\" group. Please reboot."
        exit $retval
    fi

    for CONTAINER in $RUNNING_CONTAINERS
    do
        echo "Killing container $CONTAINER ..."
        docker kill $CONTAINER
    done
}

#####################################################################################################################
# kill_xterm()
# ----------------------------------------------------------
# Kills all xterm processes 
#####################################################################################################################
kill_xterm()
{    
    # delete arrays
    unset xterm_pid_array
    unset xterm_pid_file_array

    # Find all "xtermpid" files in the machines_path
    xterm_pid_file_array=($(find "$machines_path/" -name "xtermpid" -type f))

    # Go through all the xtermpid files 
    for xterm_pid_file in ${xterm_pid_file_array[@]}; do

        # Store the PIDs into an array
        while IFS= read -r line; do
            xterm_pid_array+=( "$line" )
        done < $xterm_pid_file 
        
        # Remove the xtermpid-file
        rm -rf $xterm_pid_file
    done

    # Go through all PIDs that could be from xterm
    for xterm_pid in ${xterm_pid_array[@]}; do    
        # Check that the PID contains the words "xterm" AND "qemu-system" OR "ssh"
        if (grep -E "xterm" <<< "$(ps $xterm_pid)" &> /dev/null) && ((grep -E "qemu-system" <<< "$(ps $xterm_pid)" &> /dev/null ) || (grep -E "ssh" <<< "$(ps $xterm_pid)" &> /dev/null)); then
            # Kill the process
            kill $xterm_pid
        fi    
    done
}

#####################################################################################################################
# main()
#####################################################################################################################

# Setup the variables
setup_global_vars
    
# Parse the short-form arguments
while getopts "d:hk:n:s:pvw:" opt; do
    case $opt in
        # QEMU deamonised?
        d)
            qemu_deamonised=$OPTARG
            ;;
        # Display the help message
        h)
            show_help
            ;;
        # Kill a specified VM
        k)
            stop_vm $OPTARG
            exit 0
            ;;
        # Number of VMs that shall be started
        n)  
            number_of_machines=$(( $OPTARG ))
            ;;
        s)  machine_start_id=$(( start_id + $OPTARG ))
            number_of_machines=1
            echo "machine_start_id: $machine_start_id"
            echo "number_of_machines: $number_of_machines"
            ;;
        # DO NOT pre-deploy files to VMs
        p)
            no_predeploy_check=0
            ;;
        # Verbose output to console
        v)
            verbose=1
            term_output="tty"
            ;;
        # Number of windows that shall be opened per VM
        w)
            qemu_number_of_windows=$OPTARG
            ;;
    esac
done

# Remove options processed by the getopts from the parameters list
shift $((OPTIND -1))
        
# Parse the build options
case "$@" in
    "kill_xterm" )
        # Kill all open xterm processes
        kill_xterm
        exit 0
        ;;
    # kill_vm
    "kill_vm" )
        kill_vm
        exit 0
        ;;
    # clean_vm
    "clean_vm" )
        TestframeworkCFG_GEN_setup_QEMU
        rm -rf $vm_base_path
        exit 0
esac

# Check if the parameters are okay
check_parameters
# Start the machines
start_machines

#####################################################################################################################
