#!/bin/zsh

param=""

cat /sys/class/boardinfo/bootdevice_name | grep -q scsi && {
	ufs_device=$(cd /sys/devices/platform/soc/ && ls -d *ufs)
	param="-r ${ufs_device}"
}

type="-emu-rpmb"

/usr/sbin/tee-supplicant${type} ${(z)param}

