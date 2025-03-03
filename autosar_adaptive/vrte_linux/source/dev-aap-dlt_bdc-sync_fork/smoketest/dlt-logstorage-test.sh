#!/bin/bash

################################################################################
# This source code is proprietary of ADIT
# Copyright (C) Advanced Driver Information Technology Joint Venture GmbH
# All rights reserved
################################################################################

################################################################################
#
# --- AUTOMATED SMOKETEST ---
#
# Description:  This test checks dlt logstorage
# Group:        base,dlt,usb
# Arch NOK:
# Board OK:
# Board NOK:
# Reset:        0
# Timeout:      45
# Check:        text
# Host-Pre:
# Host-Post:
#
################################################################################

DIR=$(dirname "$0")
source "${DIR}/smoketest.func" || exit 1

FN_smoketest_init
FN_stop_service "dlt.service"
FN_start_service "dlt.service"
#FN_start_service "dlt-system.service"

DLT_LOG_MESSAGES_PATTERN="Test.*.dlt"                                  # pattern
DLT_CHANGE_LOG_LEVEL_PATTERN="TestLogLevel.*.dlt"                      # pattern
DLT_LOG_MULTI_FILTER_PATTERN="TestFile*.*.dlt"                         # pattern
DLT_LOG_NEGATIVE_FILTER_PATTERN="TestLogNegativeFilter.*.dlt"          # pattern
DLT_LOG_NEGATIVE_FILTER_PATTERN_1="TestLogNegativeFilter1.*.dlt"       # pattern
DLT_LOG_NEGATIVE_FILTER_PATTERN_2="TestLogNegativeFilter2.*.dlt"       # pattern
DLT_LOG_NEGATIVE_FILTER_PATTERN_3="TestLogNegativeFilter3.*.dlt"       # pattern
DLT_LOG_NEGATIVE_FILTER_PATTERN_4="TestLogNegativeFilter4.*.dlt"       # pattern
DLT_LOG_NEGATIVE_FILTER_PATTERN_5="TestLogNegativeFilter5.*.dlt"       # pattern
DLT_LOG_NEGATIVE_FILTER_PATTERN_6="TestLogNegativeFilter6.*.dlt"       # pattern
DLT_LOG_MESSAGES_PATTERN_NONVERBOSE="Nonverbose.*.dlt"
DLT_MESSAGE_TEXT="DLT Log Storage Test 10"
DLT_MESSAGE_COUNT=20
DLT_LOG_MESSAGES=10
DLT_NEGATIVE_LOG_MESSAGES=5

DLT_LOGSTORAGE_DIR=""
DLT_LOGSTORAGE_SOURCE="/opt/platform"
TEST_APP=dlt-test-logstorage
DLT_LOG_CONFIG_FILE=dlt_logstorage.conf
DLT_TMP_LOG=/tmp/$(basename "$0").log
DLT_RECEIVE_LOG=receive_log.dlt
CHANGE_LOGLEVEL_FLAG=0

################################################################################

