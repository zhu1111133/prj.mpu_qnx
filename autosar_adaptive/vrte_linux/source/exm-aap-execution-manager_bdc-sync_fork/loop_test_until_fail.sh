#!/usr/bin/env bash

# usage: run this scripts with the usual parameters as with do_exm_tests.sh
# except the run or build keyword.
# e.g. ./loop_test_until_fail.sh -D INFO -O DEBUG -o QNX -n func_group_tests
# This script will do the build once and then run in loop until fails.

number_of_runs=0

# check for the run/build argument
for arg in `echo $@`
do
    if [ $arg == "build" -o $arg == "run" ]
    then
        echo "Please run the script without the build or run keyword"
        exit
    fi 
done

# build
./do_exm_tests.sh clean
echo "Running build..."
./do_exm_tests.sh $@ build &> logfile.log
if grep -q "RESULT=FAIL" logfile.log; then
    echo "Build failed. Please check logfile.log for more details."
    exit
fi

# run
while true
do
    let "number_of_runs++"
    ./do_exm_tests.sh $@ run &> logfile.log 
    # If the logfile contains an error, exit the script
    if grep -q "RESULT=FAIL" logfile.log; then
        clear
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo "                                                      ======================================================="
        echo "                                                      |                                                      |"
        echo "                                                      |                                                      |"
        echo "                                                      |  TEST FAILED! See logfile.log for more information   |"
        echo "                                                      |                                                      |"
        echo "                                                      |                                                      |"
        echo "                                                      ======================================================="
        echo "                                                         Number of test runs until failure: "
        echo "                                                         $number_of_runs              "
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
        echo ""
    
    
        exit    
    else        
        echo ""
        echo "TEST RUNS COMPLETED: $number_of_runs"
        echo ""
    fi    
done
