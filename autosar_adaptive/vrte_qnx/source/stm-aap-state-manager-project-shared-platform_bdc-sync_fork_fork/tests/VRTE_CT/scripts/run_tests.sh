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

export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/lib
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/test/stm-project/etc/ecu-cfg
ct_error_cnt=0
ct_fail_cnt=0

if ! [ -z "$1" ]; then
    if [ "$1" == "True" ]; then
        export STM_ENABLE_LOG=1
    fi
fi

if [ -z "$2" ]; then
    list_ct_tests=""
else
    list_ct_tests=$2
fi

ctdir="/opt/vrte/tests/ct"
cd $ctdir

# Generate core file for Linux
# %e will generate thread name, not program name, so we use %E <program name with full path>
target=$(uname)
if [ $target == "Linux" ]; then
    ulimit -c unlimited
    echo 0 > /proc/sys/kernel/core_uses_pid
    echo "/tmp/%E.core" > /proc/sys/kernel/core_pattern
fi

# Generate the CT xml files for failed execution
function GenCTCrashRep {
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
            <system-err>GTestReport for ${Crash_ct_name} was not created. Component test exited with code ${Crash_exitCode}.&#xA;ErrLog says: <![CDATA[${Crash_ErrLog}]]>&#xA;
            </system-err>
            <!--<system-out>I am stdout! Use me later:-)
            </system-out>-->
        </testcase>
    </testsuite>
</testsuites>
EOF
}

# Execute binary and generate the xml reports named after the binary.
function CTExecHelper {
    local Helper_ctName=$1
    local Helper_ctPath=$2
    local Helper_reportPath=$2/$1_report.xml

    cd $Helper_ctPath
    chmod a+x $Helper_ctName
    ./$Helper_ctName --gtest_output="xml:$Helper_reportPath"
    local exitCode=$?
    if [ ! -f $Helper_reportPath ] && [ $exitCode -gt 0 ]
    then

        ErrLog=$($Helper_ctPath/$Helper_ctName --gtest_output="xml:$Helper_reportPath" 2>&1)
        GenCTCrashRep $Helper_ctName $exitCode $Helper_reportPath "$ErrLog"
        echo "  ERROR: Component test execution failed ($exitCode)! - Check $RESULT_FILE"
        ct_error_cnt=$((ct_error_cnt+1))
    else
        grep -q -e 'failures="[^0][0-9]*"' $Helper_reportPath
        fail=$?
        if [ $fail -eq 0 ]
        then
            echo "  FAILED: Component test did not pass!"
            ct_fail_cnt=$((ct_fail_cnt+1))
        fi
    fi
    cd ..
}

ALL_TEST_START=$(date +%s)
suffix="_CT"
if [ "$list_ct_tests" == "" ]
then
    list=$(find . -name *_CT)
    for element in ${list}
    do
        ct_binary=${element##*/}
        folder=${ct_binary%$suffix}
        echo "ct_binary = $ctdir/$folder"
        unset LOAD_STM_PLUGINS_PATH
        export LOAD_STM_PLUGINS_PATH=$ctdir/$folder
        CTExecHelper "$ct_binary" "$ctdir/$folder"
    done
else
    list=$list_ct_tests
    old_ifs="$IFS"
    IFS=","
    for element in $list
    do
        ct_binary=${element##*/}$suffix
        folder=${ct_binary%$suffix}
        echo "ct_binary = $ctdir/$folder"
        unset LOAD_STM_PLUGINS_PATH
        export LOAD_STM_PLUGINS_PATH=$ctdir/$folder
        CTExecHelper "$ct_binary" "$ctdir/$folder"
    done
fi
ALL_TEST_END=$(date +%s)

echo ""
echo "Execution time: $((ALL_TEST_END - ALL_TEST_START))s"
echo ""
if [ "$ct_fail_cnt" == "0" ] && [ "$ct_error_cnt" == "0" ]
then
    echo "SUCCESS"
    echo ""
fi
if [ "$ct_fail_cnt" != "0" ]
then
    echo "FAILED: $ct_fail_cnt unit tests did not pass!"
    echo ""
fi
if [ "$ct_error_cnt" != "0" ]
then
    echo "ERROR:  $ct_error_cnt unit tests failed to execute!"
    echo ""
    echo "done"
    return 1
fi
echo "done"