function InitTest()
{
	echo "DLT Log storage Test:"; echo
	echo "* app '$TEST_APP' will be started"
	echo "    > Plug in USB stick (with $DLT_LOG_CONFIG_FILE file present in top folder) into Target"
	echo "    > copied from 'dlt-daemon.git/smoketest/$DLT_LOG_CONFIG_FILE'"; echo ; echo

	TMP=$(find /media -maxdepth 2 -mindepth 2 -type f -name "${DLT_LOG_CONFIG_FILE}" | head -n 1)
	if [ -z "${TMP}" ]; then
		FN_smoketest_error "No media containing '${DLT_LOG_CONFIG_FILE}' found"
	fi

	DLT_LOGSTORAGE_DIR=$(dirname "${TMP}")

	if [ ! -e "${DLT_LOGSTORAGE_DIR}" ]; then
		CleanTest "Log storage directory '${DLT_LOGSTORAGE_DIR}' does not exist. Please insert USB mass storage with '${DLT_LOG_CONFIG_FILE}' file."
	fi

	if [ ! -f "${DLT_LOGSTORAGE_DIR}/${DLT_LOG_CONFIG_FILE}" ]; then
		CleanTest "DLT config file does not exist. Please insert USB mass storage with '${DLT_LOG_CONFIG_FILE}' file in top folder."
	fi

	if [ ! -f "${DLT_LOGSTORAGE_SOURCE}/${DLT_LOG_CONFIG_FILE}" ]; then
		FN_smoketest_error "No '$DLT_LOG_CONFIG_FILE' under '${DLT_LOGSTORAGE_SOURCE}' found"
	fi

	COMPARE=$(diff "${DLT_LOGSTORAGE_SOURCE}/${DLT_LOG_CONFIG_FILE}" "${DLT_LOGSTORAGE_DIR}/${DLT_LOG_CONFIG_FILE}")
	if [ -z "${COMPARE}" ]; then
		echo "Not updating dlt_logstorage.conf"
	else
		mount -o rw,remount "${DLT_LOGSTORAGE_DIR}"
		sleep 2
		cp -v "${DLT_LOGSTORAGE_SOURCE}/${DLT_LOG_CONFIG_FILE}" "${DLT_LOGSTORAGE_DIR}/${DLT_LOG_CONFIG_FILE}"
	fi
}

################################################################################

