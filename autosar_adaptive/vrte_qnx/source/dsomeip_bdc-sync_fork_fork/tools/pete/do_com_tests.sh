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
    echo "Build and run tests for COM

Usage: ${0##*/} {options} {build_operation}

Options are:
    -h              Display this help message and exit  
    -n <TEST_NAME>  TEST_NAME = which test shall be run  
    -t <TEST_TYPE>  TEST_TYPE = which test-type shall be run. 
                    Possibilites:
                        VRTE_CT
                        VRTE_DSOMEIP_INT
                        VRTE_INT
                        VRTE_ST
                        VRTE_UT
    -x <HW>         HW = Target hardware. Possibilities
                    HW = vm_x86_64
                    HW = xavier (builds aarch64 binaries)
                    HW = vcup (builds aarch64 binaries)
    -v              Make the output verbose  
    -l <TEST_NAME>  Launches targets on which <TEST_NAME> is deployed
                    <TEST_NAME> can then be executed manually.
    -m              Number of machines to be launched (with launch_vm)
    -w              Number of windows per machine to be launched (with launch_vm)
    -L <LOG_LEVEL>  LOG_LEVEL = which log level (someip_domain_gateway and service_discovery_manager) shall be run. 
                    Default is verbose level.
                    Possibilites:
                        fatal
                        error
                        warn
                        info
                        debug
                        verbose
    -c              Collect runtime logs
                    Support: VRTE_INT, VRTE_DSOMEIP_INT tests
    
Build operations are:
    build                 Build test only
    run                   Run test only
    clean                 Clean all build and run artefacts.
                          Essentially this will remove the working folder for this script.
                          WARNING: This command ignores the \"-t\" and \"-n\" flags!

    clean_vm              Removes the files of the VM
    debug                 Prepares VSCode for debugging
    launch_vm             Launches a number of (m) machines with (w) windows 
                          Default (no m/w given): 2 machines, 4 windows
    kill_vm               Kills all xterm and qemu processes (use with care)

    build_scapy_image     Create Docker image with Scapy and pytest for DSOMEIP tests (enabled if DO_SCAPY_TESTS=true)
    init_docker_network   Create Docker network and bridge interface used also by QEMU machines (NEEDED and enabled if DO_SCAPY_TESTS=true)
    clean_docker_network  Clean Docker network (enabled if DO_SCAPY_TESTS=true)
   
If no build operation is specified then build is performed and test is run.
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
    # Current folder
    CUR_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" >/dev/null 2>&1 && pwd )" 
    # Path to the test framework configuration file
    test_framework_cfg_dir="$CUR_DIR" 
    . $test_framework_cfg_dir/test_framework_cfg.sh 
    # Call the framework configuration
    TestframeworkCFG_PRJ_setup_variables
    TestframeworkCFG_GEN_load_network_cfg
        
    # Set default values for user input options:
    # Flag to print out 'verbose' --> 0
    verbose=0    
    # Surpress too much output to terminal (deactivate with 'verbose' option)
    term_output="null"    
    # Initial value for the test name/type filter
    test_name_filter=$test_name_filter_init_val
    test_type_filter=$test_name_filter_init_val
    
    build_type="RelWithDebInfo"

    # Start a VM
    launch_vm_machines=2
    launch_vm_windows=4
    launch_test=""

    # Default log level
    loglevel="verbose"
    # Default collect log flag
    logcollect=false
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
    COMMONTOOLS_search_and_set_loglevel $loglevel
    if [ $? -ne 0 ]; then
        COMMONTOOLS_error_exit "Selected loglevel \"$loglevel\" is not supported!"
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
    # Call init_tools.sh from the repo's dependencies to get the correct RB_QNX_HOME
    # HINT: init_tools.sh can only be called when PWD is the repo's root folder...
    cd $root_folder
    source ./activate.sh
    mkdir _build
    cd _build
    cmake .. -DCMAKE_TOOLCHAIN_FILE=$CONAN_CMAKE_TOOLCHAIN_FILE
    if [ $? -ne 0 ]; then
        COMMONTOOLS_error_exit "Configure failed!"
    fi

    # Build everything or a single target, prefer name over type
    BUILD_CMAKE_BUILDOPTIONS=""
    if [ ! -z "$test_name_filter" ]
    then
        BUILD_CMAKE_BUILDOPTIONS="--target $test_name_filter"
    elif [ ! -z "$test_type_filter" ]
    then
        BUILD_CMAKE_BUILDOPTIONS="--target $test_type_filter"
    fi
    cmake --build . -j 4 ${BUILD_CMAKE_BUILDOPTIONS}
    if [ $? -ne 0 ]; then
        COMMONTOOLS_error_exit "Build failed!"
    fi

    # Installation of test files follow, because the test framework relies on certain conventions for test
    # locations.
    # HINT: Cannot use VRTEB for installing a component, because it's using the build mode with --target install

    # Install everything or a single target (aka CMake COMPONENT)
    cd $root_folder
    INSTALL_PATH="$build_dir/cmake_install.cmake"
    if [ ! -z "$test_name_filter" ]
    then
        cmake -DCOMPONENT=$test_name_filter -DCMAKE_INSTALL_PREFIX=$install_dir -P $INSTALL_PATH
    else
        if [ ! -z "$test_type_filter" ]
        then
            if [[ $test_type_filter == VRTE_DSOMEIP_INT ]]
            then
                INSTALL_PATH="$build_dir/tests/VRTE_DSOMEIP_INT/cmake_install.cmake"
            elif [[ $test_type_filter == VRTE_INT ]]
            then
                INSTALL_PATH="$build_dir/tests/VRTE_INT/cmake_install.cmake"
            elif [[ $test_type_filter == VRTE_UT ]]
            then
                INSTALL_PATH="$build_dir/tests/VRTE_UT/cmake_install.cmake"
            elif [[ $test_type_filter == VRTE_CT ]]
            then
                INSTALL_PATH="$build_dir/tests/VRTE_CT/cmake_install.cmake"
            fi
        fi
        cmake -DCMAKE_INSTALL_PREFIX=$install_dir -P $INSTALL_PATH
    fi
    if [ $? -ne 0 ]; then
        COMMONTOOLS_error_exit "Install failed!"
    fi

    # If we have an INT test, we also need to install the binaries
    if [[ $test_name_filter == IT_* ]] \
        || [[ $test_type_filter == VRTE_INT ]] \
        || [[ $test_type_filter == VRTE_DSOMEIP_INT ]]
    then
        cmake -DCOMPONENT=rb_com_bin -DCMAKE_INSTALL_PREFIX=$install_dir -P $build_dir/cmake_install.cmake
        if [ $? -ne 0 ]; then
            COMMONTOOLS_error_exit "Install failed!"
        fi
    fi

    source ./deactivate.sh
}

