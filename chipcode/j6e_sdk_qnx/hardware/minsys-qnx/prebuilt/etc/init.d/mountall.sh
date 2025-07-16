#!/bin/sh

blk_dev="hd0"
export by_name_prefix=/userdata/block/platform/by-name
export cmdline=/sys/class/boardinfo/cmdline

partition_name_list=""
partition_uuid_list=""

function get_info
{
	partition_name_list=$(pted -a 1 /dev/$blk_dev show -vv | awk '/Name/{print $2}')
	partition_uuid_list=$(pted -a 1 /dev/$blk_dev show -vv | awk '/Type GUID/{print $3}')
}

function mount_part
{
	local mount_part_name="$1"
	local mount_rdwr_type="rw"
	local logfile="/dev/shmem/$mount_part_name.mounted"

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

	if [ "$mount_part_name" != "app_param" ]; then
		mount_part_name=${mount_part_name%_*}
	fi

	if [ "$mount_part_name" == "basesystem" ]; then
		mount_part_name="/usr/hobot"
	fi

	if [ "$mount_part_name" == "bsw" ]; then
		mount_part_name="opt"
	fi

	if [ "$mount_part_name" == "sys_param" ]; then
		mount_part_name="parameter"
	fi

	if [ "$2" == "ro" ]; then
		mount_rdwr_type="ro"
	fi

	# local is_mount=$(mount | grep /$mount_part_name)
	# if [ -n "$is_mount" ]; then
	# 	return 0
	# fi

	if [ -e /dev/$dev_name ] && [ "$mount_rdwr_type" == "rw" ]; then
		echo "******** start mounting partition $mount_part_name ********" >> $logfile 2>&1
		if [ "$2" != "qtd" ]; then
			#if [ "$mount_part_name" != "userdata" ]; then
			chkqnx6fs -sp /dev/$dev_name >> $logfile 2>&1
			#fi
			if [ $? -eq 0 ]; then
				echo "partition /dev/$dev_name chkqnx6fs pass, start mounting" >> $logfile 2>&1
			else
				echo "partition /dev/$dev_name chkqnx6fs failed, try formatting" >> $logfile 2>&1
				mkqnx6fs -q /dev/$dev_name
			fi
			mount -t qnx6 -o noatime -o $mount_rdwr_type /dev/$dev_name /$mount_part_name
			if [ $? -ne 0 ]; then
				echo "partition /dev/$dev_name mount failed, retry formatting" >> $logfile 2>&1
				mkqnx6fs -q /dev/$dev_name
				mount -t qnx6 -o noatime -o $mount_rdwr_type /dev/$dev_name /$mount_part_name
				if [ $? -eq 0 ]; then
					echo "format and mount /dev/$dev_name on /$mount_part_name successfully" >> $logfile 2>&1
					df -g /dev/$dev_name >> $logfile 2>&1
				else
					echo "partition /dev/$dev_name mounting failed!!!" >> $logfile 2>&1
				fi
			else
				echo "mounting /dev/$dev_name on /$mount_part_name successfully" >> $logfile 2>&1
				df -g /dev/$dev_name >> $logfile 2>&1
			fi
		else
			echo "qtd mount $mount_part_name dev_name=$dev_name" >> $logfile 2>&1
			mount -t qtd -o key=/etc/init.d/ec_public_key.pem,stats,verbose=3 /dev/$dev_name /dev/qtd-$mount_part_name
			mount -t qnx6 /dev/qtd-$mount_part_name /$mount_part_name
		fi
		echo "******** end mounting partition $mount_part_name ********" >> $logfile 2>&1
	elif [ -e /dev/$dev_name ] && [ "$mount_rdwr_type" == "ro" ]; then
		echo "******** start mounting partition $mount_part_name ********" >> $logfile 2>&1
		if [ "$2" != "qtd" ]; then
			chkqnx6fs -sp /dev/$dev_name >> $logfile 2>&1
			if [ $? -eq 0 ]; then
				echo "partition /dev/$dev_name chkqnx6fs pass, start mounting" >> $logfile 2>&1
			else
				echo "partition /dev/$dev_name chkqnx6fs failed" >> $logfile 2>&1
				# mkqnx6fs -q /dev/$dev_name
			fi
			mount -t qnx6 -o noatime -o $mount_rdwr_type /dev/$dev_name /$mount_part_name
			df -g /dev/$dev_name >> $logfile 2>&1
		else
			echo "qtd mount $mount_part_name dev_name=$dev_name" >> $logfile 2>&1
			mount -t qtd -o key=/etc/init.d/ec_public_key.pem,stats,verbose=3 /dev/$dev_name /dev/qtd-$mount_part_name
			mount -t qnx6 /dev/qtd-$mount_part_name /$mount_part_name
		fi
		echo "******** end mounting partition $mount_part_name ********" >> $logfile 2>&1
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
	if echo $cmdline | grep -q "qtd_enable=yes"; then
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
		mount_part asw"$slot_suffix" qtd
		mount_part bsw"$slot_suffix" qtd
	else
		mount_part system"$slot_suffix" ro
		mount_part asw"$slot_suffix" ro
		mount_part bsw"$slot_suffix" ro
	fi
	mount_part log rw
	record_timestamp mount
	mount_part map rw
	mount_part ota rw
	mount_part userdata rw
	mount_part shadowdata rw
	mount_part sys_param"$slot_suffix" ro
	mount_part firmware"$slot_suffix" ro
	mount_part persist rw
	mount_part calib rw
	mount_part hpa rw
	mount_part backup rw
	mount_part basesystem"$slot_suffix" ro
	mount_part certificate ro
	mkdir -p /userdata/tmp
	mkqnx6fs -q /dev/ram0
	mount -t qnx6 /dev/ram0 /userdata/tmp
	mkdir -p /log/coredump/
	rm -rf /tmp/initrc.pid
	touch /tmp/initrc.pid
}

function mount_recovery
{
	qtd_enable
	qtd_enable_ret=$?

	get_slot_suffix
	if [ "$qtd_enable_ret" -eq 1 ]; then
		mount_part system"$slot_suffix" qtd
	else
		mount_part system"$slot_suffix" ro
	fi
	mount_part log rw
	mount_part userdata rw
	mkdir -p /ota
	mkdir -p /log/coredump/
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
	secure_board_modify_vspi &
elif [ "$1" == "recovery" ]; then
	echo "Mounting in recovery mode..."
	get_info
	mount_recovery
fi