function CleanOldLogs()
{
        # clean old content of USB stick
        rm -f "${DLT_LOGSTORAGE_DIR}"/*.dlt
        echo; echo "Content of ${DLT_LOGSTORAGE_DIR}:"
        ls "${DLT_LOGSTORAGE_DIR}"
        echo
}

################################################################################

function ExecuteTest()
{
	Setup
	echo; echo "Running $TEST_APP ..."
	$TEST_APP > "${DLT_TMP_LOG}" || Teardown "DLT test log storage failed."
	sleep 1

	find "${DLT_LOGSTORAGE_DIR}" -name "${DLT_LOG_MESSAGES_PATTERN}" >/dev/null
	if [ "$?" != "0" ]; then
		ls -l "${DLT_LOGSTORAGE_DIR}"
		Teardown "DLT storage files '${DLT_LOGSTORAGE_DIR}/${DLT_LOG_MESSAGES_PATTERN}' do not exist."
	fi

	SUM_COUNT=0 	# counting each Test.1.dlt Test.2.dlt file
	for F in ${DLT_LOGSTORAGE_DIR}/${DLT_LOG_MESSAGES_PATTERN}; do
		MY_COUNT=$( dlt-convert "${F}" -c | sed -e "s/^Total.*: //" )
		SUM_COUNT=$(( SUM_COUNT + MY_COUNT ))
	done
	echo "DLT messages count is ${SUM_COUNT} shall ${DLT_MESSAGE_COUNT}"

	if [[ $SUM_COUNT -lt ${DLT_MESSAGE_COUNT} ]]; then
		Teardown "Log file '${DLT_LOG_MESSAGES_PATTERN}' does not contain $DLT_MESSAGE_COUNT messages"
	fi

	echo; echo "test content of DLT messages"
	dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_LOG_MESSAGES_PATTERN} -a | grep -q "$DLT_MESSAGE_TEXT"
	if [ "$?" != "0" ]; then
		Teardown "Log file '${DLT_LOG_MESSAGES_PATTERN}' does not contain '$DLT_MESSAGE_TEXT' content"
	fi

	echo
    Teardown
}

################################################################################

################################################################################

function ExecuteTestNonVerbose()
{
    Setup
	echo; echo "Running NONVERBOSE Test application..."

	dlt-test-non-verbose -l > "${DLT_TMP_LOG}" || Teardown "DLT test log storage non verbose failed."
	sleep 1

	# Check only if file exists, in non-verbose logging its not possible to predict number of messages
	find "${DLT_LOGSTORAGE_DIR}" -name "${DLT_LOG_MESSAGES_PATTERN_NONVERBOSE}" > /dev/null
	if [ "$?" != "0" ]; then
		ls -l "${DLT_LOGSTORAGE_DIR}"
		Teardown "DLT storage files '${DLT_LOGSTORAGE_DIR}/${DLT_LOG_MESSAGES_PATTERN_NONVERBOSE}' do not exist."
	fi

	echo
    Teardown
}

################################################################################

################################################################################

function ExecuteTestMaintainLogLevel()
{
	Setup
	echo; echo "Starting Test Maintain LogLevel application..."

	echo "Running dlt-example-user in background"
	dlt-example-user -d 300 -n ${DLT_LOG_MESSAGES} "$DLT_MESSAGE_TEXT" > "${DLT_TMP_LOG}" &
	sleep 1

	echo "Runing dlt-control to change loglevel to 0"
	dlt-control -l 0 -a LOG localhost > "${DLT_TMP_LOG}" || Teardown "Running dlt-control failed"

	# Waiting until the backgroud task (dlt-example-user) finished.
	wait

	# Checking if path folder has DLT_CHANGE_LOG_LEVEL_PATTERN
	find "${DLT_LOGSTORAGE_DIR}" -name "${DLT_CHANGE_LOG_LEVEL_PATTERN}" > /dev/null
	if [ "$?" != "0" ]; then
		ls -l "${DLT_LOGSTORAGE_DIR}"
		Teardown "DLT storage files '${DLT_LOGSTORAGE_DIR}/${DLT_CHANGE_LOG_LEVEL_PATTERN}' do not exist."
	fi

	# Count total message logs
	MSG_COUNT=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_CHANGE_LOG_LEVEL_PATTERN} -a | grep -c "$DLT_MESSAGE_TEXT")
	echo "DLT log messages count is :$MSG_COUNT"

	# if total messages log are equal to DLT_LOG_MESSAGES, Testing Maintain LogLevel loglevel was successed.
	if [ "$MSG_COUNT" -eq "$DLT_LOG_MESSAGES" ]; then
		echo "DLT Test Maintain LogLevel :PASSED"
	else
		echo "DLT Test Maintain LogLevel :FAILED"
	fi

	echo
    Teardown
}

################################################################################

################################################################################

function ExecuteTestChangeLogLevel()
{
	Setup
	echo; echo "Starting Test Change LogLevel Test application..."

	echo "Appling Change Log Level configuration"
	CHANGE_LOGLEVEL_FLAG=1

	# Change filter MaintainLogstorageLogLevel in dlt_logstorage.conf to OFF => Allow to change loglevel.
	dlt_config="${DLT_LOGSTORAGE_DIR}/${DLT_LOG_CONFIG_FILE}"
	sed -i -e '/MaintainLogstorageLogLevel=/s/=.*/=OFF/' "$dlt_config"

	#Restart dlt-logstorage-ctrl service to load new config.
	FN_stop_service dlt-logstorage-ctrl
	sleep 1
	FN_start_service dlt-logstorage-ctrl

	echo "Runing dlt-example-user in background"
	dlt-example-user -d 300 -n ${DLT_LOG_MESSAGES} "$DLT_MESSAGE_TEXT" > "${DLT_TMP_LOG}" &
	sleep 1

	echo "Runing dlt-control to change loglevel to 0"
	dlt-control -l 0 -a LOG localhost > "${DLT_TMP_LOG}" || Teardown "Running dlt-control failed"

	# Waiting until the backgroud task (dlt-example-user) finished.
	wait

	# Checking if path folder has DLT_CHANGE_LOG_LEVEL_PATTERN
	find "${DLT_LOGSTORAGE_DIR}" -name "${DLT_CHANGE_LOG_LEVEL_PATTERN}" > /dev/null
	if [ "$?" != "0" ]; then
		ls -l "${DLT_LOGSTORAGE_DIR}"
		Teardown "DLT storage files '${DLT_LOGSTORAGE_DIR}/${DLT_CHANGE_LOG_LEVEL_PATTERN}' do not exist."
	fi

	# Count total message logs
	MSG_COUNT=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_CHANGE_LOG_LEVEL_PATTERN} -a | grep -c "$DLT_MESSAGE_TEXT")
	echo "DLT log messages count is :$MSG_COUNT"

	# if total message logs are not equal to DLT_LOG_MESSAGES, Testing Change Loglevel was successed.
	if [ "$MSG_COUNT" -ne "$DLT_LOG_MESSAGES" ]; then
		echo "DLT Test Change Loglevel :PASSED"
	else
		echo "DLT Test Change Loglevel :FAILED"
	fi

	echo
    Teardown
}

