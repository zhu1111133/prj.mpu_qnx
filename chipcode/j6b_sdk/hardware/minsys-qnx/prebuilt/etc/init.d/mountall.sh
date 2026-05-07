#!/bin/sh

blk_dev="hd0"
export by_name_prefix=/userdata/block/platform/by-name
export cmdline=/sys/class/boardinfo/cmdline

partition_name_list=""
partition_uuid_list=""

function get_info
{
	partition_name_list=$(pted -a 1 /dev/$blk_dev show -vv 2>/dev/null | awk '/Name/{print $2}')
	partition_uuid_list=$(pted -a 1 /dev/$blk_dev show -vv 2>/dev/null | awk '/Type GUID/{print $3}')
}

function mount_part
{
	local mount_part_name="$1"

	local partition_index=0
	for part_name in ${partition_name_list[@]};
	do
		if [ "$part_name" == "$1" ]; then
			break
		fi
		let partition_index=partition_index+1
	done

	i=0
	for uuid in ${partition_uuid_list[@]};
	do
		tmp_partition_uuid[$i]=$uuid
		let i=i+1
	done

	partition_uuid=${tmp_partition_uuid[$partition_index]}
	#echo "Get Partition:$1 UUID:$partition_uuid"

	local dev_name="hd0.${partition_uuid}.${mount_part_name}"

	if [ "$mount_part_name" != "app_param" ] && [ "$mount_part_name" != "userdata_custom" ]; then
		mount_part_name=${mount_part_name%_*}
	fi

	if [ "$mount_part_name" == "basesystem" ]; then
		mount_part_name="/usr/hobot"
	fi

	if [ "$mount_part_name" == "bsw" ]; then
		mount_part_name="/opt"
	fi

	# local is_mount=$(mount | grep /$mount_part_name)
	# if [ -n "$is_mount" ]; then
	# 	return 0
	# fi

	if [ -e /dev/$dev_name ]; then
		if [ "$2" != "qtd" ]; then
        if [ "$mount_part_name" == "calib" ]; then
            mount -t qnx6 -o ro,noatime /dev/$dev_name /$mount_part_name
        else
            mount -t qnx6 -o noatime /dev/$dev_name /$mount_part_name
        fi
			if [ $? -ne 0 ]; then
				chkqnx6fs -wpf /dev/$dev_name > /dev/null 2>&1
				echo "chkqnx6fs /dev/$dev_name $?"
				mount -t qnx6 -o noatime /dev/$dev_name /$mount_part_name
				if [ $? -ne 0 ]; then
					mkqnx6fs -q /dev/$dev_name
					mount -t qnx6 -o noatime /dev/$dev_name /$mount_part_name
					if [ $? -eq 0 ]; then
						echo "format and mount /dev/$dev_name on /$mount_part_name successfully"
					fi
				fi
			fi
		else
			echo "qtd mount $mount_part_name dev_name=$dev_name"
			if grep -q "kms_on" /etc/version 2>/dev/null; then
				echo "kms_on is found in version, use kms key for qtd"
				qtd_key="/etc/init.d/ec_public_key_kms.pem"
			else
				echo "kms_on not found in version, use default key for qtd"
				qtd_key="/etc/init.d/ec_public_key.pem"
			fi
			attempt=1
			max_retries=1 # Patch from HR, commit id: b3777fad8278406b00e60dac4e65bf4661cfb268, patch: fbfceb83ad9dbdeaa0c8138c255af122615978c8
			while [ $attempt -le $max_retries ]; do
				mount -t qtd -o key=${qtd_key},stats,verbose=1 /dev/$dev_name /dev/qtd-$mount_part_name; mount_result=$?
				echo "Mounting key"
				[ $mount_result -eq 0 ] && break || ((attempt++))
			done
			if [ $attempt -gt $max_retries ]; then
				echo "qtd mount step1 failed, reboot"
				reboot
			fi
			attempt=1
			max_retries=1 # Patch from HR, commit id: b3777fad8278406b00e60dac4e65bf4661cfb268, patch: fbfceb83ad9dbdeaa0c8138c255af122615978c8
			while [ $attempt -le $max_retries ]; do
				mount -t qnx6 /dev/qtd-$mount_part_name /$mount_part_name; mount_result=$?
				echo "Mounting image"
				[ $mount_result -eq 0 ] && break || ((attempt++))
			done
			if [ $attempt -gt $max_retries ]; then
				echo "qtd mount step2 failed, reboot"
				reboot
			fi
		fi
	fi
}

