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
# test_framework_cfg_general.sh
# ----------------------------------------------------------
# Script that is the common configuration for all files used by the test_framework (needs to be sourced).
# This concerns folder names/locations and various other parameters
# 
# It is necessary to set the variable "test_framework_dir" before sourcing this script
#
#####################################################################################################################

#####################################################################################################################
# TestframeworkCFG_GEN_setup_variables()
# ----------------------------------------------------------
# Sets up all necessary variables and paths which are to be used by the test_framework
#####################################################################################################################
TestframeworkCFG_GEN_setup_variables()
{
    # xavier target:
    xavier_hw_string="xavier"
    # vcup target:
    vcup_hw_string="vcup"
    # String for target types:
    # VM:
    target_type_VM="VM"
    # HW:
    target_type_HW="HW"
    
    # Supported OS architectures
    supported_os=(QNX Linux)
    # Supported hardware types
    supported_hw=(vm_x86_64 vm_aarch64 $xavier_hw_string $vcup_hw_string)

    if [ -z $test_setup_timeout ]; then 
        # Timeouts for test-setup (in seconds)
        test_setup_timeout=240
    fi 
    if [ -z $test_execution_timeout ]; then 
        # Timeouts for test-execution (in seconds)
        test_execution_timeout=600
    fi     
    
    # Default OS: QNX
    target_os=${supported_os[0]}
    # Default HW: vm_x86_64
    target_hw=${supported_hw[0]}
    # Combination of HW and OS:
    os_hw_name=${target_os,,}_${target_hw,,}    
    
    # Initial value for the "test_name_filter" variable
    test_name_filter_init_val=""

    # Main executable name:
    main_test_exename="_main_test_exe"

    #--------
    # Folder structure of test_framework:
    #--------
    # test_framework_cfg                            -   Project specific userfile
    # test_framework/
    #       _project_templates                      -   project_templates_foldername
    #           launch.json                         -   launch_json_debug_filename              --> File that is used by VSCode to debug an executable
    #       qemu/                                   -   qemu_tools_foldername
    #           make-qnx-image.sh                   -   create_qnx_image_filename               --> Is used to create a QNX image
    #           qemu-setup_network.sh               -   setup_network_filename                  --> Creates the virtual network used by QEMU
    #           qemu-start.sh                       -   qemu_start_filename                     --> Starts a given number of QEMU targets
    #           qemu-target.sh                      -   qemu_target_filename                    --> Creates QEMU images and snapshots, starts QEMU snapshots
    #       realHW/                                 -   realHW_tools_foldername
    #           deploy_to_target                    -   deploy_to_target_filename               --> Prepares and deploys files to a real target
    #       tools/                                  -   tools_foldername
    #           build_someip_domain_gateway.sh      -   build_someip_domain_gateway_filename    --> Builds someip_domain_gateway
    #           common_tools.sh                     -   common_tools_filename                   --> Contains various helper scripts
    #           debug_with_vscode.sh                -   debug_with_vscode_filename              --> Prepares VSCode for debugging a QNX target
    #           launch_test_manually.sh             -   launch_test_manually_filename           --> launch a VM to execute a test manually
    #           xml_create_summary.sh               -   xml_create_summary_filename             --> Creates a summary at the end of a test run 
    #       do_build.sh                             -   do_build_filename                       --> Builds tests
    #       do_tests.sh                             -   do_tests_filename                       --> Runs tests
    #       test_framework_cfg_general.sh              -   (this file)
    do_scapy_tests="${DO_SCAPY_TESTS:-false}"
    project_templates_foldername="$test_framework_dir/_project_templates"
    launch_json_debug_filename="$project_templates_foldername/launch.json"
    qemu_tools_foldername="$test_framework_dir/qemu"
    create_qnx_image_filename="$qemu_tools_foldername/make-qnx-image.sh"
    setup_network_filename="$qemu_tools_foldername/qemu-setup_network.sh"
    qemu_start_filename="$qemu_tools_foldername/qemu-start.sh"
    qemu_target_filename="$qemu_tools_foldername/qemu-target.sh"
    realHW_tools_foldername="$test_framework_dir/realHW"
    deploy_to_target_filename="$realHW_tools_foldername/deploy_to_target.sh"
    tools_foldername="$test_framework_dir/tools"
    build_someip_domain_gateway_filename="$tools_foldername/build_someip_domain_gateway.sh"
    common_tools_filename="$tools_foldername/common_tools.sh"
    debug_with_vscode_filename="$tools_foldername/debug_with_vscode.sh"
    launch_test_manually_filename="$tools_foldername/launch_test_manually.sh"
    xml_create_summary_filename="$tools_foldername/xml_create_summary.sh"
    do_build_filename="$test_framework_dir/do_build.sh"
    do_tests_filename="$test_framework_dir/do_tests.sh"

    # Temporary files:
    ip_array_logfile="$test_framework_dir/_ip_array"
    
    # Source the common tools
    . $common_tools_filename

    # Check if the root folder has been set
    COMMONTOOLS_check_if_variable_set "root_folder"
    
    # Set personal settings (if they exist):
    . $root_folder/test_framework_cfg_personal.sh 2> /dev/null

    # String which shall be printed out when starting the plattform applications
    start_pf_apps_string="STARTING SPECIFIED PLATFORM APPLICATIONS"

    # String that gets printed when starting a machine
    starting_machine_string="STARTING MACHINE ID"

    if [ -z $machine_names ]; then
        machine_names="FS"
    fi

    # initialize build folder from cmake here as this is needed for finding qnx sdk via cmake variables
    build_folder=_build
    build_dir=$root_folder/$build_folder
    # setup variable qnxsdkroot pointing to qnx sdk root path via this shell file generated via cmake - ignore error output if qnxsdk is not there yet because cmake configure did not run
    # for do_com_tests.sh run to work properly cmake configure of the project needs to be run
    # first since we get the qnx sdk variable from cmake via conan variables
    . $build_dir/test_framework/qemu/qnxsdkdep.sh 2>/dev/null
}

