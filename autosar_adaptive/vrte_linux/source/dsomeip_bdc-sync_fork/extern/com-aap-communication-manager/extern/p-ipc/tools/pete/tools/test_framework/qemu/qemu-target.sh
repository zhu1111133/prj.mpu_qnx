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
# qemu-target.sh
# ----------------------------------------------------------
# Script that is used to create qemu targets
# 
# Arguments:
# d         Run qemu as deamon
# i $ARG    $ARG = ID of the VM that shall be started 
# h         Display help message
# v $ARG    $ARG = verbose output
# w $ARG    $ARG = number of windows that shall be opened of the VM
#
#####################################################################################################################

#####################################################################################################################
# show_help()
# ----------------------------------------------------------
# Displays the options the user has in this script
#####################################################################################################################
show_help()
{
    echo "Start virtual machines with qemu

Options are:
    -d              Run qemu as deamon 
    -i <ID>         ID of the machine that shall be started
    -h              Display this help message and exit  
    -v <VERBOSE>    Verbose output (1 = verbose / 0 = non-verbose)
                    By default set to 0
    -w <WINDOWS>    Number of windows that shall be opened of the VM 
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
    
    # Setup the network configuration
    TestframeworkCFG_GEN_load_network_cfg

    # Read in arguments
    verbose=0
    qemu_deamonised=0
    windows_extra=0
}

#####################################################################################################################
# check_parameters()
# ----------------------------------------------------------
# Makes sure that the necessary variables are set
#####################################################################################################################
check_parameters()
{
    # Check that the VM-id is set. If not, exit with an error message
    if [ "$id" == "" ]; then
        COMMONTOOLS_error_exit "id NOT SET!!"
    fi
    
    # Check if verbose output is active
    if [ $verbose -eq 1 ]; then
        # Output more to terminal
        term_output="tty"
    else
        # Surpress too much output to terminal (deactivate with 'verbose' option)
        term_output="null"
    fi

    # Set up IPs and MAC addresses
    backing_img_ip="$ip_base.200"
    remote_ip="$ip_base.$id"
    mac="$mac_base:$id"

    # Setup the qemu variables and target file system
    TestframeworkCFG_GEN_setup_QEMU_IMG_parametes
    TestframeworkCFG_GEN_setup_QEMU

    # Output the parameters (if verbose output is selected)
    echo "=================================================================
 Parameters used by qemu-target.sh: 
 verbose  = $verbose
 qemu_deamonised = $qemu_deamonised
 id              = $id
 target_os       = $target_os
 target_hw       = $target_hw
 vm_base_path    = $vm_base_path
 vm_path         = $vm_path
 =================================================================" > /dev/$term_output
 
}

#####################################################################################################################
# clean_all()
# ----------------------------------------------------------
# Removes all VMs and the backing file/image
#####################################################################################################################
clean_all()
{
    echo "===================================="
    echo "Removing backing file and all images"
    echo "===================================="
    
    clean_backing_file
    clean_vm
}

#####################################################################################################################
# clean_backing_file()
# ----------------------------------------------------------
# Removes the backing file/image
#####################################################################################################################
clean_backing_file()
{
    rm -rf $backing_file
    rm -rf $backing_img
}

#####################################################################################################################
# clean_backing_file()
# ----------------------------------------------------------
# Removes the VMs
#####################################################################################################################
clean_vm()
{
    rm -rf $machines_path
}