function make_acore_link
{
	#echo "Running make byname link"

    for uuid in ${partition_uuid_list[@]};
    do
        tmp_partition_uuid[$i]=$uuid
        let i=i+1
    done

    local partition_index=0
    for part_name in ${partition_name_list[@]};do
        partition_uuid=${tmp_partition_uuid[${partition_index}]}
        #echo "Get Partition:$part_name UUID:$partition_uuid partition_index:$partition_index"

        dev_name="hd0.${partition_uuid}.${part_name}"
        if [ $part_name == "boot_a" ]; then
            dev_name="hd0.efi.boot_a"
        elif [ $part_name == "boot_b" ]; then
            dev_name="hd0.efi.boot_b"
        fi
        ln -s /dev/$dev_name $by_name_prefix/$part_name
        let partition_index=partition_index+1
    done
}

function qtd_enable
{
	local cmdline=`cat $cmdline`
	#echo "cmdline=$cmdline"
	if echo $cmdline | grep -q "qtd_enable=yes" && grep -wq "release" /etc/version; then
		echo "qtd was enabled"
		return 1
	else
		echo "qtd was disabled"
		return 0
	fi
}

function mount_all
{
	qtd_enable
	qtd_enable_ret=$?

	get_slot_suffix
	if [ "$qtd_enable_ret" -eq 1 ]; then
		mount_part system"$slot_suffix" qtd
		mount_part bsw"$slot_suffix" qtd
		mount_part basesystem"$slot_suffix" qtd
		mount_part dataset"$slot_suffix" qtd
		mount_part asw"$slot_suffix" qtd
	else
		mount_part system"$slot_suffix"
		mount_part bsw"$slot_suffix"
		mount_part basesystem"$slot_suffix"
		mount_part dataset"$slot_suffix"
		mount_part asw"$slot_suffix"
	fi
	mount_part log
	chmod 1777 /log
	record_timestamp mount
	mount_part ota
	mount_part userdata
	mount_part calib
	mount_part userdata_custom
	#mount -ur /app
	mkdir -p /userdata/tmp
	mkdir -p /userdata/vrte_dlt
	mkqnx6fs -q /dev/ram0
	mount -t qnx6 /dev/ram0 /userdata/tmp
	chmod 1777 /userdata/tmp

		# Minimal first-boot log initialization (root-only)
	for d in dsp0 kernel bl31 mcu optee bpu0; do
		mkdir -p /log/$d
		[ -f /log/$d/message ] || touch /log/$d/message
	done
	
	mkdir -p /log/coredump/
	mkdir -p /ota/coredump/
	rm -rf /tmp/initrc.pid
	touch /tmp/initrc.pid

}

function create_mtd_alias
{
    disk_info=$(cat "/sys/class/vspiflash/part" | sed '1d' | sed 's/"//g' | sed 's/://g' | awk '{printf("if [ -e /dev/%s ]; then ln -s /dev/%s $by_name_prefix/%s; fi\n", $1, $1, $4)}')
    sh -c "$disk_info"
}

function make_byname_links
{
	rm -rf $by_name_prefix
	mkdir -p $by_name_prefix
	make_acore_link
	create_mtd_alias
}

function get_slot_suffix
{
	if [ ! -f "$cmdline" ]; then
		slot_suffix="_a"
		return 0
	fi
	slot_suffix_info=$(sed 's/ /\n/g' $cmdline | grep -i hobotboot.slot_suffix | head -n 1)
	slot_suffix=${slot_suffix_info#*=}
}

function secure_board_modify_vspi
{
	grep -q hobotboot.secureboot=1 $cmdline && echo 1 > /sys/class/vspiflash/secure
	ota_tool -b
}

waitfor /dev/$blk_dev 5
if [ $? -ne 0 ]; then
    echo "Failed to identify MMC"
    exit 0
fi


slot_suffix=""
#repair_mbr

if [ "$1" == "mount" ]; then
    echo "Executing mountall..."
	get_info
	mount_all
elif [ "$1" == "byname" ]; then
	echo "Executing byname&vspi..."
	get_info
	make_byname_links
	cp -f /etc/version /userdata/version
	secure_board_modify_vspi
	touch /tmp/byname_done
fi