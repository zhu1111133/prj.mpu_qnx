#!/bin/bash

#********************************************************************************************************************
#*                                                                                                                  *
#* COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                *
#* The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
#* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
#* All rights reserved in the event of the grant of a patent, utility model or design.                              *
#*                                                                                                                  *
#********************************************************************************************************************

#####################################################################################################################
# do_build_test.sh
# ----------------------------------------------------------
# Script that can be used to build and/or execute single or multiple tests in the COM function cluster
# 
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
    -n <TEST_NAME>  TEST_NAME = which test shall be built  
    -t <TEST_TYPE>  TEST_TYPE = which test-type shall be built. 
                    Possibilites:
                        CT
                        INT
                        UT
                        INT_PIPC
    
Build operations are:
    build           Build test/s only
    run             Run test/s only
    clean           Clean _bin & _build folders
                    WARNING: This command ignores the \"-t\" and \"-n\" flags!
   
If no build operation is specified then build is performed and test is run.
"
    exit 0
}

#####################################################################################################################
# build_function()
# ----------------------------------------------------------
# For building tests
#####################################################################################################################
build_function()
{
    source activate.sh  # Activate conan environment to have all needed env variables set
    # build dir by default shall be _build
    if [ ! -d _build ]
    then
        mkdir _build
    fi

    cd _build
    
    if [ -e "CMakeCache.txt" ]
    then
        rm CMakeCache.txt # normally not required after a conan install command but for a build from scratch required
    fi
    
    cmake .. -DCMAKE_TOOLCHAIN_FILE=$CONAN_CMAKE_TOOLCHAIN_FILE

    # Build everything or a single target, prefer name over type
    BUILD_CMAKE_BUILDOPTIONS=""
    if [ ! -z "$test_name_filter" ]
    then
        BUILD_CMAKE_BUILDOPTIONS="--target $test_name_filter"
    elif [ ! -z "$test_type_filter" ]
    then
        BUILD_CMAKE_BUILDOPTIONS="--target VRTE_$test_type_filter"
    fi
    
    cmake --build . ${BUILD_CMAKE_BUILDOPTIONS} --parallel -j 4
    cmake --install .
    source ../deactivate.sh
}

#####################################################################################################################
# run_function()
# ----------------------------------------------------------
# For running tests
#####################################################################################################################
run_function()
{
    cd _build
    
    
    if [ ! -z "$test_name_filter" ]
    then
        RUN_TARGET="$test_name_filter"
    elif [ ! -z "$test_type_filter" ]
    then
        RUN_TARGET="_$test_type_filter"
    fi

    ctest -T Test -R ${RUN_TARGET} --verbose -O CTestConsole.log
}
#####################################################################################################################
# main()
#####################################################################################################################
    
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
        # Set the "test_type_filter" used by CMake
        t)
            test_type_filter=$(echo ${OPTARG^^})
            ;;
    esac
done

# Remove options processed by the getopts from the parameters list
shift $((OPTIND -1))
        
# Parse the build options
case "$@" in
    # Clean all
    "clean" )
        echo "Performing clean: removing the build output, binaries and test artefacts"
        # Remove all folders containing build output
        rm -rf _bin
        rm -rf _build
        rm -rf _testing
        exit 0
        ;;
    # build
    "build" )
        # Call the build function
        build_function
        ;;
    "run" )
        # Call the run function
        run_function
        ;; 
    "" )
        # Call the build function as default if no argument passed
        build_function
        run_function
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
