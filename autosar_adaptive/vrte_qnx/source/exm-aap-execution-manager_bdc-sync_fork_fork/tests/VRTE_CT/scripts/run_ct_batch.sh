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
ct_error_cnt=0
ct_fail_cnt=0

# Helper functions definition
# Logs onto the console to view the live progress and also the result file
logger() {
    echo "${*}"
    echo "${*}" >> $RESULT_FILE
}

# Generate the CT xml files for failed execution
GenCTCrashRep() {
    local Crash_ct_name=$1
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
    <testsuite name="${Crash_ct_name}Tests" failures="1" tests="1" timestamp="${Crash_repTimeStmp}">
        <testcase name="${Crash_ct_name}">
            <failure message="${Crash_ct_name} failed" type="failure"/>
            <system-err>GTestReport for ${Crash_ct_name} was not created. Component test exited with code ${Crash_exitCode}.&#xA;ErrLog says: <![CDATA[${Crash_ErrLog}]]>&#xA;<font color = 'red'>For consolidated error log of all the test cases - look at <b>_quality_qnx_architecture/UTReports/function-cluster-unittest_reports.txt</b></font>
            </system-err>
            <!--<system-out>I am stdout! Use me later:-)
            </system-out>-->
        </testcase>
    </testsuite>
</testsuites>
EOF
}

# Execute binary and generate the xml reports named after the binary.
CTExecHelper() {
    local Helper_ctName=$1
    local Helper_ctPath=$2/$1
    local Helper_reportPath=$1_report.xml

    chmod a+x $Helper_ctPath
    logger $Helper_ctName
    $Helper_ctPath --gtest_output="xml:$Helper_reportPath"  >> $RESULT_FILE 2>&1
    local exitCode=$?
    if [ ! -f $Helper_reportPath ]
    then
        ErrLog=$($Helper_ctPath --gtest_output="xml:$Helper_reportPath" 2>&1)
        GenCTCrashRep $Helper_ctName $exitCode $Helper_reportPath "$ErrLog"
        echo "  ERROR: Component test execution failed $Helper_ctName ($exitCode)! - Check $RESULT_FILE on target!"
        ct_error_cnt=$((ct_error_cnt+1))
    elif [ $exitCode -gt 0 ]
    then
        grep -q -e 'failures="[^0][0-9]*"' $Helper_reportPath
        fail=$?
        if [ $fail -eq 0 ]
        then
            echo "  FAILED: Component test $Helper_ctName did not pass! - Check _ct/_test_reports/ct_reports/function-cluster-comptest_reports.txt"
            ct_fail_cnt=$((ct_fail_cnt+1))
        fi
    fi
}

# Execute the CTs
ctdir=".."

ALL_TEST_START=$(date +%s)
# Source CT batch file "${1}" which contains to be run CTs in environment variable "cts".
. "../../${1}"
for VRTE_CT in $cts
do
    CTExecHelper "$VRTE_CT" "$ctdir"
done
ALL_TEST_END=$(date +%s)
echo ""
logger "${1} execution time: $((ALL_TEST_END - ALL_TEST_START))s"
echo ""
if [ $ct_fail_cnt -eq 0 ] && [ $ct_error_cnt -eq 0 ]
then
    logger "SUCCESS"
    echo ""
fi
if [ $ct_fail_cnt -ne 0 ]
then
    logger "FAILED: $ct_fail_cnt Component tests did not pass!"
    echo ""
fi
if [ $ct_error_cnt -ne 0 ]
then
    logger "ERROR:  $ct_error_cnt Component tests failed to execute!"
    echo ""
    echo "done" > ${1}_done
    return 1
fi
echo "done" > ${1}_done
