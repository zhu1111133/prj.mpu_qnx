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
# setup_network.sh
# ----------------------------------------------------------
# Script that sets up the virtual network (needs to be sourced)
#
#####################################################################################################################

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
            
    # Get list of users
    cur_user="$(who -q)"
    # Get user name
    cur_user="${cur_user%%#*}"            # remove all text after DOT and store in variable s
    cur_user=${cur_user::-1}

    TestframeworkCFG_GEN_load_network_cfg

    # Set up the start- and end-ID
    end_id=$(($start_id+$max_machines))
    i=$start_id
}

#####################################################################################################################
# setup_taps_config()
# ----------------------------------------------------------
# Sets up the virtual network
#####################################################################################################################
setup_taps_config()
{
    # Check if tunctl is installed and if not, install it
    COMMONTOOLS_check_if_tool_installed "tunctl"
    COMMONTOOLS_check_if_tool_installed "brctl"

    # Check if user is root - if not, exit with error message
    if [ "$(whoami)" != "root" ]; then
        COMMONTOOLS_error_exit "network setup needs to be executed as 'root'"
    fi
    
    # Set up enp0s8
    tunctl -t enp0s8
    sleep 1s

    # Create a bridge and configure its address
    ifconfig enp0s8 0.0.0.0 down
    brctl addbr br0
    ip addr add $bridge_addr broadcast $bridge_broadcast_addr dev br0
    ip link set br0 address $bridge_mac_addr
    ip link set br0 up

    # Create the tap devices and add then to the bridge
    while [ $i -lt $end_id ]; do
        ip tuntap add dev tap$i mode tap user $cur_user
        ip link set tap$i up
        brctl addif br0 tap$i
        i=$((i+1))
    done

    brctl addif br0 enp0s8
    ifconfig enp0s8 0.0.0.0 up

    # Setup tap0
    ip tuntap add dev tap0 mode tap &> /dev/null
    sleep 1s
    ip link set tap0 up
    ifconfig tap0 $tap0_addr netmask $tap0_netmask up
    sleep 1s
    # restart tap0
    ifconfig tap0 down
    ifconfig tap0 up
}

#####################################################################################################################
# check_taps_config()
# ----------------------------------------------------------
# Checks if the network devices have been set up
#
# Output
# Value != 0 if the network is NOT set up
#####################################################################################################################
check_taps_config()
{
    err_val=0
    # Check if the network devices have been set up
    check_device enp0s8
    check_device br0
    check_device tap0
    # Create the tap devices and add then to the bridge
    while [ $i -lt $end_id ]; do
        check_device tap$i 
        i=$((i+1))
    done
    
    # If any of the network devices have not been setup correctly, return an error and an error message 
    if [ $err_val -ne 0 ]; then   
        echo "Network needs to be set up!"
        return 255
    fi

    return 0
}

#####################################################################################################################
# check_device()
# ----------------------------------------------------------
# Subfunction to check if the network device exists
#####################################################################################################################
check_device()
{
    ifconfig $1 >/dev/null 2>&1
    if [ $? -ne 0 ]; then
        err_val=1
    fi
}

#####################################################################################################################
# main()
#####################################################################################################################

# Setup Variables
setup_global_vars

# Parse the options
case "$@" in    
    # Setup the network
    "setup" )
        setup_taps_config
        ;;
    # Check if the network is setup
    "check" )
        check_taps_config
        ;;
    # Default (error) case
    * )
        COMMONTOOLS_error_exit "\"$@\" is not a supported operation!"
        ;;
esac

#####################################################################################################################