#####################################################################################################################
# TestframeworkCFG_GEN_setup_BuildAndInstall_folders()
# ----------------------------------------------------------
# Sets dependency and build/install folders
#####################################################################################################################
TestframeworkCFG_GEN_setup_BuildAndInstall_folders()
{    
    target_hw_without_vm=$(echo $target_hw | sed -e 's/^vm_//') 
    # Location of binary output
    binary_folder_name=_bin
    install_dir=$root_folder/$binary_folder_name
    # Location of the base directory of folder in which the test files are installed/moved before being deployed to the target
    test_install_base_foldername="$root_folder/_testing"
    # Location of the specific folder in which the test files are installed/moved before being deployed to the target (OS architecture dependent)
    test_install_foldername_dir=$test_install_base_foldername"/built_tests"
    test_install_foldername="$test_install_foldername_dir/"${target_os,,}_${target_hw_without_vm}
    test_logs_foldername="$test_install_base_foldername/_test_summaries"
    # Location of dependency folder   
    if [ "$target_hw" == "$xavier_hw_string" ] || [ "$target_hw" == "$vcup_hw_string" ]; then
        dependency_folder_name="_dep_"${target_os}"_aarch64"
    else
        dependency_folder_name="_dep_"${target_os}_${target_hw_without_vm}
    fi
    dependency_folder="$root_folder/$dependency_folder_name"
}


#####################################################################################################################
# TestframeworkCFG_GEN_setup_ECUCFG_folder()
# ----------------------------------------------------------
# Sets dependency and build/install folders
#
# Arguments:
# 1. The name of the current test
# 2. The test-type of the current test
#####################################################################################################################
TestframeworkCFG_GEN_setup_ECUCFG_folder()
{
    COMMONTOOLS_check_if_variable_set "test_installation_folder"
    
    ecucfg_folder_cur_test="$test_installation_folder/$2/$1/ecucfg"
}

