#!/bin/bash

LOGDIR=/log
HOBOTLOG=/usr/bin/hobot-log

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

function linux_perf_cc()
{
	zcat /proc/config.gz | grep ^CONFIG_CC_OPTIMIZE_FOR_PERFORMANCE
	return $?
}

function page_size_64k()
{
	zcat /proc/config.gz | grep ^CONFIG_ARM64_64K_PAGES || output_err "CONFIG_ARM64_64K_PAGES is not define " || return 1
	return $?
}

# optional configuration, always successful.
function close_selinux()
{
	zcat /proc/config.gz | grep ^CONFIG_AUDIT
	zcat /proc/config.gz | grep ^CONFIG_SECURITY_SELINUX
	if [ -d "/sys/fs/selinux/" ]; then output_info "selinux is open"; return 0; fi
	return 0
}

# optional configuration, always successful.
function close_cgroup()
{
	zcat /proc/config.gz | grep ^CONFIG_CGROUPS
	if [ -d "/sys/fs/cgroup/" ]; then output_info "cgroup is open"; return 0; fi
	return 0
}

# optional configuration, an error is reported only when the configuration fails.
function interrupt_assign_cpu()
{
	dmesg | grep irqset:
	if [ -n "$(dmesg | grep irqset: | grep err)" ]; then output_err "irqset err" || return 1; fi
	return 0
}

# optional configuration, always successful.
function idle_wfi_to_poll()
{
	ls /proc/sys/kernel/cpu_idle_force_poll
	return 0
}

function pgo_linux()
{
	#todo
	return 1
}

function clang_linux()
{
	cat /proc/version | grep clang
	return $?
}


function usage()
{
	#usage=$(cat performace_test.sh | grep "function " | awk '{print $2}' | tr -s '()' ', ');echo $usage
	echo "Usage: performace_test.sh <test_type>"
	echo "  Available test types: linux_perf_cc, page_size_64k, close_selinux, close_cgroup, interrupt_assign_cpu, idle_wfi_to_poll, pgo_linux, clang_linux"
}

function main()
{
	if [ -z "$1" ]; then
		echo "No test type parameter provided!"
		usage
		exit 1
	fi

	echo "performace test $1 ..."

	case "$1" in
	linux_perf_cc)
		linux_perf_cc
		;;
	page_size_64k)
		page_size_64k
		;;
	close_selinux)
		close_selinux
		;;
	close_cgroup)
		close_cgroup
		;;
	interrupt_assign_cpu)
		interrupt_assign_cpu
		;;
	idle_wfi_to_poll)
		idle_wfi_to_poll
		;;
	pgo_linux)
		pgo_linux
		;;
	clang_linux)
		clang_linux
		;;
	*)
		echo "Invalid test type parameter!"
		usage
		exit 1
		;;
	esac

	ret=$?
	if [ $ret -eq 0 ]; then
		echo "performace test $1 success"
	else
		echo "performace test $1 failed"
	fi
	return $ret
}

if [ "$1" == "all" ]; then
	#set -e
	main linux_perf_cc
	main page_size_64k
	main close_selinux
	main close_cgroup
	main interrupt_assign_cpu
	main idle_wfi_to_poll
	main pgo_linux
	main clang_linux
	exit 0
fi

main "$1"