#####################################################################################################################
# create_backing_file()
# ----------------------------------------------------------
# Creates the backing file and image 
#
# The backing file is a raw QNX image. The backing image is a QEMU image of this. The QEMU image is then used as 
# the base for the individual VMs 
#
# Output
# Value != 0 if an error occurs
#####################################################################################################################
create_backing_file()
{        
    # Check if QEMU is installed
    COMMONTOOLS_check_if_tool_installed "qemu-system-x86_64"

    # Create the folder for the backing file
    mkdir -p $backing_path
    
    # Create the backing file using the make-qnx-image.sh script. If an error occurs, exit with an error message
    echo "Creating backing file for QNX on $target_hw ..."
    if ! $create_qnx_image_filename $backing_file $target_hw $backing_img_ip $verbose; then
        COMMONTOOLS_error_return "Could not create the file system image!"
        return 255
    fi
    
    # Create the backing image with the correct format and capacity. If an error occurs, exit with an error message
    echo "Creating QEMU-base image ..." > /dev/$term_output
    if ! qemu-img create -f qcow2 -b $backing_file $backing_img > /dev/$term_output; then
        COMMONTOOLS_error_return "Could not create the backing image!" 
        return 255
    fi    
    
    return 0
}

#####################################################################################################################
# create_image()
# ----------------------------------------------------------
# Creates the VM for the given ID
#####################################################################################################################
create_image()
{    
    # Create the folder for the VM 
    mkdir -p "$vm_share_testapps_host"
    
    # create file of correct format and capacity out of the backing image. If an error occurs, exit with an error message
    echo "Creating VM$id image..."
    if ! qemu-img create -f qcow2 -b $backing_img $hda > /dev/$term_output; then
        COMMONTOOLS_error_exit "Could not create the snapshot!"
    fi    
    
    # start a detached tmux session
    tmpsess=tempsess_$id    
    # Check if tmux and xterm are installed
    COMMONTOOLS_check_if_tool_installed "tmux"
    COMMONTOOLS_check_if_tool_installed "xterm"
    # Kill any session of this name before starting the session
    tmux kill-session -t $tmpsess 2> /dev/null
    tmux new-session -d -s $tmpsess
    
    # Remove previous SSH keys
    ssh-keygen -f "$HOME/.ssh/known_hosts" -R $remote_ip  > /dev/$term_output
    
    # Create a log-file for the starting of the VM image
    local vmimage_log_file=$vm_path/qemu.log
    
    # send command to session to start the VM image with QEMU, output to the log file
    tmux send-keys -t $tmpsess "$qemu_cmd $qemuparams $kernel_params $hda > $vmimage_log_file" Enter
    # sleep for one second to make sure log file exists
    sleep 1s

    echo "Booting VM$id image for the first time..."  
    echo "
 ----------------------------------------------------------------------------
 BOOTING VM$id WITH:
 $qemu_cmd $qemuparams $kernel_params $hda 
----------------------------------------------------------------------------
" > /dev/$term_output
    
    # Wait until the login prompt is written to the log file, maximum 60 seconds. If the time-out is reached, remove the create VM and exit with an error message
    ( timeout 60 tail -f -n0 $vmimage_log_file & ) | grep -q "$waitstring"
    if [ $? -ne 0 ]; then
        clean_vm
        COMMONTOOLS_error_exit "Snapshot creation timed out! Please re-try"
    fi
    sleep 0.5
    
    echo "Creating VM$id snapshot..."
    tmux send-keys -t $tmpsess Enter
    
    ## RECONFIGURE IP:
    # Bring down eth0
    tmux send-keys -t $tmpsess "ifconfig eth0 down" Enter
    sleep 1s
    # Reconfigure IP
    tmux send-keys -t $tmpsess "ifconfig eth0 $remote_ip netmask $tap0_netmask up" Enter    
    sleep 1s    
    # tmux send-keys -t $tmpsess "ifconfig eth0 ip4csum-rx tcp4csum udp4csum tcp6csum udp6csum tso4 tso6" Enter
    tmux send-keys -t $tmpsess "ifconfig eth0 ip4csum-rx tcp4csum udp4csum tso4" Enter
    sleep 1s
    # Setup route  
    tmux send-keys -t $tmpsess "route -n add 224.0.0.0 -netmask 240.0.0.0 $remote_ip" Enter    
    sleep 1s        
    
    perl_python_libs=0
    if [ $perl_python_libs -eq 1 ]; then 
        # Copy over perl and python libs and bins
        . $root_folder/init_tools.sh
        
        # Copy libs for perl
        echo "Copying perl libs ..."
        scp -rpq $QNX_TARGET"/x86_64/usr/lib/perl5" "root"@$remote_ip:"/usr/lib/"
        echo "Finished copying perl libs ..."

        # Copy libs for python
        echo "Copying python libs ..."
        scp -rpq $QNX_TARGET"/x86_64/usr/lib/python2.7" "root"@$remote_ip:"/usr/lib/"
        echo "Finished copying python libs ..."
    fi

    # Mount network share
    tmux send-keys -t $tmpsess "$mount_cmd $tap0_addr:$vm_share_host $vm_share_remote" Enter   
    sleep 1s
    
    # Send keys to create the snapshot, then exit QEMU
    tmux send-keys -t $tmpsess C-a c savevm Space 1 Enter q Enter
    tmux send-keys -t $tmpsess exit Enter

    # Check that the $DISPLAY variable is set
    if [ "$(echo $DISPLAY)" == "" ]; then
        # This is a fix for when the script is executed by using SSH-Remote on VSCode
        export DISPLAY=:0.0
    fi
    
    # attach and wait for tmux session to terminate
    # we are doing this through xterm in the iconic mode
    # so shell output doesn't look distorted
    xterm -iconic -e "tmux attach -t $tmpsess"
    
    echo "Snapshot created"
    
    sleep 2s
}