################################################################################

################################################################################

function ExecuteTestMultiFilter()
{
	Setup
	echo; echo "Start running Multiple Filter Test application..."

	echo "Runing dlt-test-multi-process with 4 processes"

	# Sending a half of DLT_LOG_MESSAGES messages to save time.
	dlt-test-multi-process -p 4 -t 1 -m ${DLT_LOG_MESSAGES}/2 "$DLT_MESSAGE_TEXT" > "${DLT_TMP_LOG}" || Teardown "Running dlt-test-multi-process failed"

	# Checking if path folder has enough 3 file names.
	num_of_file=$(find "${DLT_LOGSTORAGE_DIR}" -name "${DLT_LOG_MULTI_FILTER_PATTERN}" | wc -l)
	if [ "$num_of_file" -eq 3 ]; then
		echo "Number of file name pattern: $num_of_file"
	else
		ls -l "${DLT_LOGSTORAGE_DIR}"
		Teardown "DLT storage files '${DLT_LOGSTORAGE_DIR}/${DLT_LOG_MULTI_FILTER_PATTERN}' do not exist."
	fi

	#Checking if total messages of 4 filters are the same.
	if dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_LOG_MULTI_FILTER_PATTERN} -a |
		awk '
			/MT00/{a0++}
			/MT01/{a1++}
			/MT02/{a2++}
			/MT03/{a3++}
			END { if (a0 != a1 || a1 != a2 || a2 != a3) exit(1)}
		'
	then
		echo "DLT Test Using Same Filename :PASSED"
	else
		echo "DLT Test Using Same Filename : FAILED."
	fi

	echo
    Teardown
}

################################################################################

################################################################################

function ExecuteTestNegativeFilter1()
{
    Setup
	echo; echo "Start running Negative Filter Test application..."

    echo "ExcludedLogAppName and ExcludedContextName are specified with single parameter"
	echo "Runing dlt-test-multi-process with 2 processes and 2 threads"

	dlt-test-multi-process -p 2 -t 2 -m ${DLT_NEGATIVE_LOG_MESSAGES} "$DLT_MESSAGE_TEXT" > "${DLT_TMP_LOG}" || Teardown "Running dlt-test-multi-process failed"

    dlt-receive -a -o ${DLT_LOGSTORAGE_DIR}/${DLT_RECEIVE_LOG} localhost > /dev/null &
    sleep 1
    MSG_COUNT=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_RECEIVE_LOG} -a | grep -c "MT00 CT00")
    if [ "$MSG_COUNT" -eq "0" ]; then
		Teardown "DLT receive could not receive message logs with MT00 AppID and CT00 CtxID."
    fi

	# Checking if path folder has DLT_LOG_NEGATIVE_FILTER_PATTERN
	find "${DLT_LOGSTORAGE_DIR}" -name "${DLT_LOG_NEGATIVE_FILTER_PATTERN}" > /dev/null
	if [ "$?" != "0" ]; then
		ls -l "${DLT_LOGSTORAGE_DIR}"
		Teardown "DLT storage files '${DLT_LOGSTORAGE_DIR}/${DLT_LOG_NEGATIVE_FILTER_PATTERN}' do not exist."
	fi

	# Count total message logs
	MSG_COUNT=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_LOG_NEGATIVE_FILTER_PATTERN} -a | grep -c "MT00 CT00")

	# if total messages log are equal to zero, Testing Negative Filter was successed.
	if [ "$MSG_COUNT" -eq "0" ]; then
		echo "Test Negative Filter 1 :PASSED"
	else
		echo "Test Negative Filter 1 :FAILED"
	fi

	echo
    Teardown
}