#####################################################################################################################
# TestframeworkCFG_GEN_startup_config_keywords()
# ----------------------------------------------------------
# Keywords that are used when generating the test_setup.sh scripts
#####################################################################################################################
TestframeworkCFG_GEN_startup_config_keywords()
{
    # Name of the application
    appname_cfg="app"
    # Arguments for the application
    args_cfg="args"
    # Environment variable used by the appliation
    envvar_cfg="envvar"
    # "Waitstring" - the test_setup.sh script will wait until the application prints out this string, then proceeds in the execution
    waitstr_cfg="waitstr"
    # Location of the application (on the target)
    srcname_cfg="src"

    TestframeworkCFG_PRJ_startup_cfg
}

#####################################################################################################################
# TestframeworkCFG_GEN_setup_RealHW()
# ----------------------------------------------------------
# Settigs when using the real target HW
#####################################################################################################################
TestframeworkCFG_GEN_setup_RealHW()
{
    #TO DO: This must be changed once a bcn-user has been configured
    qnx_folder=~/qnx700
    #TO DO: Is this valid for all the architectures?
    strip_tool_path=$qnx_folder/host/linux/x86_64/usr/bin
    strip_tool_aarch64=aarch64-unknown-nto-qnx7.0.0-strip

    # Unset previous arrays 
    unset realhw_remote_appsfolder
    unset realhw_remote_logsfolder
    unset realhw_vsomeip_cfg
    unset realhw_ld_lib_path
    unset realhw_path_path

    # Folder for the applications (on the real hw)
    if [ "$target_hw" == "$vcup_hw_string" ]; then
        
        # SET VARIABLES FOR THE vcup TARGET

        # IPs for vcup machines
        remote_port="22"
        remote_user="root"
        remote_user_password="root"
        local realhw_id_m1="21"
        local realhw_id_m2="22"
        local realhw_id_m3="23"

        # Location of the startup script (contains starting of exmd)
        realhw_startupscript_location="/opt/vrte/etc"
        realhw_startupscript_name="startup.sh"

        realhw_proc_boot_path="/proc/boot/"
        # Path to "sleep" on the target
        sleep_bin_path="/proc/boot/sleep"

        # MACHINE 1:
        # IP Address
        local realhw_ip_m1="192.168.111.20"
        # GREP is installed in "/proc/boot/", this needs to be added to the PATH variable for the test_setup script
        local realhw_grep_path_m1="/proc/boot/"
        # VRTE folder
        local realhw_remote_vrte_folder_m1="/opt/vrte"
        # Location of the binaries/libs
	    local realhw_remote_vrte_rbcom_bins_m1="$realhw_remote_vrte_folder_m1/rb-com/bin/"
	    local realhw_remote_vrte_libs_m1="$realhw_remote_vrte_folder_m1/lib" 
        # Folder for test applications and logs:
        local realhw_remote_appsfolder_m1="$realhw_remote_vrte_folder_m1/tests"
        local realhw_remote_logsfolder_m1="$realhw_remote_vrte_folder_m1/tests/logs"
        # VSOMEIP-configuration:
        local realhw_remote_testapps_vsomeip_cfg_m1="$realhw_remote_appsfolder_m1/config"
	    # ld lib path and path:
	    local realhw_ld_lib_path_m1="$realhw_remote_vrte_libs_m1"
	    local realhw_path_path_m1="$realhw_remote_vrte_rbcom_bins_m1:$realhw_remote_appsfolder_m1:$realhw_proc_boot_path:$realhw_grep_path_m1"
        ###
        # MACHINE 2:
        # IP Address
        local realhw_ip_m2="192.168.111.21"
        # GREP is installed in "/bin/", this needs to be added to the PATH variable for the test_setup script
        local realhw_grep_path_m2="/bin/"
        # Path to the cell:
	#    local realhw_remote_m2="/opt/domains/cell1"
        # VRTE folder
        local realhw_remote_vrte_folder_m2="$realhw_remote_m2/opt/vrte"
        # Location of the binaries/libs
	    local realhw_remote_vrte_rbcom_bins_m2="$realhw_remote_vrte_folder_m2/rb-com/bin/"
	    local realhw_remote_vrte_libs_m2="$realhw_remote_vrte_folder_m2/lib" 
        # Folder for test applications and logs:
        local realhw_remote_appsfolder_m2="$realhw_remote_vrte_folder_m2/tests"
        local realhw_remote_logsfolder_m2="$realhw_remote_vrte_folder_m2/tests/logs"
        # VSOMEIP-configuration:
        local realhw_remote_testapps_vsomeip_cfg_m2="$realhw_remote_appsfolder_m2/config"
	    # ld lib path and path:
        local realhw_ld_lib_path_m2="$realhw_remote_vrte_libs_m2"
        local realhw_path_path_m2="$realhw_remote_vrte_rbcom_bins_m2:$realhw_remote_appsfolder_m2:$realhw_proc_boot_path:$realhw_grep_path_m2" 
        ###
        # MACHINE 3
        # IP Address
        local realhw_ip_m3="192.168.111.22"
        # GREP is installed in "/bin/", this needs to be added to the PATH variable for the test_setup script
        local realhw_grep_path_m3="/bin/"
        # Path to the cell:
	#    local realhw_remote_m3="/opt/domains/cell2"
        # VRTE folder
        local realhw_remote_vrte_folder_m3="$realhw_remote_m3/opt/vrte"
        # Location of the binaries/libs
	    local realhw_remote_vrte_rbcom_bins_m3="$realhw_remote_vrte_folder_m3/rb-com/bin/"
	    local realhw_remote_vrte_libs_m3="$realhw_remote_vrte_folder_m3/lib" 
        # Folder for test applications and logs:
        local realhw_remote_appsfolder_m3="$realhw_remote_vrte_folder_m3/tests"
        local realhw_remote_logsfolder_m3="$realhw_remote_vrte_folder_m3/tests/logs"
        # VSOMEIP-configuration:
        local realhw_remote_testapps_vsomeip_cfg_m3="$realhw_remote_appsfolder_m3/config"
	    # ld lib path and path:
        local realhw_ld_lib_path_m3="$realhw_remote_vrte_libs_m3"
        local realhw_path_path_m3="$realhw_remote_vrte_rbcom_bins_m3:$realhw_remote_appsfolder_m3:$realhw_proc_boot_path:$realhw_grep_path_m3"
        ###

        # ARRAYS:
        realhw_remote_vrte_folder=( $realhw_remote_vrte_folder_m1 $realhw_remote_vrte_folder_m2 $realhw_remote_vrte_folder_m3 )
        realhw_remote_appsfolder=( $realhw_remote_appsfolder_m1 $realhw_remote_appsfolder_m2 $realhw_remote_appsfolder_m3 )
        realhw_remote_logsfolder=( $realhw_remote_logsfolder_m1 $realhw_remote_logsfolder_m2 $realhw_remote_logsfolder_m3 )  
        realhw_vsomeip_cfg=( $realhw_remote_testapps_vsomeip_cfg_m1 $realhw_remote_testapps_vsomeip_cfg_m2 $realhw_remote_testapps_vsomeip_cfg_m3 ) 
        realhw_ld_lib_path=( $realhw_ld_lib_path_m1 $realhw_ld_lib_path_m2 $realhw_ld_lib_path_m3 )
        realhw_path_path=( $realhw_path_path_m1 $realhw_path_path_m2 $realhw_path_path_m3 )
  
        realhw_ip_array=( $realhw_ip_m1 $realhw_ip_m2 $realhw_ip_m3 )
        realhw_id_array=( $realhw_id_m1 $realhw_id_m2 $realhw_id_m3 )

        realhw_grep_path_array=( $realhw_grep_path_m1 $realhw_grep_path_m2 $realhw_grep_path_m3 )
        # Folders which shall not be deleted inside the VRTE folder
        realhw_vrte_remaining_folders=( "etc" "lib" "rb-com" )

    elif [ "$target_hw" == "$xavier_hw_string" ]; then
      echo 
    fi
}