#####################################################################################################################
# run_vm()
# ----------------------------------------------------------
# Runs the VM for the given ID
#####################################################################################################################
run_vm()
{
    echo "Starting VM$id from snapshot"
    echo "$hda" > /dev/$term_output
    # Copy the image file of the VM, but remove any old copy before
    rm -rf $hda.copy    
    # Actually boot from a copy so we don't change anything,
    cp $hda $hda.copy
    # If the image could not be copied, exit with an error message
    if [ $? -ne 0 ]; then
        COMMONTOOLS_error_exit "Copying of VM image failed"
    fi
    
    echo "----------------------------------------------------------------------------
 LAUNCHING WITH:
 $qemu_cmd -loadvm 1 $qemuparams $hda.copy -display none &
----------------------------------------------------------------------------
" > /dev/$term_output
        
    echo   
    
    # Check if QEMU shall be run as a deamon
    if [ $qemu_deamonised -eq 1 ]; then
        # Load VM image snapshot from terminal
        # TODO: Can we extend this for a hdb mount?
        $qemu_cmd -loadvm 1 $qemuparams $hda.copy -display none &
    else        
        # Launched manually
        launch_manually
    fi
    
    # Store the PID of the QEMU session
    qemupid=$!
    echo $qemupid > $vm_path/qemupid
    echo qemu pid=$qemupid > /dev/$term_output
    sleep 2s

    echo Target started at $remote_ip
}

#####################################################################################################################
# launch_manually()
# ----------------------------------------------------------
# Launches VMs in xterm windows
#####################################################################################################################
launch_manually()
{
    local window_cnt=0  
    if [ -f $root_folder"/VM-"$id"_XTERM_LOG.log" ]; then
        rm -rf $root_folder"/VM-"$id"_XTERM_LOG.log"
    fi
    # QEMU shall not be run as a deamon. Start a new terminal using xterm and load the VM image snapshot from there
    xterm -l -lc -lf $root_folder"/VM-"$id"_XTERM_LOG.log" -T "VM-$id" -e "$qemu_cmd -loadvm 1 $qemuparams $hda.copy -display none" &
    xtermpid=$!
    echo $xtermpid >> $vm_path/xtermpid

    position_xterm_window $window_cnt
    ((window_cnt++))

    # Check ho many windows are specified to be opened with this VM ID      
    while [ $window_cnt -lt $windows_extra ]; do
        # Create a new terminal using xterm and SSH into the VM
        if [ -f $root_folder"/VM-"$id"-"$window_cnt"_XTERM_LOG.log" ]; then
            rm -rf $root_folder"/VM-"$id"-"$window_cnt"_XTERM_LOG.log"
        fi
        xterm -l -lc -lf $root_folder"/VM-"$id"-"$window_cnt"_XTERM_LOG.log" -T "VM-$id - $window_cnt" -n "root@$remote_ip" -e "ssh -t root@$remote_ip \"\""&
        xtermpid=$!
        echo $xtermpid >> $vm_path/xtermpid
        position_xterm_window $window_cnt
        ((window_cnt++))
    done
}

