#!/bin/bash 
set -x

test_dir=/app/testcase/S03E01_MMC/intergrationtest/script
handle_error() {
    echo "Error occurred. Exit testing."
    exit 1
}

trap 'handle_error' ERR

mmc_test_ios () {
	cat /sys/kernel/debug/mmc0/ios | grep "mmc HS400"
}

mmc_test_emmc_cmdq () {
	cmdq_status=$(cat /sys/class/mmc_host/mmc0/mmc0\:0001/cmdq_en)
	if [ x"${cmdq_status}" == x"1" ];then
		return
	else
		exit 1
	fi
}

mmc_test_tuning_training () {
	echo 999 > /sys/kernel/debug/mmc0/phy/training
}

mmc_test_emmc_rootfs () {
	ls /bin/mkdir
	ls /usr/bin/umount
	ls /usr/sbin/mkfs.ext4
	ls /usr/sbin/fsck.ext4
}

mmc_test_emmc_gpt () {
	fdisk -l /dev/mmcblk0 | grep "Disklabel type: gpt"
}

mmc_test_emmc_blk_dev () {
	ls /dev/mmcblk0
	ls /dev/block/platform/by-name/map
}

mmc_test_emmc_blk_read () {
	dd if=/dev/block/platform/by-name/map of=/tmp/mmc_blk_read.bin bs=1M count=1
}

mmc_test_emmc_blk_write () {
	dd if=/tmp/mmc_blk_read.bin of=/dev/block/platform/by-name/map bs=1M
}

mmc_test_emmc_ext4_format () {
	dd if=/dev/zero of=/map/ext4_testfile bs=1M count=128
	mkfs.ext4 -F /map/ext4_testfile
	fsck.ext4 -y -f /map/ext4_testfile
	rm -rf /map/ext4_testfile
}

mmc_test_emmc_ext4_file_op () {
	touch /map/mmc_file_op_test.txt
	echo "mmc test" > /map/mmc_file_op_test.txt
	cat /map/mmc_file_op_test.txt
	rm /map/mmc_file_op_test.txt
}

mmc_test_emmc_ext4_discard () {
	mount | grep log | grep discard
}

mmc_test_emmc_ext4_iozone () {
	dd if=/dev/zero of=/map/testfile bs=1M count=1024
	fio --name=randrw --ioengine=libaio --rw=randrw --direct=1 --size=1G --filename=/map/testfile
	rm -rf /map/testfile
}

mmc_test_emmc_fusa () {
	echo "mmc fusa test: [inject Transaction timeout ERR]"
	stl_service_tool -F 1 -m 560 -f 6 -c 3
	cat /log/usr/message | tail -n 200 | grep "try to inject err:Transaction timeout ERR"
	if [ $? -ne 0 ];then
		exit 1
	fi
	sleep 1

	echo "mmc fusa test: [inject SRAM Uncorrectable ERR]"
	stl_service_tool -F 1 -m 560 -f 6 -c 4
	cat /log/usr/message | tail -n 200 | grep "try to inject err:SRAM Uncorrectable ERR"
	if [ $? -ne 0 ];then
		exit 1
	fi
	sleep 1

	echo "mmc fusa test: [inject sram correctable]"
	stl_service_tool -F 1 -m 560 -f 6 -c 5
	cat /log/usr/message | tail -n 200 | grep "try to inject err:SRAM Correctable ERR"
	if [ $? -ne 0 ];then
		exit 1
	fi
	sleep 1

	echo "mmc fusa test: [inject SD/eMMC Protocol Check ERR]"
	stl_service_tool -F 1 -m 560 -f 6 -c 6
	cat /log/usr/message | tail -n 200 | grep "try to inject err:SD/eMMC Protocol Check ERR"
	if [ $? -ne 0 ];then
		exit 1
	fi
	sleep 1

	echo "mmc fusa test: [inject IP Integrity Check ERR]"
	stl_service_tool -F 1 -m 560 -f 6 -c 7
	cat /log/usr/message | tail -n 200 | grep "try to inject err:IP Integrity Check ERR"
	if [ $? -ne 0 ];then
		exit 1
	fi
	sleep 1

	echo "mmc fusa test: [inject Data and address path ERR]"
	stl_service_tool -F 1 -m 560 -f 6 -c 8
	cat /log/usr/message | tail -n 200 | grep "try to inject err:Data and address path ERR"
	if [ $? -ne 0 ];then
		exit 1
	fi
	sleep 1

	echo "mmc fusa test: [inject Config Status Register ERR]"
	stl_service_tool -F 1 -m 560 -f 6 -c 9
	cat /log/usr/message | tail -n 200 | grep "try to inject err:Config Status Register ERR"
	if [ $? -ne 0 ];then
		exit 1
	fi
	sleep 1
}

while getopts ":i:" opt; do
  case $opt in
    i)
      test_mode=$OPTARG
      ;;
    \?)
      echo "Invalid option: -$OPTARG" >&2
      ;;
  esac
done

mmc_test_all () {
	mmc_test_ios
	sleep 3
#	mmc_test_emmc_cmdq
	sleep 3
	mmc_test_tuning_training
	sleep 3
	mmc_test_emmc_rootfs
	sleep 3
	mmc_test_emmc_gpt
	sleep 3
	mmc_test_emmc_blk_dev
	sleep 3
	mmc_test_emmc_blk_read
	sleep 3
	mmc_test_emmc_blk_write
	sleep 3
	mmc_test_emmc_ext4_format
	sleep 3
	mmc_test_emmc_ext4_file_op
	sleep 3
	mmc_test_emmc_ext4_discard
	sleep 3
	mmc_test_emmc_ext4_iozone
}

case $test_mode in 
	"all")
		echo "mmc boot test mode [$test_mode]"
		mmc_test_all
		;;
	"ios")
		echo "mmc boot test mode [$test_mode]"
		mmc_test_ios
#		mmc_test_emmc_cmdq
		;;
	"tuning")
		echo "mmc boot test mode [$test_mode]"
		mmc_test_tuning_training
		;;
	"rootfs")
		echo "mmc boot test mode [$test_mode]"
		mmc_test_emmc_rootfs
		;;
	"gpt")
		echo "mmc boot test mode [$test_mode]"
		mmc_test_emmc_gpt
		;;
	"blk")
		echo "mmc boot test mode [$test_mode]"
		mmc_test_emmc_blk_dev
		mmc_test_emmc_blk_read
		mmc_test_emmc_blk_write
		;;
	"ext4")
		echo "mmc boot test mode [$test_mode]"
		mmc_test_emmc_ext4_format
		mmc_test_emmc_ext4_file_op
		mmc_test_emmc_ext4_discard
		;;
	"iozone")
		echo "mmc boot test mode [$test_mode]"
		mmc_test_emmc_ext4_iozone
		;;
	"fusa")
		echo "mmc boot test mode [$test_mode]"
		mmc_test_emmc_fusa
		;;
	*)
		echo "fastboot flash mode [none]"
		echo "no test to be run, exit"
		exit 0
        ;;
esac