################################################################################

################################################################################

function ExecuteTestNegativeFilter2()
{
    Setup
	echo; echo "Start running Negative Filter Test application..."

    echo "Only ExcludedLogAppName is specified with single parameter"
	echo "Runing dlt-test-multi-process with 2 processes and 1 thread"

	dlt-test-multi-process -p 2 -t 1 -m ${DLT_NEGATIVE_LOG_MESSAGES} "$DLT_MESSAGE_TEXT" > "${DLT_TMP_LOG}" || Teardown "Running dlt-test-multi-process failed"

    dlt-receive -a -o ${DLT_LOGSTORAGE_DIR}/${DLT_RECEIVE_LOG} localhost > /dev/null &
    sleep 1
    MSG_COUNT=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_RECEIVE_LOG} -a | grep -c "MT00 ")
    if [ "$MSG_COUNT" -eq "0" ]; then
		Teardown "DLT receive could not receive message logs with MT00 AppID."
    fi

	# Checking if path folder has DLT_LOG_NEGATIVE_FILTER_PATTERN_1
	find "${DLT_LOGSTORAGE_DIR}" -name "${DLT_LOG_NEGATIVE_FILTER_PATTERN_1}" > /dev/null
	if [ "$?" != "0" ]; then
		ls -l "${DLT_LOGSTORAGE_DIR}"
		Teardown "DLT storage files '${DLT_LOGSTORAGE_DIR}/${DLT_LOG_NEGATIVE_FILTER_PATTERN_1}' do not exist."
	fi

	# Count total message logs
	MSG_COUNT=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_LOG_NEGATIVE_FILTER_PATTERN_1} -a | grep -c "MT00 ")

	# if total messages log are equal to zero, Testing Negative Filter was successed.
	if [ "$MSG_COUNT" -eq "0" ]; then
		echo "Test Negative Filter 2 :PASSED"
	else
		echo "Test Negative Filter 2 :FAILED"
	fi

	echo
    Teardown
}

################################################################################

################################################################################

function ExecuteTestNegativeFilter3()
{
    Setup
	echo; echo "Start running Negative Filter Test application..."

    echo "Only ExcludedContextName is specified with single parameter"
	echo "Runing dlt-test-multi-process with 1 process and 2 threads"

	dlt-test-multi-process -p 1 -t 2 -m ${DLT_NEGATIVE_LOG_MESSAGES} "$DLT_MESSAGE_TEXT" > "${DLT_TMP_LOG}" || Teardown "Running dlt-test-multi-process failed"

    dlt-receive -a -o ${DLT_LOGSTORAGE_DIR}/${DLT_RECEIVE_LOG} localhost > /dev/null &
    sleep 1
    MSG_COUNT=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_RECEIVE_LOG} -a | grep -c " CT00")
    if [ "$MSG_COUNT" -eq "0" ]; then
		Teardown "DLT receive could not receive message logs with CT00 CtxID."
    fi

	# Checking if path folder has DLT_LOG_NEGATIVE_FILTER_PATTERN_2
	find "${DLT_LOGSTORAGE_DIR}" -name "${DLT_LOG_NEGATIVE_FILTER_PATTERN_2}" > /dev/null
	if [ "$?" != "0" ]; then
		ls -l "${DLT_LOGSTORAGE_DIR}"
		Teardown "DLT storage files '${DLT_LOGSTORAGE_DIR}/${DLT_LOG_NEGATIVE_FILTER_PATTERN_2}' do not exist."
	fi

	# Count total message logs
	MSG_COUNT=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_LOG_NEGATIVE_FILTER_PATTERN_2} -a | grep -c " CT00")

	# if total messages log are equal to zero, Testing Negative Filter was successed.
	if [ "$MSG_COUNT" -eq "0" ]; then
		echo "Test Negative Filter 3 :PASSED"
	else
		echo "Test Negative Filter 3 :FAILED"
	fi

	echo
    Teardown
}