#####################################################################################################################
# position_xterm_window()
# ----------------------------------------------------------
# Positions the xterm window correctly
#####################################################################################################################
position_xterm_window()
{
    xterm_cur_window=$window_cnt

    # Check if windows control is installed
    COMMONTOOLS_check_if_tool_installed "wmctrl"

    # Extract the machine info
    local xterm_total_machines=${machines_info#*x}   
    local xterm_cur_machine=${machines_info%x*}   

    # Get screen dimensions
    local screen_res=$(xdpyinfo | grep dimensions | sed -r 's/^[^0-9]*([0-9]+x[0-9]+).*$/\1/')
    local taskbar_height=25
    # Extract screen width and height
    local screen_height=${screen_res#*x}   
    local screen_width=${screen_res%x*}   
    # Compensate screen hight for taskbar
    screen_height=$((screen_height-2*taskbar_height))

    local xterm_width_ratio=$((xterm_total_machines+1))
    # Calculate width and height of xterm window
    local xterm_width=$((screen_width/xterm_width_ratio))
    local xterm_height=$((screen_height/windows_extra))
    # Calculate Y- and X-position of xterm window
    local xterm_y_pos=$((xterm_height*xterm_cur_window+taskbar_height))
    local xterm_x_pos=$((xterm_width*xterm_cur_machine))
    
    # Sleep for 1 second before applying dimensions to xterm-window
    sleep 1s
    wmctrl -r :ACTIVE: -e 0,$xterm_x_pos,$xterm_y_pos,$xterm_width,$xterm_height
}

#####################################################################################################################
# start_all()
# ----------------------------------------------------------
# Starts a VM with an ID. Is used as the main function
#####################################################################################################################
start_all()
{
    # Check that the network has been set up correctly
    $setup_network_filename check
    if [ $? -ne 0 ]; then
        # Run the setup if it's not set correctly
        export COMFW_USER=$USER
        sudo -E $setup_network_filename setup
    fi
    
    # Have a backing file and image been created?
    if [ ! -r $backing_img ] || [ ! -r $backing_file ]; then 
        # NO - Create a new backing file:
        create_backing_file
        # Check if error occured
        if [ $? -ne 0 ]; then
            # Remove the backing_file and exit with an error message
            clean_backing_file
            COMMONTOOLS_error_exit "Could not create backing image"
        fi
        # Remove VMs
        clean_vm
    fi 

    # Has an image been created for this ID?
    if [ ! -r $hda ]; then
        # NO - Create VM:
        create_image
        if [ $? -ne 0 ]; then
            # Remove the backing_file and exit with an error message
            rm -rf $vm_path
            COMMONTOOLS_error_exit "Could not create VM$id image"
        fi
    fi 

    # Run the VM
    run_vm
}

#####################################################################################################################
# main()
#####################################################################################################################

# Setup the variables
setup_global_vars
    
# Parse the short-form arguments
while getopts "di:hm:v:w:" opt; do
    case $opt in
        # QEMU deamonised
        d)
            qemu_deamonised=1
            ;;
        # ID of the VM
        i)
            id=$OPTARG
            ;;
        # Display the help message
        h)
            show_help
            ;;
        m)
            machines_info=$OPTARG
            ;;
        # Verbose output selection
        v)
            verbose=$OPTARG
            ;;
        # Number of windows for given ID
        w)
            windows_extra=$OPTARG
            ;;
    esac
done

# Check if the parameters are okay
check_parameters

# Start the script
start_all

#############################################################################################################
