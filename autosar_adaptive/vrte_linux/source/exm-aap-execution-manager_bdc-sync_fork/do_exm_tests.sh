#!/bin/bash -e
#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================


show_help()
{
    echo "Build and run tests of the $component_name component.

Usage: ${0##*/} {options} {build_operation}

Options are:
    -h              Display this help and exit.
    -o target_os    Suported OS - ${supported_os[@]}.
    -w target_hw    Suported HW - ${supported_hw[@]}.
    -t test_type    only execute tests that belongs to a particular test type.
    -n test_name    only execute tests that have a particular test name.
    -e              \"early exit\" (with error code) when build or run error is detected.
                    When this option is active the script will stop and exit immediately
                    after an build or run error is detected.
    -d              Allow running in Cloudia container environment. Requires modifications of IP address and port, as well as adjusting startup and shutdown.
    -E              Will run the test only if it has previously failed or has not been executed
    -D debug_level  Supported levels:
                        NONE
                        ERROR
                        WARNING
                        INFO
                        DEBUG
                    The debug_level may be specified in upper or lower case and
                    abbreviations are acceptable, for example -Dw or -D Err.
    -B              Build type. Possible values: RELEASE (default), DEBUG, COVERAGE.
    -C              Configuration type. Possible values: ECUCFG (default), MANUAL
    -L              Supported logger. Possible values: ARALOG (default), PRINTF, SLOGGER
    -A              Supported Autosar versions. Possible values: R1810 (default), R1911, R2011
If no target_os is specified, ${supported_os[0]} will be used.
If no target_hw is specified, ${supported_hw[0]} will be used.
If no test_type and no test_name is specified, all tests will be executed.
If no debug_level is specified NONE will be used.

Build operations are:
    clean           Clean all build and run artefacts.
                    Essentially this will remove the working folder for this script.
                    WARNING: This command ignores the \"-t\" and \"-n\" flags!
    clean_vm        Clean all saved virtual machines images.
                    Please note that those images will be created on the fly
                    (if they don't exist) whenever the run operation is performed.
                    WARNING: This command ignores the \"-o\" and \"-w\" flags!.
    clean_cov       Clean the coverage files
    build           Build all needed artefacts.
    run             Run all requested tests incl. preparation.
If no build operation is specified then build, prepare and run (in that order) is performed.
Note that to produce coverage data the -C option must be given for both build and run."
}

if [ "$1" == "clean" ] ; then
    echo "Performing clean: removing the $PWD/_test_bin_* and $PWD/_test_build_* folders."
    rm -rf "$PWD/_test_bin_qnx_x86_64"
    rm -rf "$PWD/_test_build_qnx_x86_64"
    rm -rf "$PWD/_test_bin_qnx_aarch64"
    rm -rf "$PWD/_test_build_qnx_aarch64"
    exit 0
elif [ "$1" == "-h" ] ; then
    echo "printing help"
    show_help
    exit 0
fi


#sleep 0.5

#set the component name to be used by the test framework
component_name="ExM"

# instructions on how to run the test itself
std_test_run_instr='./rb-exmd -t 50000'


#############################################################################################################
# "Google Test" based test configuration
#############################################################################################################
    gtest_test_run_instr='./gtest_$test_name'       

# this function should adjust the definition of the following dependencies
# (based on \$test_type and/or \$test_name)
adjust_test_instructions()
{
    if [ "$test_type" = 'VRTE_CT' ] || [ "$test_type" = 'VRTE_UT' ]
        then
        # "Google Test" based config
        # we don't need test_dep_names and test_dep_build_instr --> so set to an empty array
        test_dep_names=()
        test_dep_build_instr=()
        test_run_instr=`eval echo $gtest_test_run_instr`
   else
        test_dep_names=()
        test_dep_build_instr=()
        test_run_instr=$std_test_run_instr
    fi
}

#############################################################################################################
# default test configuration
#############################################################################################################
# copy array by "quoted @ expansion" (see: https://www.linuxjournal.com/content/bash-arrays)
test_dep_names=()
test_dep_build_instr=()
test_run_instr=$std_test_run_instr

# path to the folder where test framework resides
test_framework_path="$PWD/test_framework"

# source do_tests.sh script, i.e. transfer control to the test framework
. $test_framework_path/do_tests.sh

#############################################################################################################