################################################################################

################################################################################

function ExecuteTestNegativeFilter4()
{
    Setup
	echo; echo "Start running Negative Filter Test application..."

    echo "ExcludedLogAppName is specified with multiple parameters and ExcludedContextName is specified with single parameter"
	echo "Runing dlt-test-multi-process with 3 processes and 1 thread"

	dlt-test-multi-process -p 3 -t 1 -m ${DLT_NEGATIVE_LOG_MESSAGES} "$DLT_MESSAGE_TEXT" > "${DLT_TMP_LOG}" || Teardown "Running dlt-test-multi-process failed"

    dlt-receive -a -o ${DLT_LOGSTORAGE_DIR}/${DLT_RECEIVE_LOG} localhost > /dev/null &
    sleep 1
    MSG_COUNT=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_RECEIVE_LOG} -a | grep -c "MT00 CT00")
    if [ "$MSG_COUNT" -eq "0" ]; then
		Teardown "DLT receive could not receive message logs with MT00 AppID and CT00 CtxID."
    fi

    MSG_COUNT=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_RECEIVE_LOG} -a | grep -c "MT01 CT00")
    if [ "$MSG_COUNT" -eq "0" ]; then
		Teardown "DLT receive could not receive message logs with MT01 AppID and CT00 CtxID."
    fi

	# Checking if path folder has DLT_LOG_NEGATIVE_FILTER_PATTERN_3
	find "${DLT_LOGSTORAGE_DIR}" -name "${DLT_LOG_NEGATIVE_FILTER_PATTERN_3}" > /dev/null
	if [ "$?" != "0" ]; then
		ls -l "${DLT_LOGSTORAGE_DIR}"
		Teardown "DLT storage files '${DLT_LOGSTORAGE_DIR}/${DLT_LOG_NEGATIVE_FILTER_PATTERN_3}' do not exist."
	fi

	# Count total message logs
	MSG_COUNT_MT00_CT00=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_LOG_NEGATIVE_FILTER_PATTERN_3} -a | grep -c "MT00 CT00")
    MSG_COUNT_MT01_CT00=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_LOG_NEGATIVE_FILTER_PATTERN_3} -a | grep -c "MT01 CT00")

	# if total messages log are equal to zero, Testing Negative Filter was successed.
	if [ "$MSG_COUNT_MT00_CT00" -eq "0" ] && [ "$MSG_COUNT_MT01_CT00" -eq "0" ]; then
		echo "Test Negative Filter 4 :PASSED"
	else
		echo "Test Negative Filter 4 :FAILED"
	fi

	echo
    Teardown
}

################################################################################


################################################################################