#####################################################################################################################
# TestframeworkCFG_GEN_setup_QEMU()
# ----------------------------------------------------------
# Sets up paths and varibales necessary for QEMU
#####################################################################################################################
TestframeworkCFG_GEN_setup_QEMU()
{
    if [ -z $vm_location ]; then 
        vm_location=/export/vm
    fi
    # Paths to log-file, backing_file, backing_img and machines
    vm_base_path=$vm_location/$os_hw_name
    machines_path=$vm_base_path/machines
    vm_path=$machines_path/$id
    hda=$vm_path/vm.img
    backing_path=$vm_base_path/backing_file
    backing_file=$backing_path/${os_hw_name}.img
    backing_img=$backing_path/${os_hw_name}-qemu.img
    
    # Paths for the nfs (on the host side):
    vm_share_host=$vm_path/share
    vm_share_vrte_host=$vm_share_host/vrte
    vm_share_vrte_ecucfg=$vm_share_vrte_host/rb-com/etc/ecu-cfg/ar-20-11/
    vm_share_vrte_bins_host=$vm_share_vrte_host/bin
    vm_share_testapps_host=$vm_share_host/testapps
    vm_share_logs_host=$vm_share_host/logs
    # Paths for the nfs (on the remote side):
    vm_share_remote="/opt"
    vm_share_remote_vrte="$vm_share_remote/vrte"
    vm_share_remote_vrte_bins="$vm_share_remote_vrte/bin"
    vm_share_remote_vrte_libs="$vm_share_remote_vrte/lib"
    vm_share_remote_testapps="$vm_share_remote/testapps"
    vm_share_remote_logs="$vm_share_remote/logs"
    vm_share_remote_testapps_vsomeip_cfg="$vm_share_remote/testapps/config"
   
    # LD_LIBRARY_PATH and PATH variable extentions
    ld_lib_path="$vm_share_remote_vrte_libs"
    path_path="$vm_share_remote_vrte_bins:$vm_share_remote_testapps"

    # Path to "sleep" on the target
    sleep_bin_path="/proc/boot/sleep"
}

