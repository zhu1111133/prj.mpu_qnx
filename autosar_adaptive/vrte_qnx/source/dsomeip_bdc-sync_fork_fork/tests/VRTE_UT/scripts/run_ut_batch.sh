#!/bin/sh
# **********************************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# *
# **********************************************************************************************************************

RESULT_FILE=${1}_reports
ut_error_cnt=0
ut_fail_cnt=0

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

# Execute binary and generate the xml reports named after the binary.
UTExecHelper() {
    local Helper_utName=$1
    local Helper_utPath=$2/$1
    local Helper_reportPath=$1_report.xml

    chmod a+x $Helper_utPath
    logger $Helper_utName
    # If QNX, inject the liballocook_ut.so, to be extended for Linux later.
    if [ $(uname) == "QNX" ]; then
        export LD_PRELOAD=/opt/vrte/lib/liballochook_ut.so
    fi
    # Add --gtest_shuffle and --gtest_repeat=20 here to randomize UT order
    $Helper_utPath --gtest_output="xml:$Helper_reportPath" >> $RESULT_FILE 2>&1
    local exitCode=$?
    unset LD_PRELOAD # ok to unset even if not set i.e. on Linux
    if [ ! -f $Helper_reportPath ]
    then
        ErrLog=$($Helper_utPath --gtest_output="xml:$Helper_reportPath" 2>&1)
        GenUTCrashRep $Helper_utName $exitCode $Helper_reportPath "$ErrLog"
        echo "  ERROR: Unit test execution failed ($exitCode)!"
        ut_error_cnt=$((ut_error_cnt+1))
    elif [ $exitCode -gt 0 ]
    then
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