function ExecuteTestNegativeFilter5()
{
    Setup
	echo; echo "Start running Negative Filter Test application..."

    echo "ExcludedLogAppName is specified with single parameter and ExcludedContextName is specified with multiple parameters"
	echo "Runing dlt-test-multi-process with 1 process and 3 threads"

	dlt-test-multi-process -p 1 -t 3 -m ${DLT_NEGATIVE_LOG_MESSAGES} "$DLT_MESSAGE_TEXT" > "${DLT_TMP_LOG}" || Teardown "Running dlt-test-multi-process failed"

    dlt-receive -a -o ${DLT_LOGSTORAGE_DIR}/${DLT_RECEIVE_LOG} localhost > /dev/null &
    sleep 1
    MSG_COUNT=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_RECEIVE_LOG} -a | grep -c "MT00 CT00")
    if [ "$MSG_COUNT" -eq "0" ]; then
		Teardown "DLT receive could not receive message logs with MT00 AppID and CT00 CtxID."
    fi

    MSG_COUNT=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_RECEIVE_LOG} -a | grep -c "MT00 CT01")
    if [ "$MSG_COUNT" -eq "0" ]; then
		Teardown "DLT receive could not receive message logs with MT00 AppID and CT01 CtxID."
    fi

	# Checking if path folder has DLT_LOG_NEGATIVE_FILTER_PATTERN_4
	find "${DLT_LOGSTORAGE_DIR}" -name "${DLT_LOG_NEGATIVE_FILTER_PATTERN_4}" > /dev/null
	if [ "$?" != "0" ]; then
		ls -l "${DLT_LOGSTORAGE_DIR}"
		Teardown "DLT storage files '${DLT_LOGSTORAGE_DIR}/${DLT_LOG_NEGATIVE_FILTER_PATTERN_4}' do not exist."
	fi

	# Count total message logs
	MSG_COUNT_MT00_CT00=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_LOG_NEGATIVE_FILTER_PATTERN_4} -a | grep -c "MT00 CT00")
    MSG_COUNT_MT00_CT01=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_LOG_NEGATIVE_FILTER_PATTERN_4} -a | grep -c "MT00 CT01")

	# if total messages log are equal to zero, Testing Negative Filter was successed.
	if [ "$MSG_COUNT_MT00_CT00" -eq "0" ] && [ "$MSG_COUNT_MT00_CT01" -eq "0" ]; then
		echo "Test Negative Filter 5 :PASSED"
	else
		echo "Test Negative Filter 5 :FAILED"
	fi

	echo
    Teardown
}

################################################################################

################################################################################

function ExecuteTestNegativeFilter6()
{
    Setup
	echo; echo "Start running Negative Filter Test application..."

    echo "Only ExcludedLogAppName is specified with multiple parametes"
	echo "Runing dlt-test-multi-process with 3 processes and 1 thread"

	dlt-test-multi-process -p 3 -t 1 -m ${DLT_NEGATIVE_LOG_MESSAGES} "$DLT_MESSAGE_TEXT" > "${DLT_TMP_LOG}" || Teardown "Running dlt-test-multi-process failed"

    dlt-receive -a -o ${DLT_LOGSTORAGE_DIR}/${DLT_RECEIVE_LOG} localhost > /dev/null &
    sleep 1
    MSG_COUNT=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_RECEIVE_LOG} -a | grep -c "MT00 ")
    if [ "$MSG_COUNT" -eq "0" ]; then
		Teardown "DLT receive could not receive message logs with MT00 AppID."
    fi

    MSG_COUNT=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_RECEIVE_LOG} -a | grep -c "MT01 ")
    if [ "$MSG_COUNT" -eq "0" ]; then
		Teardown "DLT receive could not receive message logs with MT01 AppID."
    fi

	# Checking if path folder has DLT_LOG_NEGATIVE_FILTER_PATTERN_5
	find "${DLT_LOGSTORAGE_DIR}" -name "${DLT_LOG_NEGATIVE_FILTER_PATTERN_5}" > /dev/null
	if [ "$?" != "0" ]; then
		ls -l "${DLT_LOGSTORAGE_DIR}"
		Teardown "DLT storage files '${DLT_LOGSTORAGE_DIR}/${DLT_LOG_NEGATIVE_FILTER_PATTERN_5}' do not exist."
	fi

	# Count total message logs
	MSG_COUNT_MT00=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_LOG_NEGATIVE_FILTER_PATTERN_5} -a | grep -c "MT00 ")
    MSG_COUNT_MT01=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_LOG_NEGATIVE_FILTER_PATTERN_5} -a | grep -c "MT01 ")

	# if total messages log are equal to zero, Testing Negative Filter was successed.
	if [ "$MSG_COUNT_MT00" -eq "0" ] && [ "$MSG_COUNT_MT01" -eq "0" ]; then
		echo "Test Negative Filter 6 :PASSED"
	else
		echo "Test Negative Filter 6 :FAILED"
	fi

	echo
    Teardown
}

################################################################################

################################################################################

