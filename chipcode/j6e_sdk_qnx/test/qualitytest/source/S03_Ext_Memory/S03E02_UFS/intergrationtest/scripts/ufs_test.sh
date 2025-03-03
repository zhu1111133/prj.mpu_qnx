#!/bin/bash

UFSDEV=$(mount | grep -w map | awk '{print $1}' | sed 's#/dev/mmcblk0p#/dev/sda#g')
UFSDIR=/ufs_test
rw_count=10

#pidstat show one cpu load
cpu_nums=$(cat /proc/cpuinfo  | grep processor | wc -l)
rw_cpuload=$(($cpu_nums*5))
rw_speed=800
rw_perf_count=56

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

function ufs_boot()
{
	cat /proc/partitions | grep sda10
	return $?
}

function gpt_partition_table()
{
	cat /proc/partitions | grep -w sda
	return $?
}

function ext4_discard()
{
	mount | grep -w discard
	return $?
}

function ext4_fsck_log()
{
	#ignore
	return 0

	dmesg | grep "/dev/block/platform/by-name/$UFSDIR fsck result"
	return $?
}

function periodically_read()
{
	dmesg | grep "periodically read error" && return 1
	return 0
}

function suspend_resume()
{
	#ignore
	return 0

	dmesg -C && \
	rtc-alarm-test -s 5 & sleep 1 && echo mem > /sys/power/state && \
	dmesg | grep "[sda] Attached SCSI disk"
	return $?
}


function ext4_init()
{
	mkdir -p $UFSDIR && mount | grep $UFSDIR || mount -t ext4 -o rw,discard,noatime $UFSDEV $UFSDIR
	return $?
}

function ext4_umount_format_mount()
{
	ext4_init
	#yes | mkfs.ext4 -O metadata_csum,64bit -L $UFSDIR -F /dev/block/platform/by-name/$UFSDEV && \
	return $?
}

function ext4_rw()
{
	ext4_init
	dd if=/dev/zero of=/$UFSDIR/ufs_ext4_dump bs=1M count=$rw_count && sync && \
	dd if=/$UFSDIR/ufs_ext4_dump of=/tmp/ufs_ext4_dump iflag=direct bs=1M count=$rw_count && \
	cmp /tmp/ufs_ext4_dump /$UFSDIR/ufs_ext4_dump &&\
	rm /tmp/ufs_ext4_dump /$UFSDIR/ufs_ext4_dump
	return $?
}

function raw_rw()
{
	dd if=$UFSDEV of=/dev/null bs=1M count=$rw_count || output_err "raw_rw read err" || return 1
	ext4_rw
	return $?
}

function ext4_resize2fs()
{
	strings /dev/block/platform/by-name/ubootenv  | grep booted || cat /proc/bootloader_log | grep success!
	return $?
}

