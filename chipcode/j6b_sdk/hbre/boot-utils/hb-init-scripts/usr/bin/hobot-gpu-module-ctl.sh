#!/bin/zsh

script_path=$(realpath "$0")
gpu_rmmod_insmod_lock="/tmp/$(basename "$0").lock"
if [ ! -f "$gpu_rmmod_insmod_lock" ]; then
	install -m 666 /dev/null $gpu_rmmod_insmod_lock
fi

no_lock=0
repeat_count=0

insmod_gpu_modules()
{
	if [ -e "/var/log/hobot-gpu-module-ctl.log" ] && [ $(wc -l < "/var/log/hobot-gpu-module-ctl.log") -gt 100000 ]; then
		rm -rf /var/log/hobot-gpu-module-ctl.log
	fi

	if [ -e "/var/log/hobot-gpu-module-ctl-debug.log" ] && [ $(wc -l < /var/log/hobot-gpu-module-ctl-debug.log) -gt 100000 ]; then
		rm -rf /var/log/hobot-gpu-module-ctl-debug.log
	fi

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
	if [ $? -ne 0 ]; then
		echo "modprobe mali_gpu_power failed" >> /var/log/hobot-gpu-module-ctl.log
		return 1
	fi

	modprobe mali_gpu_system
	if [ $? -ne 0 ]; then
		echo "modprobe mali_gpu_system failed" >> /var/log/hobot-gpu-module-ctl.log
		return 1
	fi

	modprobe mali_gpu_assign ptm_config='A:S0:P0:W0'
	if [ $? -ne 0 ]; then
		echo "modprobe mali_gpu_assign failed" >> /var/log/hobot-gpu-module-ctl.log
		return 1
	fi

	modprobe mali_gpu_partition_config
	if [ $? -ne 0 ]; then
		echo "modprobe mali_gpu_partition_config failed" >> /var/log/hobot-gpu-module-ctl.log
		return 1
	fi

	modprobe mali_gpu_partition_control
	if [ $? -ne 0 ]; then
		echo "modprobe mali_gpu_partition_control failed" >> /var/log/hobot-gpu-module-ctl.log
		return 1
	fi

	modprobe mali_arbiter
	if [ $? -ne 0 ]; then
		echo "modprobe mali_arbiter failed" >> /var/log/hobot-gpu-module-ctl.log
		return 1
	fi

	modprobe mali_gpu_resource_group
	if [ $? -ne 0 ]; then
		echo "modprobe mali_gpu_resource_group failed" >> /var/log/hobot-gpu-module-ctl.log
		return 1
	fi

	# J6E has 1 slice(slice0), J6P has 2 slices(slice0 and slice1)
	gpu_slice_mask="0x1"
	if [ -d "/sys/bus/platform/devices/260a0000.gpu_resource_group/arbiter/slices/slice1" ]; then
		gpu_slice_mask="0x3"
	fi

	# Wait up to 20x0.1s for active_slices and assigned_access_windows
	while ((repeat_count < 20));do
		if [ -e "/sys/bus/platform/devices/260a0000.gpu_resource_group/arbiter/partitions/partition0/active_slices" ] &&\
		   [ -e "/sys/bus/platform/devices/260a0000.gpu_resource_group/arbiter/partitions/partition0/assigned_access_windows" ]; then
			break
		fi
		sleep 0.1
		((repeat_count++))
		echo "sleep 0.1*$repeat_count for active_slices and assigned_access_windows." >> /var/log/hobot-gpu-module-ctl-debug.log
	done

	if [ ! -e "/sys/bus/platform/devices/260a0000.gpu_resource_group/arbiter/partitions/partition0/active_slices" ]; then
		echo "active_slices control path dose not exists after 2 seconds' sleep." >> /var/log/hobot-gpu-module-ctl.log
	fi
	if [ ! -e "/sys/bus/platform/devices/260a0000.gpu_resource_group/arbiter/partitions/partition0/assigned_access_windows" ]; then
		echo "assigned_access_windows control path dose not exists after 2 seconds' sleep." >> /var/log/hobot-gpu-module-ctl.log
	fi

	echo ${gpu_slice_mask} > /sys/bus/platform/devices/260a0000.gpu_resource_group/arbiter/partitions/partition0/active_slices
	echo "0x1" > /sys/bus/platform/devices/260a0000.gpu_resource_group/arbiter/partitions/partition0/assigned_access_windows
	readback_gpu_slice=$(cat /sys/bus/platform/devices/260a0000.gpu_resource_group/arbiter/partitions/partition0/active_slices)
	readback_gpu_aw=$(cat /sys/bus/platform/devices/260a0000.gpu_resource_group/arbiter/partitions/partition0/assigned_access_windows)
	if [ "$readback_gpu_slice" != "$gpu_slice_mask" ] || [ "$readback_gpu_aw" != "0x1" ]; then
		if [ ! -e "/sys/bus/platform/devices/260a0000.gpu_resource_group/arbiter/partitions/partition0/active_slices" ]; then
			echo "active_slices control path dose not exists." >> /var/log/hobot-gpu-module-ctl.log
		fi
		if [ ! -e "/sys/bus/platform/devices/260a0000.gpu_resource_group/arbiter/partitions/partition0/assigned_access_windows" ]; then
			echo "assigned_access_windows control path dose not exists." >> /var/log/hobot-gpu-module-ctl.log
		fi
		echo "$readback_gpu_slice:$readback_gpu_aw(active_slices:assigned_access_windows) is not equal to $gpu_slice_mask:0x1" >> /var/log/hobot-gpu-module-ctl.log
	fi

	modprobe mali_gpu_aw
	if [ $? -ne 0 ]; then
		echo "modprobe mali_gpu_aw failed" >> /var/log/hobot-gpu-module-ctl.log
		return 1
	fi

	modprobe mali_kbase
	if [ $? -ne 0 ]; then
		echo "modprobe mali_kbase failed" >> /var/log/hobot-gpu-module-ctl.log
		return 1
	fi
}

