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

function cold_boot_time()
{
#MCU -> ATF -> BL31 -> UBOOT -> (hypervisor)KERNEL -> mount system。
#可优化项：减少镜像重复读取和memcpy、boot镜像大小限制、镜像校验次数及性能优化、内核编译使用性能优先、
#内核O2优化及glibc等标准库O3优化、内核关闭不需要的驱动、rootfs脚本并行化、环境变量库和命令的路径优化、测量并针对性优化等
#1、上电启动到uboot命令行，关闭uboot和内核串口日志输出，执行：setenv silent Y;setenv loglevel 0;setenv console "ttyS1";saveenv;reset
#2、上电启动到内核命令行，执行：cat /sys/kernel/boot_time/report，把获取结果中的bootloader和load_ko_begin项对应的时间戳（单位us）相加，即得到系统启动时间，多次重复此步骤测量平均值
#3、上电启动到uboot命令行，恢复uboot和内核串口日志输出，执行：setenv silent;setenv loglevel 10;setenv console "ttyS1";saveen

	boottime
	return $?
}

function suspend_resume_time()
{
#1、上电启动到内核，触发休眠，执行：echo mem > /sys/power/state
#2、按唤醒键，等待内核命令行可输入
#3、获取开始时间，"psci: psci_system_suspend enter"对应的内核时间戳。获取结束时间，"PM: suspend exit"对应的时间戳。执行：dmesg | grep -e "psci: psci_system_suspend enter" -e "PM: suspend exit"
#4、时间计算，结束时间减去开始时间
#5、多次重复以上步骤测量平均值

	return $?
}


function usage()
{
	#usage=$(cat boottime_test.sh | grep "function " | awk '{print $2}' | tr -s '()' ', ');echo $usage
	echo "Usage: boottime_test.sh <test_type>"
	echo "  Available test types: cold_boot_time, suspend_resume_time"
}

function main()
{
	if [ -z "$1" ]; then
		echo "No test type parameter provided!"
		usage
		exit 1
	fi

	echo "boottime test $1 ..."

	case "$1" in
	cold_boot_time)
		cold_boot_time
		;;
	suspend_resume_time)
		suspend_resume_time
		;;
	*)
		echo "Invalid test type parameter!"
		usage
		exit 1
		;;
	esac

	ret=$?
	if [ $ret -eq 0 ]; then
		echo "boottime test $1 success"
	else
		echo "boottime test $1 failed"
	fi
	return $ret
}

if [ "$1" == "all" ]; then
	#set -e
	main cold_boot_time
	main suspend_resume_time
	exit 0
fi

main "$1"