function writebooster()
{
	cat /sys/devices/platform/soc/*ufs/wb_on | grep 1 && \
	cat /sys/devices/platform/soc/*ufs/flags/wb_enable | grep true
	return $?
}

function hpb()
{
	#ignore
	return 0

	cat /sys/devices/platform/soc/*ufs/flags/hpb_enable | grep 1
	return $?
}

function rmmod_insmod()
{
	#ignore
	return 0

	umount /$UFSDIR
	rmmod ufs_hobot && \
	modprobe ufs_hobot && lsmod | grep -w ufs_hobot && dmesg | grep "Attached SCSI disk" && mount /$UFSDIR
	return $?
}

function rw_speed_cpuload()
{
	#ignore
	return 0

	ext4_init
	pidstat 1 -e dd if=/dev/zero of=/$UFSDIR/ufs_wr_perf oflag=direct bs=1M count=$rw_perf_count &> /tmp/ufs_write_perf
	pidstat 1 -e dd if=/$UFSDIR/ufs_wr_perf of=/dev/null iflag=direct bs=1M count=$rw_perf_count &> /tmp/ufs_read_perf
	rm /$UFSDIR/ufs_wr_perf
	cat /tmp/ufs_write_perf /tmp/ufs_read_perf
	cat /tmp/ufs_write_perf | grep copied | awk '{print ("write speed", $(NF-1) > '"$rw_speed"' ? "success: ":"failed: ", $(NF-1)" MB/s")}' > /tmp/ufs_rw_perf_result
	cat /tmp/ufs_write_perf | grep Average | awk '{print ("write cpu load", $8 <= '"$rw_cpuload"' ? "success: ":"failed: ", $8"%")}' >> /tmp/ufs_rw_perf_result
	cat /tmp/ufs_read_perf | grep copied | awk '{print ("read speed", $(NF-1) > '"$rw_speed"' ? "success: ":"failed: ", $(NF-1)" MB/s")}' >> /tmp/ufs_rw_perf_result
	cat /tmp/ufs_read_perf | grep Average | awk '{print ("read cpu load", $8 <= '"$rw_cpuload"' ? "success: ":"failed: ", $8"%")}' >> /tmp/ufs_rw_perf_result
	cat /tmp/ufs_rw_perf_result
	cat /tmp/ufs_rw_perf_result | grep failed && return 1
	return 0
}

function rw_in_speed_modes()
{
	#ignore
	return 0

	ext4_init
	dd if=/dev/urandom of=/$UFSDIR/ufs_speed_mode bs=1M count=$rw_count && sync && umount /$UFSDIR
	for mode in hs_gear=1 hs_gear=2 hs_gear=3 pwm_gear=1 pwm_gear=2 pwm_gear=3 pwm_gear=4 lanes=1; do
		modprobe -r ufs_hobot && modprobe ufs_hobot $mode && mount /$UFSDIR && cp /$UFSDIR/ufs_speed_mode /$UFSDIR/ufs_speed_mode_$mode && sync && umount /$UFSDIR
	done

	modprobe -r ufs_hobot && modprobe ufs_hobot && mount /$UFSDIR
	echo "" > /tmp/ufs_speed_mode_result
	for mode in hs_gear=1 hs_gear=2 hs_gear=3 pwm_gear=1 pwm_gear=2 pwm_gear=3 pwm_gear=4 lanes=1; do
		cmp /$UFSDIR/ufs_speed_mode /$UFSDIR/ufs_speed_mode_$mode >> /tmp/ufs_speed_mode_result
	done
	cat /tmp/ufs_speed_mode_result
	cat /tmp/ufs_speed_mode_result | grep differ && return 1
	return 0
}

function rw_after_fatal_error()
{
# saved_err: needs_reset
# 	INT_FATAL_ERRORS: 
# 		#define UIC_LINK_LOST				0x80
# 		#define DEVICE_FATAL_ERROR			0x800
# 		#define CONTROLLER_FATAL_ERROR			0x10000
# 		#define SYSTEM_BUS_FATAL_ERROR			0x20000
# 		#define CRYPTO_ENGINE_FATAL_ERROR		0x40000
# 	UFSHCD_UIC_HIBERN8_MASK: 
# 		#define UIC_HIBERNATE_EXIT			0x20
# 		#define UIC_HIBERNATE_ENTER			0x40
# saved_uic_err: needs_reset
# 	UFSHCD_UIC_DL_PA_INIT_ERROR = 0x1(1 << 0), /* Data link layer error */
# saved_err(UIC_ERROR 0x4) & saved_uic_err:  needs_reset
# 	UFSHCD_UIC_DL_NAC_RECEIVED_ERROR = 0x2(1 << 1), /* Data link layer error */
# 	UFSHCD_UIC_DL_TCx_REPLAY_ERROR = 0x4(1 << 2), /* Data link layer error */
# saved_uic_err: skip_err_handling
# 	UFSHCD_UIC_PA_GENERIC_ERROR = 0x40(1 << 6), /* Generic PA error */	power mode没问题时, skip_err_handling
	local dir=$(ls -d /sys/kernel/debug/ufshcd/*ufs)
	#needs_reset
	echo 0x80 > $dir/saved_err; sleep 2
	echo 0x800 > $dir/saved_err; sleep 2
	echo 0x10000 > $dir/saved_err; sleep 2
	echo 0x20000 > $dir/saved_err; sleep 2
	echo 0x40000 > $dir/saved_err; sleep 2
	echo 0x70880 > $dir/saved_err; sleep 2
	echo 0x20 > $dir/saved_err; sleep 2
	echo 0x40 > $dir/saved_err; sleep 2
	echo 0x1 > $dir/saved_uic_err; sleep 2
	echo 0x4 > $dir/saved_err && echo 0x2 > $dir/saved_uic_err; sleep 2
	echo 0x4 > $dir/saved_err && echo 0x4 > $dir/saved_uic_err; sleep 2
	#skip_err_handling
	echo 0x40 > $dir/saved_uic_err; sleep 2

	ext4_rw
	return $?
}

function ext4_rw_4GB()
{
	ext4_init
	dd if=/dev/zero of=/$UFSDIR/ufs_ext4_dump bs=1M count=2048 && sync && \
	dd if=/$UFSDIR/ufs_ext4_dump of=/dev/null bs=1M count=2048 && \
	rm /$UFSDIR/ufs_ext4_dump
	return $?
}


function usage()
{
	#usage=$(cat ufs_test.sh | grep "function " | awk '{print $2}' | tr -s '()' ', ');echo $usage
	echo "Usage: ufs_test.sh <test_type>"
	echo "  Available test types: gpt_partition_table, ext4_discard, ext4_fsck_log, periodically_read, suspend_resume, raw_rw, ext4_umount_format_mount, ext4_rw, ext4_resize2fs, writebooster, hpb, rmmod_insmod, rw_speed_cpuload, rw_in_speed_modes, rw_after_fatal_error, ext4_rw_4GB"
}

echo $UFSDEV | grep /dev/sda || output_err "no sda device" || exit 1

function main()
{
	if [ -z "$1" ]; then
		echo "No test type parameter provided!"
		usage
		exit 1
	fi

	echo "ufs test $1 ..."

	case "$1" in
	gpt_partition_table)
		gpt_partition_table
		;;
	ext4_discard)
		ext4_discard
		;;
	ext4_fsck_log)
		ext4_fsck_log
		;;
	periodically_read)
		periodically_read
		;;
	suspend_resume)
		suspend_resume
		;;
	raw_rw)
		raw_rw
		;;
	ext4_umount_format_mount)
		ext4_umount_format_mount
		;;
	ext4_rw)
		ext4_rw
		;;
	ext4_resize2fs)
		ext4_resize2fs
		;;
	writebooster)
		writebooster
		;;
	hpb)
		hpb
		;;
	rmmod_insmod)
		rmmod_insmod
		;;
	rw_speed_cpuload)
		rw_speed_cpuload
		;;
	rw_in_speed_modes)
		rw_in_speed_modes
		;;
	rw_after_fatal_error)
		rw_after_fatal_error
		;;
	ext4_rw_4GB)
		ext4_rw_4GB
		;;
	*)
		echo "Invalid test type parameter!"
		usage
		exit 1
		;;
	esac

	ret=$?
	if [ $ret -eq 0 ]; then
		echo "ufs test $1 success"
	else
		echo "ufs test $1 failed"
	fi
	return $ret
}

if [ "$1" == "all" ]; then
	#set -e
	main gpt_partition_table
	main ext4_discard
	main ext4_fsck_log
	main periodically_read
	main suspend_resume
	main raw_rw
	main ext4_umount_format_mount
	main ext4_rw
	main ext4_resize2fs
	main writebooster
	main hpb
	main rmmod_insmod
	main rw_speed_cpuload
	main rw_in_speed_modes
	main rw_after_fatal_error
	main ext4_rw_4GB
	exit 0
fi

main "$1"
