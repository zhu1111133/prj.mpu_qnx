#!/bin/bash

function veritysetup_mount () {
	local PART_NAME=$1
	local hbfstab=/etc/hb-target-fstab
	local mountpoint=$(cat ${hbfstab} | grep ${PART_NAME}_cur | awk '{print $2}')
	mkdir -p ${mountpoint}
	mount -o ro /dev/mapper/${PART_NAME} ${mountpoint}
	sed -i "/${PART_NAME}_cur/d" "${hbfstab}"
}

function veritysetup_partition() {
	local PART_NAME=$1
	local CONFIG_FILE="/etc/hbverity/${PART_NAME}_hash_info.txt"

	local UUID=$(grep "UUID:" $CONFIG_FILE | awk '{print $2}')
	local Hash_type=$(grep "Hash type:" $CONFIG_FILE | awk '{print $3}')
	local Data_blocks=$(grep "Data blocks:" $CONFIG_FILE | awk '{print $3}')
	local Data_block_size=$(grep "Data block size:" $CONFIG_FILE | awk '{print $4}')
	local Hash_block_size=$(grep "Hash block size:" $CONFIG_FILE | awk '{print $4}')
	local Hash_algorithm=$(grep "Hash algorithm:" $CONFIG_FILE | awk '{print $3}')
	local Salt=$(grep "Salt:" $CONFIG_FILE | awk '{print $2}')
	local Root_hash=$(grep "Root hash:" $CONFIG_FILE | awk '{print $3}')

	local hashoffset=$(( ${Data_blocks} * ${Data_block_size} ))
	local targetdev=/dev/block/platform/by-name/${PART_NAME}_cur

	veritysetup --restart-on-corruption --hash-offset=${hashoffset} open ${targetdev} ${PART_NAME} ${targetdev} ${Root_hash}
	if [ $? != 0 ];then
		echo "veritysetup ${PART_NAME} failed"
		reboot "dm-verity device corrupted"
	fi
}

grep -q "bootverify" /proc/cmdline
if [ $? != 0 ];then
	exit
fi

hash_verify_dir=/etc/hbverity/
for file in "$hash_verify_dir"*
do
  if [[ "$file" == *"_hash_info.txt" ]]
  then
    filename=$(basename "$file")
    partname=${filename%_hash_info.txt}
    echo "$partname"
	veritysetup_partition $partname
	veritysetup_mount $partname
  fi
done
