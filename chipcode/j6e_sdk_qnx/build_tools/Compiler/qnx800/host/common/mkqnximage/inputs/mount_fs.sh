#!/bin/sh
#include "inputs/definitions.inc"

# Checks the magic number in the superblock to identify a file system
# check_magic <block-dev> <offset> <magic>
#    <block-dev>  Path to block device containing file system
#    <offset>     Offset to location of magic value in file system
#    <magic>      Expected value (constant reversed and expressed as an octal string)
function check_magic
{
	# Output everything to files and compare the files.
	dd if=$1 bs=1 skip=$2 count=4 >/dev/shmem/fs-magic1 2>/dev/null
	print -Re $3 >/dev/shmem/fs-magic2
	[ $(</dev/shmem/fs-magic1) = $(</dev/shmem/fs-magic2) ]
}


echo "---> Mounting file systems"

if [ -e /data -a -e /system ]; then
	exit 0
fi

#if defined(__OPT_PART_SIZES__) && ! defined(OPT_PART_SIZES_full)
expandfs.sh
#endif

mount -t __BOOT_TYPE__ __BOOT_PART__ /boot
if [ -e /boot/onboot ]; then
	echo Running onboot script
	ksh /boot/onboot
fi

mount -t qnx6 __DATA_OPTIONS__ __DATA_PART__ __DATA_MOUNT_PT__ __MOUNT_STDERR__

if [ -e __SYSTEM_PART_QTD__ ]; then
	# Mounting a QTD protected file system is a two step process.  First mount the QTD
	# container and then the file system contained within
	mount -t qtd -o key=__IFS_PATH__/qtd_public_key.pem __SYS_TRUST_OPT__ __SYSTEM_PART_QTD__ __SYSTEM_PART_QTD__-fs
	if check_magic __SYSTEM_PART_QTD__-fs 8192 "\0042\0021\0031\0150"; then
		mount -t qnx6 -o noatime __SYS_TRUST_OPT__ __SYSTEM_PART_QTD__-fs /system
	elif check_magic __SYSTEM_PART_QTD__-fs 0 "\0377\0272\0377\0261"; then
		mount -t qcfs __SYS_TRUST_OPT__ __SYSTEM_PART_QTD__-fs /system
	else
		echo "Don't recognise the filesystem"
	fi
	rm -f /dev/shmem/fs-magic*
elif [ -e __SYSTEM_PART_QTSAFEFS__ ]; then
    qtsafefsd -o key=__IFS_PATH__/qtsafefs_public_key.pem __SYS_TRUST_OPT__ __SYSTEM_PART_QTSAFEFS__ /system
elif [ -e __SYSTEM_PART_QCFS__ ]; then
	mount -t qcfs __SYS_TRUST_OPT__ __SYSTEM_PART_QCFS__ /system
else # QNX6
	mount -t qnx6 -o noatime __SYS_TRUST_OPT__ __SYSTEM_PART_QNX6__ /system __MOUNT_STDERR__
fi

/system/xbin/cleanup_tmp