#####################################################################################################################
# TestframeworkCFG_GEN_setup_QEMU_IMG_parametes()
# ----------------------------------------------------------
# Sets up parameters used by QEMU
#####################################################################################################################
TestframeworkCFG_GEN_setup_QEMU_IMG_parametes()
{
    # QEMU parameters
    stdparams="-m 1024 -cpu qemu64 -smp cpus=2,maxcpus=2,cores=2,threads=1,sockets=1 -netdev tap,id=net0,ifname=tap$id,script=no,downscript=no -nographic"
    qemuparams="$stdparams -device e1000,netdev=net0,mac=$mac -cpu qemu64 -hda"
    qemu_cmd="qemu-system-x86_64"
    kernel_params=""
    waitstring="Starting shell ..."
    mount_cmd="fs-nfs3"
}

#####################################################################################################################
# TestframeworkCFG_GEN_load_network_cfg()
# ----------------------------------------------------------
# This script contains the network configuration for the virtual network (needs to be sourced)
# 
#####################################################################################################################
TestframeworkCFG_GEN_load_network_cfg()
{
    # Load the procet specific parameters
    TestframeworkCFG_PRJ_load_network_cfg

    # If the maximum number of machines has not been set, set it to 12
    if [ -z $max_machines ]; then 
        max_machines=12
    fi
    # If the start_id of the machines has not been set, set it to 10
    if [ -z $start_id ]; then 
        start_id=10
    fi
    # If the base IP address of the VMs (IP of a machine is made up from this and its ID) has not been set, set it to "192.168.111"
    if [ -z $ip_base ]; then 
        ip_base="192.168.111"
    fi

    # Name of Docker network used for Docker container<->qemu VM communication
    docker_network_name="com-test-net"
    # Name of Docker image for Scapy network analysis containers
    scapy_docker_image="scapy"
    # Name of the network bridge to be used
    bridge_if="br0"
    # IP address of the network bridge
    bridge_addr="$ip_base.1/24" 
    # Broadcast address of the network bridge
    bridge_broadcast_addr="$ip_base.255"
    # MAC address of the network bridge
    bridge_mac_addr="5e:5e:c9:a7:21:55"
    # IP address of tap0
    tap0_addr="$ip_base.1"
    # Netmask of tap0
    tap0_netmask="255.255.255.0"
    # Base MAC address of the VMs (MAC of a machine is made up from this and its ID)
    mac_base="52:54:00:12:34"
}
#####################################################################################################################
