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

function driver_load()
{
	ls -l /dev/mtd0 && ls -l /dev/block/platform/by-name/spl_a
	return $?
}

function device_node()
{
	ls -l /dev/mtd0 /dev/mtd*
	return $?
}

function partition_table()
{
	cat /proc/mtd | grep mtd0
	return $?
}

function read_data()
{
	dd if=/dev/mtd0 of=/dev/null bs=2M count=1
	return $?
}

function write_data()
{
	#cover by ota
	driver_load
	hobot_vspi_driver_name=$(lsmod | grep ^hobot_vspi | awk '{print $1}')
	modprobe -r ${hobot_vspi_driver_name}
	modprobe hobot_vspi_debug
	dd if=/dev/block/platform/by-name/fpt of=/fpt.img bs=256K count=1 && dd if=/fpt.img of=/dev/block/platform/by-name/fpt bs=256K count=1 || output_err "read or write failed" || return 1
	rmmod hobot_vspi_debug && modprobe ${hobot_vspi_driver_name} && ls /dev/mtd6 || output_err "reload part failed" || return 1
	return 0
}

function write_random_data()
{
	local ret=1
	hobot_vspi_driver_name=$(lsmod | grep ^hobot_vspi | awk '{print $1}') && \
	modprobe -r ${hobot_vspi_driver_name} && \
	modprobe hobot_vspi && \
	dd if=/dev/zero of=/dev/mtd0 bs=1M count=1 || ret=0

	modprobe -r hobot_vspi
	modprobe ${hobot_vspi_driver_name}
	return $ret
}

function driver_unload_load()
{
	local ret=1
	hobot_vspi_driver_name=$(lsmod | grep ^hobot_vspi | awk '{print $1}') && \
	modprobe -r ${hobot_vspi_driver_name} && \
	modprobe ${hobot_vspi_driver_name} && ret=0

	modprobe ${hobot_vspi_driver_name}
	return $ret
}

function upgrade()
{
	driver_load
	return $?
}

function upgrade_full_image()
{
	#cover by fastboot
	driver_load
	return $?
}

function read_mtd0_times()
{
	dd if=/dev/mtd0 of=/dev/null bs=256K count=16
	return $?
}

function usage()
{
	echo "Usage: vspiflash.sh <test_type>"
	echo "  Available test types: driver_load, device_node, partition_table, read_data, write_data, write_random_data, driver_unload_load, upgrade, upgrade_full_image, read_mtd0_times"
}

function main()
{
	if [ -z "$1" ]; then
		echo "No test type parameter provided!"
		usage
		exit 1
	fi

	echo "vspiflash test $1 ..."

	case "$1" in
	driver_load)
		driver_load
		;;
	device_node)
		device_node
		;;
	partition_table)
		partition_table
		;;
	read_data)
		read_data
		;;
	write_data)
		write_data
		;;
	write_random_data)
		write_random_data
		;;
	driver_unload_load)
		driver_unload_load
		;;
	upgrade)
		upgrade
		;;
	upgrade_full_image)
		upgrade_full_image
		;;
	read_mtd0_times)
		read_mtd0_times
		;;
	*)
		echo "Invalid test type parameter!"
		usage
		exit 1
		;;
	esac

	ret=$?
	if [ $ret -eq 0 ]; then
		echo "vspiflash test $1 success"
	else
		echo "vspiflash test $1 failed"
	fi
	return $ret
}

if [ "$1" == "all" ]; then
	#set -e
	main driver_load
	main device_node
	main partition_table
	main read_data
	main write_data
	main write_random_data
	main driver_unload_load
	main upgrade
	main upgrade_full_image
	main read_mtd0_times
	exit 0
fi

main "$1"
