#!/bin/bash

MD_NAME="minidump.bin"
MD_MAGIC=0x504D5544     #character 'DUMP' in reverse order
MD_MAX_LEN=209715200    #200MB
MD_MAX_NUM=5
MD_DIR=/map/minidump
MD_SYS_PREFIX=/sys/devices/platform/minidump

function output()
{
	echo "hobot-minidump: $1"
	echo "hobot-minidump: $1" > /dev/kmsg
}

function store_minidump()
{
	if [ -n "$(grep minidump_enable=1 /proc/cmdline)" ]; then
		modprobe minidump
		local BOOTREASON=$(awk '{print $3}' /sys/kernel/debug/reboot_reason/reboot_reason)
		if [ "${BOOTREASON}" != "kpanic" ]; then
			return 0
		fi

		# generate file name
		mkdir -p ${MD_DIR}/
		cd ${MD_DIR}/
		local serial_number=$(ls -1dv *-minidump-* 2> /dev/null | tail -n 1 | awk -F '-' '{print $1 + 1}')
		if [ -z "${serial_number}" ]; then
			serial_number=0
		fi
		local ts=$(date +%Y_%m_%d_%H_%M_%S)
		local dir="${MD_DIR}/${serial_number}-minidump-${ts}"

		# store minidump
		local md_part_name=$(cat ${MD_SYS_PREFIX}/temp_store_part)
		local md_part=/dev/block/platform/by-name/${md_part_name}
		if [ ! -e ${md_part} ]; then
			output "minidump store partition ${md_part} not found"
			return 0
		fi
		local magic=$(hexdump -e '"%X"' ${md_part} -n 4)
		if [ "0x${magic}" != "${MD_MAGIC}" ]; then
			output "minidump data magic 0x${magic} invalid"
			return 1
		fi
		local len=$(hexdump -s 20 -e '"%d"' ${md_part} -n 4)
		if [ ${len} -gt ${MD_MAX_LEN} ]; then
			output "minidump size ${len} greater than ${MD_MAX_LEN}, invalid!"
			# clear minidump magic
			dd if=/dev/zero of=${md_part} bs=4 count=1
			return 1
		fi
		output "store minidump data ${len} bytes from ${md_part} to ${dir}/${MD_NAME}"
		mkdir -p ${dir}
		dd if=${md_part} of=${dir}/${MD_NAME} bs=${len} count=1
		# clear the minidump header
		dd if=/dev/zero of=${md_part} bs=4 count=1

		# delete old minidump
		local count=$(ls -1dv ${MD_DIR}/*-minidump-* 2> /dev/null | wc -l)
		while [ ${count} -gt ${MD_MAX_NUM} ]; do
			local deldir_name=$(ls -ldv ${MD_DIR}/*-minidump-* 2> /dev/null | grep "^d" -m 1 | awk '{print $9}')
			rm -rf ${deldir_name}
			count=$(ls -1dv ${MD_DIR}/*-minidump-* 2> /dev/null | wc -l)
		done
		sync
	fi
}

store_minidump
