#!/bin/bash

function output() {
    echo "mount: $1" > /dev/kmsg &
	echo "mount: $1"
}

function link_mtd() {
	modprobe mtd
	grep -q hobotboot.secureboot=1 /proc/cmdline && modprobe hobot_vspi
	grep -q hobotboot.secureboot=1 /proc/cmdline || modprobe hobot_vspi_debug
	/etc/init.d/by-name.sh mtd
}

function check_ext4_partition()
{
	local partline="$1"
	local device_path=$(echo "${partline}" | awk '{print $1}')
	local part_point=$(echo "${partline}" | awk '{print $2}')
	local read_only_part=$(echo "${partline}" | grep -w "ro")

	if [ ! -e "${device_path}" ]; then
		output "ERR: ${device_path} is not exists"
		return
	fi

	mkdir -p "${part_point}"

	if [ -n "${read_only_part}" ]; then
		# for readonly part, if use fsck.ext4 -yf, will affect ota diff update
		fsck.ext4 -nf ${device_path}
		local ret=$?
		output "INFO: ${device_path} nf fsck result: ${ret}"
		if [ ${ret} -ne 0 ]; then
			fsck.ext4 -yf ${device_path}
			echo "mount -t ext4 -o ro ${device_path} ${part_point}"
			mount -t ext4 -o ro ${device_path} ${part_point}
			if [ $? -ne 0 ]; then
				local part_name=${device_path##*/}
				part_name=${part_name%_cur*}
				mkfs.ext4 -O 64bit -L "${part_name}" -F "${device_path}"
				sync
			fi
			umount ${part_point}
		fi
	else
		fsck.ext4 -yf ${device_path}
		local ret=$?
		output "INFO: ${device_path} yf fsck result: ${ret}"
		if [ ${ret} -ne 0 ]; then
			echo "mount -t ext4 -o ro ${device_path} ${part_point}"
			mount -t ext4 -o ro ${device_path} ${part_point}
			if [ $? -ne 0 ]; then
				local part_name=${device_path##*/}
				part_name=${part_name%_cur*}
				mkfs.ext4 -O 64bit -L "${part_name}" -F "${device_path}"
				sync
			fi
			umount ${part_point}
		fi
	fi
}

function setlabels()
{
	mount_point=$1
	mount=`cat /proc/mounts |grep -w "/${mount_point}" |awk '{print $2}'`
	if [ -n "$mount" ]; then
	    contexts=`getfattr -n security.selinux /${mount_point} |grep unlabeled`
	    if [ -n "$contexts" ]; then
	        #set context
			echo "set selinux labels for /${mount_point}..."
	        fixfiles restore /${mount_point} > /dev/null 2>&1
	    fi
	fi
}

link_mtd &
/etc/init.d/by-name.sh

cat /sys/class/boardinfo/bootdevice_name | grep -q scsi || {
	##training for eMMC
	echo "start eMMC training..."
	echo 999 > /sys/kernel/debug/mmc0/phy/training
}

cp /etc/hb-fstab /etc/hb-target-fstab

grep -q hobotboot.secureboot=1 /proc/cmdline && /usr/bin/hobot-verifysetup.sh

IFSOLD=$IFS
IFS=$'\n'
for line in $(awk '/ ext4 /{print $0}' /etc/hb-target-fstab); do
	check_ext4_partition "${line}" &
done
wait
IFS=$IFSOLD

mount -a --fstab /etc/hb-target-fstab

if [ -d "/userdata" ]; then
	if [ ! -d "/userdata/data" ]; then
		mkdir -p /userdata/data
	fi
	ln -sf /userdata/data /
fi

# set init selinux file context for rw partitions
if [ -f "/sys/class/boardinfo/soc_name" ]; then
	soc_name="$(cat /sys/class/boardinfo/soc_name)"
	if echo "$soc_name" | grep -qE 'J6P';then
		if [ -d "/sys/fs/selinux" ];then
			setlabels userdata
			setlabels ota
			setlabels map
			setlabels app_param
			setlabels log
			setlabels backhaul
			restorecon /data
			restorecon /etc
			restorecon /media
			if [ -d "/media/root-rw" ]; then
				restorecon /media/root-rw
			fi
		fi
	fi
fi

echo "Open period check func"
stl_service_tool -F 10 -o 1 &
