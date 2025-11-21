#!/bin/bash

gpu_rmmod_insmod_lock="/tmp/$(basename "$0").lock"
if [ ! -f "$gpu_rmmod_insmod_lock" ]; then
	install -m 666 /dev/null $gpu_rmmod_insmod_lock
fi

no_lock=0

insmod_gpu_modules()
{
	if [ $(nproc) -eq 1 ]; then
		echo "The available cpu core number is 1, \
which is judged to be in low power mode, and insmod gpu modules operation is prohibited." >> /var/log/hobot-gpu-module-ctl.log
		return 0
	fi

	if [ -e "/dev/mali0" ]; then
		echo "gpu driver already exists, no need to insmod." >> /var/log/hobot-gpu-module-ctl.log
		return 0
	fi

	modprobe mali_gpu_power
	modprobe mali_gpu_system
	modprobe mali_gpu_assign ptm_config='A:S0:P0:W0'
	modprobe mali_gpu_partition_config
	modprobe mali_gpu_partition_control
	modprobe mali_arbiter
	modprobe mali_gpu_resource_group

	# J6E has 1 slice(slice0), J6P has 2 slices(slice0 and slice1)
	gpu_slice_mask="0x1"
	if [ -d "/sys/bus/platform/devices/260a0000.gpu_resource_group/arbiter/slices/slice1" ]; then
		gpu_slice_mask="0x3"
	fi

	echo ${gpu_slice_mask} > /sys/bus/platform/devices/260a0000.gpu_resource_group/arbiter/partitions/partition0/active_slices
	echo "0x1" > /sys/bus/platform/devices/260a0000.gpu_resource_group/arbiter/partitions/partition0/assigned_access_windows
	modprobe mali_gpu_aw
	modprobe mali_kbase
}

rmmod_gpu_modules()
{
	if [ ! -e "/dev/mali0" ]; then
		echo "gpu driver does not exists, no need to rmmod." >> /var/log/hobot-gpu-module-ctl.log
		return 0
	fi

	rmmod mali_kbase
	if [ $? -ne 0 ]
	then
		echo "rmmod mali_kbase failed" >> /var/log/hobot-gpu-module-ctl.log
		return 1
	fi

	rmmod mali_gpu_aw
	if [ $? -ne 0 ]
	then
		echo "rmmod mali_gpu_aw failed" >> /var/log/hobot-gpu-module-ctl.log
		return 1
	fi

	rmmod mali_gpu_resource_group
	if [ $? -ne 0 ]
	then
		echo "rmmod mali_gpu_resource_group failed" >> /var/log/hobot-gpu-module-ctl.log
		return 1
	fi

	rmmod mali_arbiter
	if [ $? -ne 0 ]
	then
		echo "rmmod mali_arbiter failed" >> /var/log/hobot-gpu-module-ctl.log
		return 1
	fi

	rmmod mali_gpu_partition_control
	if [ $? -ne 0 ]
	then
		echo "rmmod mali_gpu_partition_control failed" >> /var/log/hobot-gpu-module-ctl.log
		return 1
	fi

	rmmod mali_gpu_partition_config
	if [ $? -ne 0 ]
	then
		echo "rmmod mali_gpu_partition_config failed" >> /var/log/hobot-gpu-module-ctl.log
		return 1
	fi

	rmmod mali_gpu_assign
	if [ $? -ne 0 ]
	then
		echo "rmmod mali_gpu_assign failed" >> /var/log/hobot-gpu-module-ctl.log
		return 1
	fi

	rmmod mali_gpu_system
	if [ $? -ne 0 ]
	then
		echo "rmmod mali_gpu_system failed" >> /var/log/hobot-gpu-module-ctl.log
		return 1
	fi

	rmmod mali_gpu_power
	if [ $? -ne 0 ]
	then
		echo "rmmod mali_gpu_power failed" >> /var/log/hobot-gpu-module-ctl.log
		return 1
	fi

}

print_usage()
{
	echo "To insmod gpu ko: -c 1"
	echo "To rmmod gpu ko: -c 2"
}

main()
{
	control_type=0

	# "-n" means to execute this shell script without lock.
	while getopts "c:n" arg
	do
		case $arg in
		c)
			control_type=$OPTARG
			;;
		n)
			no_lock=1
			;;
		?)
			echo "unkonw argument $arg"
			print_usage
			exit 1
		;;
		esac
	done

	if [ $no_lock -ne 1 ]; then
		flock $gpu_rmmod_insmod_lock -c "$0 -c $control_type -n"
		return $?
	fi

	case $control_type in
	1)
		insmod_gpu_modules
		;;
	2)
		rmmod_gpu_modules
		;;
	?)
		echo "unkonw argument $control_type"
		print_usage
		exit 1
	;;
	esac
}

main $*
