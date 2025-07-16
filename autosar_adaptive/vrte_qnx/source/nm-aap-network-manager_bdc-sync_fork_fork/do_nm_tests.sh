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
# do_com_tests.sh
# ----------------------------------------------------------
# Script that can be used to build and/or execute single or multiple tests in the COM function cluster
# 
# Calls the scripts:
# do_build      builds the test(s)
# do_tests.sh   runs the test(s)
#
# Arguments:
# See show_help() function 
#
#####################################################################################################################

#####################################################################################################################
# show_help()
# ----------------------------------------------------------
# Displays the options the user has in this script
#####################################################################################################################
show_help()
{
    echo "Build and run tests for Network Manager

Usage: ${0##*/} {options} {build_operation}

Options are:
    -h              Display this help message and exit  
    -n <TEST_NAME>  TEST_NAME = which test shall be built/run  
    -t <TEST_TYPE>  TEST_TYPE = which test-type shall be built/run. 
                    Possibilites:
                        VRTE_UT
    -x <HW>         HW = Target hardware. Possibilities
                    HW = vm_x86_64
                    HW = xavier (builds aarch64 binaries)
                    HW = vcup (builds aarch64 binaries)
    -v              Make the output verbose  
    
Build operations are:
    build           Build test only
    run             Run test only
    clean           Clean all build and run artefacts.
                    Essentially this will remove the working folder for this script.
                    WARNING: This command ignores the \"-t\" and \"-n\" flags!
    clean_vm        Removes the files of the VM
   
If no build operation is specified then build is performed and test is run.
"
    exit 0
}

#####################################################################################################################
# Skript is in usage
#####################################################################################################################

export DO_NM_TESTING_BOOL="TRUE"

#####################################################################################################################
# setup_global_vars()
# ----------------------------------------------------------
# Sets up all necessary variables and paths which are to be used
#####################################################################################################################
setup_global_vars()
{
    # Current folder
    CUR_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" >/dev/null 2>&1 && pwd )" 
    # Path to the test framework configuration file
    test_framework_cfg_dir="$CUR_DIR" 
    . $test_framework_cfg_dir/test_framework_cfg.sh 
    # Call the framework configuration
    TestframeworkCFG_PRJ_setup_variables
        
    # Set default values for user input options:
    # Flag to print out 'verbose' --> 0
    verbose=0    
    # Surpress too much output to terminal (deactivate with 'verbose' option)
    term_output="null"    
    # Initial value for the test name/type filter
    test_name_filter=$test_name_filter_init_val
    test_type_filter=$test_name_filter_init_val
}

#####################################################################################################################
# check_parameters()
# ----------------------------------------------------------
# Makes sure that the selected parameters by the user are correct
#####################################################################################################################
check_parameters()
{
    COMMONTOOLS_search_and_set_hw $target_hw
    if [ $? -ne 0 ]; then
        COMMONTOOLS_error_exit "Selected Hardware \"$target_hw\" is not supported!"
    fi

    TestframeworkCFG_GEN_setup_BuildAndInstall_folders
}

#####################################################################################################################
# build_function()
# ----------------------------------------------------------
# For building tests
#####################################################################################################################
build_function()
{
    export ADDITIONAL_BUILD_CMAKE_GENOPTIONS="-Duse_local_generator_templates=ON -DTEST_TYPE=$test_type_filter -DTEST_NAME=$test_name_filter"
    # Call the build script in the test-framework
    $root_folder/do_build_qnx.sh "qnx_x86_64"
    local build_result=$?

    ###############
    # Put back previous string in build_vrteb.sh
    sed -i s/"$replacement_string"/"$original_string"/g $root_folder/build_vrteb.sh
    ###############

    if [ $build_result -ne 0 ]; then
        COMMONTOOLS_error_exit "Build failed!"
    fi
}

#####################################################################################################################
# main()
#####################################################################################################################
    
# Setup Variables
setup_global_vars
    
# Parse the short-form arguments
while getopts "hn:vt:x:" opt; do
    case $opt in
        # Display help message for user
        h)
            show_help
            exit 0
            ;;
        # Select a specific test
        n)  
            # Set the "test_name_filter" used by CMake
            test_name_filter=$(echo $OPTARG)
            ;;
        # Verbose option: Output everything to console
        v)
            verbose=1
            term_output="tty"
            ;;
        # Set the "test_type_filter" used by CMake
        t)
            #export is needed or else test_type_filter is not vilsible in TestframeworkCFG_PRJ_predeploy_cfg() function
            export test_type_filter=$(echo ${OPTARG^^})
            ;;
        # Target hw
        x)
            target_hw=$OPTARG
            ;;
    esac
done

# Check the parameters
check_parameters

# Create the test array
COMMONTOOLS_create_test_array

# Remove options processed by the getopts from the parameters list
shift $((OPTIND -1))
        
# Parse the build options
case "$@" in
    # Clean all
    "clean" )
        echo "Performing clean: removing the build output, binaries and test artefacts"
        # Remove all folders containing build output
        for d in */ ; do
            if [ "${d:0:5}" == "_bin_" ] || [ "${d:0:7}" == "_build_" ];  then
                rm -rf $root_folder/"$d"
            fi
        done
        # Remove the test installation folder 
        rm -rf $test_install_foldername_dir
        exit 0
        ;;
    # Clean VM
    "clean_vm" )
        echo "Performing clean: removing the virtual machine files"
        # Remove the test installation folder 
        TestframeworkCFG_GEN_setup_QEMU
        rm -rf $vm_base_path
        exit 0
        ;;
    # Build
    "build" )
        # Call the build function
        build_function
	;;
    # Run
    "run" )
        # Call script to execute the tests
        $do_tests_filename -v $verbose -x $target_hw "${test_array[@]}"
        ;;       
    # build + run
    "" )
        # Generate files from arxml
        # vrte_gen_file_array=("comapi")
        # COMMONTOOLS_generate_files_from_arxml "${vrte_gen_file_array[@]}"
        # Build someip_domain_gateway
        #$build_someip_domain_gateway_filename -x $target_hw
        # Call the build script in the test-framework
        $do_build_filename -x $target_hw -v $verbose -n $test_name_filter -t $test_type_filter
        # Call script to execute the tests
        $do_tests_filename -v $verbose -x $target_hw "${test_array[@]}"
        ;; 
    #### FUNCTIONS NOT DISPLAYED IN HELP MESSAGE ####
    # Kill all associated processes
    "nuke" )
        echo "Nuking open SSH and QEMU sessions!!"
        pgrep -x xterm | xargs kill &> /dev/null
        pgrep qemu | xargs kill &> /dev/null
        pgrep -x tmux | xargs kill &> /dev/null
        pgrep -x ssh | xargs kill &> /dev/null
        
        exit 0
        ;;  
    # Convert CR/LF to UNIX format for test-framework files
    "dos2unix" )
        # Check if dos2unix is installed and if not, install it
        COMMONTOOLS_check_if_tool_installed "dos2unix"
        # Convert files to UNIX EOL format
        find $test_framework_dir -type f -print0 | xargs -0 dos2unix &>/dev/null
        exit 0
        ;;
    # Default (error) case
    * )
        echo "The \"$@\" is not a supported build operation!"
        echo ""
        show_help
        exit 4
        ;;
esac

#####################################################################################################################