function ExecuteTestNegativeFilter7()
{
    Setup
	echo; echo "Start running Negative Filter Test application..."

    echo "Only ExcludedContextName is specified with multiple parametes"
	echo "Runing dlt-test-multi-process with 1 process and 3 threads"

	dlt-test-multi-process -p 1 -t 3 -m ${DLT_NEGATIVE_LOG_MESSAGES} "$DLT_MESSAGE_TEXT" > "${DLT_TMP_LOG}" || Teardown "Running dlt-test-multi-process failed"

    dlt-receive -a -o ${DLT_LOGSTORAGE_DIR}/${DLT_RECEIVE_LOG} localhost > /dev/null &
    sleep 1
    MSG_COUNT=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_RECEIVE_LOG} -a | grep -c " CT00")
    if [ "$MSG_COUNT" -eq "0" ]; then
		Teardown "DLT receive could not receive message logs with CT00 CtxID."
    fi

    MSG_COUNT=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_RECEIVE_LOG} -a | grep -c " CT01")
    if [ "$MSG_COUNT" -eq "0" ]; then
		Teardown "DLT receive could not receive message logs with CT01 CtxID."
    fi

	# Checking if path folder has DLT_LOG_NEGATIVE_FILTER_PATTERN_6
	find "${DLT_LOGSTORAGE_DIR}" -name "${DLT_LOG_NEGATIVE_FILTER_PATTERN_6}" > /dev/null
	if [ "$?" != "0" ]; then
		ls -l "${DLT_LOGSTORAGE_DIR}"
		Teardown "DLT storage files '${DLT_LOGSTORAGE_DIR}/${DLT_LOG_NEGATIVE_FILTER_PATTERN_6}' do not exist."
	fi

	# Count total message logs
	MSG_COUNT_CT00=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_LOG_NEGATIVE_FILTER_PATTERN_6} -a | grep -c " CT00")
    MSG_COUNT_CT01=$(dlt-convert ${DLT_LOGSTORAGE_DIR}/${DLT_LOG_NEGATIVE_FILTER_PATTERN_6} -a | grep -c " CT01")

	# if total messages log are equal to zero, Testing Negative Filter was successed.
	if [ "$MSG_COUNT_CT00" -eq "0" ] && [ "$MSG_COUNT_CT01" -eq "0" ]; then
		echo "Test Negative Filter 7 :PASSED"
	else
		echo "Test Negative Filter 7 :FAILED"
	fi

	echo
    Teardown
}

################################################################################

################################################################################

function Setup()
{
    CleanOldLogs
    FN_start_service dlt-logstorage-ctrl
	sleep 1
}

################################################################################

################################################################################

function Teardown()
{
    FN_stop_service dlt-logstorage-ctrl
    FN_stop_service dlt.service
    CleanTest
}

################################################################################

################################################################################

function CleanTest()
{
    pidof dlt-receive > /dev/null
    if [ "$?" -eq "0" ]
    then
        pkill dlt-receive
        sleep 1
    fi

	if [ $CHANGE_LOGLEVEL_FLAG -eq 1 ]; then
		# Change filter MaintainLogstorageLogLevel in dlt_logstorage.conf to ON
		# (default) => Not allow to change loglevel.
		echo "Setting change loglevel configuration to default"
		dlt_config=${DLT_LOGSTORAGE_DIR}/${DLT_LOG_CONFIG_FILE}
		sed -i -e '/MaintainLogstorageLogLevel=/s/=.*/=ON/' "$dlt_config"
        CHANGE_LOGLEVEL_FLAG=0
	fi

	if [ "${1}" != "" ]; then
		FN_smoketest_error "${1}"
	fi

	CleanOldLogs # in case: passed
}

################################################################################

InitTest
ExecuteTestNonVerbose
ExecuteTest
ExecuteTestMaintainLogLevel
ExecuteTestChangeLogLevel
ExecuteTestMultiFilter
ExecuteTestNegativeFilter1
ExecuteTestNegativeFilter2
ExecuteTestNegativeFilter3
ExecuteTestNegativeFilter4
ExecuteTestNegativeFilter5
ExecuteTestNegativeFilter6
ExecuteTestNegativeFilter7
CleanTest

FN_smoketest_result "0"
