#!/bin/sh
#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/lib:/opt/vrte/tests/UT/lib
ut_error_cnt=0
ut_fail_cnt=0
enable_trace=$1
ut_test_list=$2
if [ "$enable_trace" == "True" ]; then
    export STM_ENABLE_LOG=1
fi

utdir="/opt/vrte/tests/ut"
cd $utdir
rm -rf ${utdir}/MON.txt
echo "" > ${utdir}/MON.txt

# Generate core file for Linux
# %e will generate thread name, not program name, so we use %E <program name with full path>
target=$(uname)
if [ $target == "Linux" ]; then
    ulimit -c unlimited
    echo 0 > /proc/sys/kernel/core_uses_pid
    echo "/tmp/%E.core" > /proc/sys/kernel/core_pattern
fi

# Generate the UT xml files for failed execution
function GenUTCrashRep {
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
            <system-err>GTestReport for ${Crash_ut_name} was not created. Unit test exited with code ${Crash_exitCode}.&#xA;ErrLog says: <![CDATA[${Crash_ErrLog}]]>&#xA;
            </system-err>
            <!--<system-out>I am stdout! Use me later:-)
            </system-out>-->
        </testcase>
    </testsuite>
</testsuites>
EOF
}

# Execute binary and generate the xml reports named after the binary.
function UTExecHelper {
    local Helper_utName=$1
    local Helper_utPath=$2
    local Helper_reportPath=$2/$1_report.xml

    cd $Helper_utPath
    chmod a+x $Helper_utName
    ./$Helper_utName --gtest_output="xml:$Helper_reportPath"
    local exitCode=$?
    if [ ! -f $Helper_reportPath ] && [ $exitCode -gt 0 ]
    then

        ErrLog=$($Helper_utPath/$Helper_utName --gtest_output="xml:$Helper_reportPath" 2>&1)
        GenUTCrashRep $Helper_utName $exitCode $Helper_reportPath "$ErrLog"
        echo "  ERROR: Unit test execution failed ($exitCode)! - Check $RESULT_FILE"
        ut_error_cnt=$((ut_error_cnt+1))
    else
        grep -q -e 'failures="[^0][0-9]*"' $Helper_reportPath
        fail=$?
        if [ $fail -eq 0 ]
        then
            echo "  FAILED: Unit test did not pass!"
            ut_fail_cnt=$((ut_fail_cnt+1))
        fi
    fi
    if [ -f "MON.txt" ]; then
        cat MON.txt >> ${utdir}/MON.txt
    fi
    cd ..
}

ALL_TEST_START=$(date +%s)
suffix="_UT"
if [ "$ut_test_list" == "" ]
then
    list=$(ls -1 */*_UT) # sorted
    for element in ${list}
    do
        ut_binary=${element##*/}
        folder=${ut_binary%$suffix}
        echo "ut_binary = $utdir/$folder"
        UTExecHelper "$ut_binary" "$utdir/$folder"
    done
else
    list=$ut_test_list
    old_ifs="$IFS"
    IFS=","
    for element in $list
    do
        ut_binary=${element##*/}$suffix
        folder=${ut_binary%$suffix}
        echo "ut_binary = $utdir/$folder"
        UTExecHelper "$ut_binary" "$utdir/$folder"
    done
fi
ALL_TEST_END=$(date +%s)

echo ""
echo "Execution time: $((ALL_TEST_END - ALL_TEST_START))s"
echo ""
if [ "$ut_fail_cnt" == "0" ] && [ "$ut_error_cnt" == "0" ]
then
    echo "SUCCESS"
    echo ""
fi
if [ "$ut_fail_cnt" != "0" ]
then
    echo "FAILED: $ut_fail_cnt unit tests did not pass!"
    echo ""
fi
if [ "$ut_error_cnt" != "0" ]
then
    echo "ERROR:  $ut_error_cnt unit tests failed to execute!"
    echo ""
    echo "done"
    return 1
fi
echo "done"