rmmod_gpu_modules()
{
	if [ -d "/sys/module/mali_kbase" ]; then
		rmmod mali_kbase
		if [ $? -ne 0 ]; then
			echo "rmmod mali_kbase failed" >> /var/log/hobot-gpu-module-ctl.log
			return 1
		fi
	else
		echo "mali_kbase not exists, no need to rmmod" >> /var/log/hobot-gpu-module-ctl.log
	fi

	if [ -d "/sys/module/mali_gpu_aw" ]; then
		rmmod mali_gpu_aw
		if [ $? -ne 0 ]; then
			echo "rmmod mali_gpu_aw failed" >> /var/log/hobot-gpu-module-ctl.log
			return 1
		fi
	else
		echo "mali_gpu_aw not exists, no need to rmmod" >> /var/log/hobot-gpu-module-ctl.log
	fi

	if [ -d "/sys/module/mali_gpu_resource_group" ]; then
		rmmod mali_gpu_resource_group
		if [ $? -ne 0 ]; then
			echo "rmmod mali_gpu_resource_group failed" >> /var/log/hobot-gpu-module-ctl.log
			return 1
		fi
	else
		echo "mali_gpu_resource_group not exists, no need to rmmod" >> /var/log/hobot-gpu-module-ctl.log
	fi

	if [ -d "/sys/module/mali_arbiter" ]; then
		rmmod mali_arbiter
		if [ $? -ne 0 ]; then
			echo "rmmod mali_arbiter failed" >> /var/log/hobot-gpu-module-ctl.log
			return 1
		fi
	else
		echo "mali_arbiter not exists, no need to rmmod" >> /var/log/hobot-gpu-module-ctl.log
	fi

	if [ -d "/sys/module/mali_gpu_partition_control" ]; then
		rmmod mali_gpu_partition_control
		if [ $? -ne 0 ]; then
			echo "rmmod mali_gpu_partition_control failed" >> /var/log/hobot-gpu-module-ctl.log
			return 1
		fi
	else
		echo "mali_gpu_partition_control not exists, no need to rmmod" >> /var/log/hobot-gpu-module-ctl.log
	fi

	if [ -d "/sys/module/mali_gpu_partition_config" ]; then
		rmmod mali_gpu_partition_config
		if [ $? -ne 0 ]; then
			echo "rmmod mali_gpu_partition_config failed" >> /var/log/hobot-gpu-module-ctl.log
			return 1
		fi
	else
		echo "mali_gpu_partition_config not exists, no need to rmmod" >> /var/log/hobot-gpu-module-ctl.log
	fi

	if [ -d "/sys/module/mali_gpu_assign" ]; then
		rmmod mali_gpu_assign
		if [ $? -ne 0 ]; then
			echo "rmmod mali_gpu_assign failed" >> /var/log/hobot-gpu-module-ctl.log
			return 1
		fi
	else
		echo "mali_gpu_assign not exists, no need to rmmod" >> /var/log/hobot-gpu-module-ctl.log
	fi

	if [ -d "/sys/module/mali_gpu_system" ]; then
		rmmod mali_gpu_system
		if [ $? -ne 0 ]; then
			echo "rmmod mali_gpu_system failed" >> /var/log/hobot-gpu-module-ctl.log
			return 1
		fi
	else
		echo "mali_gpu_system not exists, no need to rmmod" >> /var/log/hobot-gpu-module-ctl.log
	fi

	if [ -d "/sys/module/mali_gpu_power" ]; then
		rmmod mali_gpu_power
		if [ $? -ne 0 ]; then
			echo "rmmod mali_gpu_power failed" >> /var/log/hobot-gpu-module-ctl.log
			return 1
		fi
	else
		echo "mali_gpu_power not exists, no need to rmmod" >> /var/log/hobot-gpu-module-ctl.log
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
		flock $gpu_rmmod_insmod_lock -c "zsh $script_path -c $control_type -n"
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
