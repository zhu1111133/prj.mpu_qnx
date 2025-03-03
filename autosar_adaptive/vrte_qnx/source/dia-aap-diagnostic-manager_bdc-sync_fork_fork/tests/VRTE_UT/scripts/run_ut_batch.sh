#!/bin/sh
# @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

RESULT_FILE=${1}_reports
ut_error_cnt=0
ut_fail_cnt=0

# set the sleep time and the max iterations for the test execution. Use a small sleep time as long as there are only few parallel processes.
sleep_time=0.04
max_iterations=3000

# Helper functions definition
# Logs onto the console to view the live progress and also the result file
logger() {
    echo "${*}"
    echo "${*}" >> $RESULT_FILE
}

# Generate the UT xml files for failed execution
GenUTCrashRep() {
    local Crash_ut_name=$1
    local Crash_exitCode=$2
    local Crash_reportPath=$3
    local Crash_ErrLog=$4
    local Crash_repTimeStmp=$(date '+%Y-%M-%dT%H:%M:%S')

    # report format from
    # 1. http://rb-vrte-git.bosch.com/integration/automatic_testing/juinit_report_generator/blob/master/junit.py
    # 2. https://github.com/kyrus/python-junit-xml
    # since it is generated within qemu python does not exist, replicated with shell script

    cat >$Crash_reportPath <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<testsuites>
    <testsuite name="${Crash_ut_name}Tests" failures="1" tests="1" timestamp="${Crash_repTimeStmp}">
        <testcase name="${Crash_ut_name}">
            <failure message="${Crash_ut_name} failed" type="failure"/>
            <system-err>GTestReport for ${Crash_ut_name} was not created. Unit test exited with code ${Crash_exitCode}.&#xA;ErrLog says: <![CDATA[${Crash_ErrLog}]]>&#xA;<font color = 'red'>For consolidated error log of all the test cases - look at <b>_quality_qnx_architecture/UTReports/function-cluster-unittest_reports.txt</b></font>
            </system-err>
            <!--<system-out>I am stdout! Use me later:-)
            </system-out>-->
        </testcase>
    </testsuite>
</testsuites>
EOF
}

# helper function to timeout UT that does not terminate
WaitForUtProcessWithTimeout() {
  # wait max. 2min for the test to finish
  i=0
  while [ $i -lt $max_iterations ]
  do
    kill -0 "$1" 2>/dev/null
    if [ $? -ne 0 ]
      then
        return 0
      fi
    sleep $sleep_time
    i=$(( $i + 1 ))
  done
  kill -9 "$1" 2>/dev/null
  return 1
}

# Execute binary and generate the xml reports named after the binary.
UTExecHelper() {
    local Helper_utName=$1
    local Helper_utPath=$2/$1
    local Helper_reportPath=$1_report.xml
    chmod a+x $Helper_utPath
    logger $Helper_utName
    $Helper_utPath --gtest_output="xml:$Helper_reportPath"  >> $RESULT_FILE 2>&1 &
    local exitCode=$?
    local utPid=$!
    WaitForUtProcessWithTimeout "$utPid"
    if [ $? -ne 0 ]
    then
        echo "  TIMEOUT: ($Helper_utName) unit test did not terminate!"
        ut_fail_cnt=$((ut_fail_cnt+1))
    elif [ ! -f $Helper_reportPath ]
    then
        ErrLog=$($Helper_utPath --gtest_output="xml:$Helper_reportPath" 2>&1)
        GenUTCrashRep $Helper_utName $exitCode $Helper_reportPath "$ErrLog"
        echo "  ERROR: Unit test execution failed ($exitCode)! - Check $RESULT_FILE on target!"
        ut_error_cnt=$((ut_error_cnt+1))
    else
        grep -q -e 'failures="[^0][0-9]*"' $Helper_reportPath
        fail=$?
        if [ $fail -eq 0 ]
        then
            echo "  FAILED: Unit test did not pass! - Check _ut/UTReports/function-cluster-unittest_reports.txt"
            ut_fail_cnt=$((ut_fail_cnt+1))
        fi
    fi
}

# Execute the UTs
utdir=".."

ALL_TEST_START=$(date +%s)
# Source UT batch file "${1}" which contains to be run UTs in environment variable "uts".
. "../../${1}"
for ut in $uts
do
    UTExecHelper "$ut" "$utdir"
done

'''
The following code can be executed instead of the 4 lines above, if certain UTs shall be run
several times, e.g. to check for sporadic failures.
The "break" can be activated, if only one failure shall be examined. If one would like to get
an impression how often a test fails, the "break" can be de-activated to ensure that the tests are
not stopped after the first failure.
Note that this code (for whatever reason) only runs several times under QNX. Under Linux it only
ran once in the pipeline. If stress tests are required under Linux, this needs to be repaired
or done differently.
for loop_index in {1} # {1,2}  run twice over all tests
do
    for ut in $uts
    do
        UTExecHelper "$ut" "$utdir"
        # if [[ $ut == *"dia_coreplugin_dem_base_UT_BinUt_UTDemEngineManager_UT"* ]]
        if [[ $ut == *"dia_ukernel_UT"* ]]
        then
            # loop 120 times (or 400 times) over the relevant tests which sporadically failed and which need to be examined
            for loop_index2 in {1,2,3,4,5,6} #,7,8,9,10,11,12,13,14,15,16,17,18,19,20}
            do
                for loop_index3 in {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20}
                do
                    UTExecHelper "$ut" "$utdir"
                    if [ $ut_fail_cnt -ne 0 ]
                    then
                        logger "break loop after at least one inner failed test"
                        # break  # break is sensible, if we search for a segmenation fault
                    fi
                done			
                if [ $ut_fail_cnt -ne 0 ]
                then
                    logger "break loop after at least one inner failed test"
                    # break  # break is sensible, if we search for a segmenation fault
                fi
            done			
        fi
    done
    if [ $ut_fail_cnt -ne 0 ]
    then
        logger "break loop after at least one failed test"
        # break  # break is sensible, if we search for a segmenation fault
    fi
done
'''

ALL_TEST_END=$(date +%s)
echo ""
logger "${1} execution time: $((ALL_TEST_END - ALL_TEST_START))s"
echo ""
if [ $ut_fail_cnt -eq 0 ] && [ $ut_error_cnt -eq 0 ]
then
    logger "SUCCESS"
    echo ""
fi
if [ $ut_fail_cnt -ne 0 ]
then
    logger "FAILED: $ut_fail_cnt unit tests did not pass!"
    echo ""
fi
if [ $ut_error_cnt -ne 0 ]
then
    logger "ERROR:  $ut_error_cnt unit tests failed to execute!"
    echo ""
    echo "done" > ${1}_done
    return 1
fi
echo "done" > ${1}_done
