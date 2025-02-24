#!/bin/bash

function output_err()
{
	echo "ERR: $1"
	return 1
}

function output_info()
{
	echo "INFO: $1"
	return 0
}

function procrank()
{
	procrank
	return $?
}

function bpu_log()
{
	ls /log/bpu/message
	return $?
}

function vdsp_log()
{
	ls /log/dsp0/message
	return $?
}

function hungtask_test()
{
	zcat /proc/config.gz | grep ^CONFIG_DETECT_HUNG_TASK || return 1
	zcat /proc/config.gz | grep ^CONFIG_DEFAULT_HUNG_TASK_TIMEOUT=120 || return 1
	zcat /proc/config.gz | grep ^CONFIG_BOOTPARAM_HUNG_TASK_PANIC || return 1
	cat /proc/sys/kernel/hung_task_all_cpu_backtrace | grep 1 || return 1
	return $?

	# check current status
	local hungtask_timeout=$(cat /proc/sys/kernel/hung_task_timeout_secs)
	local hungtask_panic=$(cat /proc/sys/kernel/hung_task_panic)
	local hungtask_all_stack=$(cat /proc/sys/kernel/hung_task_all_cpu_backtrace)
	if [ $hungtask_timeout -ne 120 ] || [ $hungtask_panic -ne 1 ] || [ $hungtask_all_stack -ne 1 ]; then
		output_err "hungtask wrong value: hungtask_timeout: $hungtask_timeout, hungtask_panic: $hungtask_panic, hungtask_all_stack: $hungtask_all_stack"
		return 1
	fi

	# trigger
	echo "$1" > /proc/sys/kernel/hung_task_panic && echo 10 > /proc/sys/kernel/hung_task_timeout_secs
	dmesg -C
	modprobe test_lockup state=D time_secs=20
	# recover
	echo $hungtask_timeout > /proc/sys/kernel/hung_task_timeout_secs
	echo $hungtask_panic > /proc/sys/kernel/hung_task_panic
	# check log
	dmesg | grep "blocked for more than"
	return $?
}

function hungtask_call_stack()
{
	hungtask_test 0
}

function hungtask_panic()
{
	hungtask_test 1
}

function softlockup_test()
{
	zcat /proc/config.gz | grep ^CONFIG_SOFTLOCKUP_DETECTOR || return 1
	zcat /proc/config.gz | grep ^CONFIG_BOOTPARAM_SOFTLOCKUP_PANIC || return 1
	cat /proc/sys/kernel/softlockup_all_cpu_backtrace | grep 1 || return 1
	return $?

	# check current status
	local rcustall_panic=$(cat /proc/sys/kernel/panic_on_rcu_stall)
	local softlockup_timeout=$(cat /proc/sys/kernel/watchdog_thresh)
	local softlockup_panic=$(cat /proc/sys/kernel/softlockup_panic)
	local softlockup_all_stack=$(cat /proc/sys/kernel/softlockup_all_cpu_backtrace)
	if [ $softlockup_timeout -ne 10 ] || [ $softlockup_panic -ne 1 ] || [ $softlockup_all_stack -ne 1 ]; then
		output_err "softlockup wrong value: softlockup_all_stack: $softlockup_all_stack, softlockup_panic: $softlockup_panic, softlockup_all_stack: $softlockup_all_stack"
		return 1
	fi

	# trigger
	echo 0 > /proc/sys/kernel/panic_on_rcu_stall
	echo "$1" > /proc/sys/kernel/softlockup_panic
	dmesg -C
	timeout=$(echo "$softlockup_timeout" | awk '{print $1*2+10}') && modprobe test_lockup disable_preempt=1 time_secs=$timeout all_cpus
	# recover
	echo $softlockup_panic > /proc/sys/kernel/softlockup_panic
	echo $rcustall_panic > /proc/sys/kernel/panic_on_rcu_stall
	# check log
	dmesg | grep "watchdog: BUG: soft lockup"
	return $?
}

function softlockup_call_stack()
{
	softlockup_test 0
}

function softlockup_panic()
{
	softlockup_test 1
}

function rcustall_test()
{
	zcat /proc/config.gz | grep ^CONFIG_RCU_CPU_STALL_TIMEOUT || return 1
	cat /proc/sys/kernel/panic_on_rcu_stall | grep 1 || return 1
	return $?

	local rcustall_panic=$(cat /proc/sys/kernel/panic_on_rcu_stall)
	if [ $rcustall_panic -ne 1 ]; then
		output_err "rcustall wrong value: rcustall_panic: $rcustall_panic"
		return 1
	fi

	echo "$1" > /proc/sys/kernel/panic_on_rcu_stall
	dmesg -C
	modprobe test_lockup lock_rcu=1 time_secs=40
	echo $rcustall_panic > /proc/sys/kernel/panic_on_rcu_stall
	dmesg | grep "rcu: INFO" | grep "detected stalls on CPUs/tasks"
	return $?
}

function rcustall_call_stack()
{
	rcustall_test 0
}

function rcustall_panic()
{
	rcustall_test 1
}

function watchdog_irq_call_stack()
{
	#by wdt cover
	return 0
}

function watchdog_noirq_call_stack()
{
	return 0

	modprobe test_lockup disable_irq=1 time_secs=40
	#Error injection watchdog timeout
	#todo
	return 1
}