#####################################################################################################################
# run_function()
# ----------------------------------------------------------
# For running tests
#####################################################################################################################
run_function()
{
    if [ "$do_scapy_tests" = "true" ]; then
        kill_docker_containers
        tools/docker/dockerfiles/scapy/build_scapy.sh
    fi

    # Create the test array
    COMMONTOOLS_create_test_array
    # Put back previous string in build_vrteb.sh
    if [ ${logcollect} = true ] ; then
        $do_tests_filename -c -v $verbose -x $target_hw "${test_array[@]}"
    else
        $do_tests_filename -v $verbose -x $target_hw "${test_array[@]}"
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
# main()
#####################################################################################################################
    
# Setup Variables
setup_global_vars
    
# Parse the short-form arguments
while getopts "hn:vt:x:m:w:l:L:c" opt; do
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
            test_type_filter=$(echo ${OPTARG^^})
            ;;
        # Target hw
        x)
            target_hw=$OPTARG
            ;;
        # Number of machines to be launched (with launch_vm)
        m)
            launch_vm_machines=$OPTARG
            ;;
        # Number of windows per machine to be launched (with launch_vm)
        w)
            launch_vm_windows=$OPTARG
            ;;
        l)
            launch_test=$OPTARG
            $launch_test_manually_filename $launch_test
            exit 0
            ;;
        # Log level of someip_domain_gateway and service_discovery_manager
        L)
            loglevel=$OPTARG
            ;;
        # Collect runtime logs
        c)
            logcollect=true
            ;;
    esac
done

# Check the parameters
check_parameters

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
        # Call the run function
        run_function
        ;;       
    # build + run
    "" )
        # Call the build function
        build_function
        # Call the run function
        run_function
        ;; 
    # debug
    "debug" )
        if [ "$test_name_filter" == "$test_name_filter_init_val" ]; then
            COMMONTOOLS_error_exit "No test to debug specified"
        fi
        $debug_with_vscode_filename $test_name_filter    
        ;;
    # launch_vm
    "launch_vm" )
        # Call script to start qemu
        # echo "launch_vm_machines=$launch_vm_machines"
        # exit 0
        $qemu_start_filename -n $launch_vm_machines -w $launch_vm_windows
        ;;
    # kill_vm
    "kill_vm" )
        # like "nuke"
        echo "Nuking open SSH and QEMU sessions!!"
        pgrep -x xterm | xargs kill &> /dev/null
        pgrep qemu | xargs kill &> /dev/null
        pgrep -x tmux | xargs kill &> /dev/null
        pgrep -x ssh | xargs kill &> /dev/null
        if [ "$do_scapy_tests" = "true" ]; then
            kill_docker_containers
        fi
        exit 0
        ;;
    #### FUNCTIONS NOT DISPLAYED IN HELP MESSAGE ####
    # Kill all associated processes
    "nuke" )
        echo "Nuking open SSH and QEMU sessions!!"
        pgrep -x xterm | xargs kill &> /dev/null
        pgrep qemu | xargs kill &> /dev/null
        pgrep -x tmux | xargs kill &> /dev/null
        pgrep -x ssh | xargs kill &> /dev/null
        if [ "$do_scapy_tests" = "true" ]; then
            kill_docker_containers
        fi
        exit 0
        ;;
    "build_scapy_image" )
        if [ "$do_scapy_tests" = "true" ]; then
            echo "Build Scapy Docker image: ${scapy_docker_image}."
            # Ensure Scapy Docker image is available
            tools/docker/dockerfiles/scapy/build_scapy.sh
            exit 0
        else
            echo "do_scapy_tests not enabled in test_framework/test_framework_cfg_general.sh"
            exit 1
        fi
        ;;
    "init_docker_network" )
        if [ "$do_scapy_tests" = "true" ]; then
            echo "Clean and recreate Docker network: ${docker_network_name}."
            docker network rm "${docker_network_name}"
            tools/docker/scripts/docker_network.sh
            exit 0
        else
            echo "do_scapy_tests not enabled in test_framework/test_framework_cfg_general.sh"
            exit 1
        fi
        ;;
    "clean_docker_network" )
        if [ "$do_scapy_tests" = "true" ]; then
            echo "Clean Docker network: ${docker_network_name}."
            docker network rm "${docker_network_name}"
            exit 0
        else
            echo "do_scapy_tests not enabled in test_framework/test_framework_cfg_general.sh"
            exit 1
        fi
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