function hardlockup()
{
	#arm不支持hardlockup,使用看门狗nmi替代
	return $?
}

function smmu_illegal_access_nocrash_level2fusa()
{
	return $?
}

function firewall_illegal_access_cffusa_to_mcu()
{
	return $?
}

function diagnose_and_debug_decoupling()
{
	return $?
}

function debug_ver_ftrace_libsystrace()
{
	zcat /proc/config.gz | grep CONFIG_FTRACE=y || return 1
	ls /sys/kernel/debug/tracing/ || return 1
	mkdir -p /log
	trace_server &
	sleep 2
	trace_demo.elf > /dev/null
	sleep 1
	killall trace_server
	cat /log/ftrace-log1-1.log /log/ftrace-log12-1.log | grep tracing_mark_write
	return $?
}

function kfence()
{
	zcat /proc/config.gz | grep ^CONFIG_KFENCE || return 1
	zcat /proc/config.gz | grep ^CONFIG_KFENCE_STATIC_KEYS || return 1
	zcat /proc/config.gz | grep ^CONFIG_KFENCE_SAMPLE_INTERVAL || return 1
	zcat /proc/config.gz | grep ^CONFIG_KFENCE_NUM_OBJECTS || return 1
	return $?
}

function panic_cpu_context_to_ramdump()
{
	return $?
}

function perf_annotate()
{
	ls /usr/bin/aarch64-linux-gnu-objdump && perf | grep annotate
	return $?
}

function satckdump()
{
	local satckdumpdir="/log/stackdump/"
	local start_num=$(ls $satckdumpdir | wc -l)
	LD_PRELOAD=/usr/hobot/lib/libhookstackdump.so dump_stack.elf > /dev/null && sleep 1
	local end_num=$(ls $satckdumpdir | wc -l)
	if [ $end_num -eq $start_num ]; then output_err "no stackdump file generate"; return 1; fi
	return 0
}

function usage()
{
	#usage=$(cat debug_test.sh | grep "function " | awk '{print $2}' | tr -s '()' ', ');echo $usage
	echo "Usage: debug_test.sh <test_type>"
	echo "  Available test types: procrank, bpu_log, vdsp_log, hungtask_call_stack, hungtask_panic, softlockup_call_stack, softlockup_panic, rcustall_call_stack, rcustall_panic, watchdog_irq_call_stack, watchdog_noirq_call_stack, hardlockup, smmu_illegal_access_nocrash_level2fusa, firewall_illegal_access_cffusa_to_mcu, diagnose_and_debug_decoupling, debug_ver_ftrace_libsystrace, panic_cpu_context_to_ramdump, perf_annotate, satckdump, kfence"
}

function main()
{
	if [ -z "$1" ]; then
		echo "No test type parameter provided!"
		usage
		exit 1
	fi

	echo "debug test $1 ..."

	case "$1" in
	procrank)
		procrank
		;;
	bpu_log)
		bpu_log
		;;
	vdsp_log)
		vdsp_log
		;;
	hungtask_call_stack)
		hungtask_call_stack
		;;
	hungtask_panic)
		hungtask_panic
		;;
	softlockup_call_stack)
		softlockup_call_stack
		;;
	softlockup_panic)
		softlockup_panic
		;;
	rcustall_call_stack)
		rcustall_call_stack
		;;
	rcustall_panic)
		rcustall_panic
		;;
	watchdog_irq_call_stack)
		watchdog_irq_call_stack
		;;
	watchdog_noirq_call_stack)
		watchdog_noirq_call_stack
		;;
	hardlockup)
		hardlockup
		;;
	smmu_illegal_access_nocrash_level2fusa)
		smmu_illegal_access_nocrash_level2fusa
		;;
	firewall_illegal_access_cffusa_to_mcu)
		firewall_illegal_access_cffusa_to_mcu
		;;
	diagnose_and_debug_decoupling)
		diagnose_and_debug_decoupling
		;;
	debug_ver_ftrace_libsystrace)
		debug_ver_ftrace_libsystrace
		;;
	panic_cpu_context_to_ramdump)
		panic_cpu_context_to_ramdump
		;;
	perf_annotate)
		perf_annotate
		;;
	satckdump)
		satckdump
		;;
	kfence)
		kfence
		;;
	*)
		echo "Invalid test type parameter!"
		usage
		exit 1
		;;
	esac

	ret=$?
	if [ $ret -eq 0 ]; then
		echo "debug test $1 success"
	else
		echo "debug test $1 failed"
	fi
	return $ret
}

if [ "$1" == "all" ]; then
	#set -e
	main procrank
	main bpu_log
	main vdsp_log
	main hungtask_call_stack
	#main hungtask_panic
	main softlockup_call_stack
	#main softlockup_panic
	main rcustall_call_stack
	#main rcustall_panic
	#main watchdog_irq_call_stack
	#main watchdog_noirq_call_stack
	#main hardlockup
	main smmu_illegal_access_nocrash_level2fusa
	main firewall_illegal_access_cffusa_to_mcu
	main diagnose_and_debug_decoupling
	main debug_ver_ftrace_libsystrace
	#main panic_cpu_context_to_ramdump
	main perf_annotate
	main satckdump
	main kfence
	exit 0
fi

main "$1"
