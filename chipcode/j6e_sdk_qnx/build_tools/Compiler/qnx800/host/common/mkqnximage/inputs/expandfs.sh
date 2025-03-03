#!/bin/sh
#include "inputs/definitions.inc"
# To avoid writing multi-gigabyte files to SD card partitions, only the bare minimum
# is written and in the case of the data partition, the partition size is wrong. So
# on boot fix everything up.

TMPDIR=/dev/shmem
cd /dev/shmem

. __IFS_PATH__/build/options

fdisk /dev/hd0 info >diskinfo

grep 'Total Sectors' diskinfo >part_info
read total <part_info
total=${total#*: }

grep '0:.*beg.*end' diskinfo >part_info
read boot_type <part_info
boot_type=${boot_type#*\(}
boot_type=${boot_type%%\)*}

read boot_offset <part_info
boot_offset=${boot_offset#*off=}
boot_offset=${boot_offset%%,*}

grep '1:.*beg.*end' diskinfo >part_info
read sys_type <part_info
sys_type=${sys_type#*\(}
sys_type=${sys_type%%\)*}

grep '2:.*beg.*end' diskinfo >part_info
read data_type <part_info
data_type=${data_type#*\(}
data_type=${data_type%%\)*}

read actual_data_sectors <part_info
actual_data_sectors=${actual_data_sectors#*size=}

read data_offset <part_info
data_offset=${data_offset#*off=}
data_offset=${data_offset%%,*}

max_data_sectors=$(($total - $data_offset))

boot_part_size=${OPT_PART_SIZES%%:*}
boot_sectors=$((${boot_part_size} * 2048))

sys_part_size=${OPT_PART_SIZES#*:}
sys_part_size=${sys_part_size%:*}
sys_sectors=$((${sys_part_size} * 2048))

data_part_size=${OPT_PART_SIZES#*:}
if [ "$data_part_size" = "$sys_part_size" ]; then
    # data size not specified so have it match what was used as max_sectors when the
    # file system was created. To get more than 64GB you have to explicitly configure
    # it.
    data_part_size=64000
fi
data_part_size=${data_part_size#*:}
data_sectors=$((${data_part_size} * 2048))
if [ $data_sectors -gt $max_data_sectors ]; then
    data_sectors=$max_data_sectors
fi

# The following will only be done on the first boot after an update
if [ "$actual_data_sectors" != "$data_sectors" ]; then
    echo Resizing data partition
    cat >disk.layout <<EOF
[sector_size=512 cylinders=${total} sectors_per_track=1 heads=1 start_at_cylinder=${boot_offset}]
[partition=1 boot=true type=${boot_type} num_sectors=${boot_sectors}]
[partition=2 boot=false type=${sys_type} num_sectors=${sys_sectors}]
[partition=3 boot=false type=${data_type} num_sectors=${data_sectors}]
EOF
#if defined(OPT_BOOT_MODE_bios)
        diskimage -p -c disk.layout -o boot-sector -b __IFS_PATH__/ipl-diskpc1-nomsg
#else
        diskimage -p -c disk.layout -o boot-sector
#endif

    # Update the boot sector with new partition info
    dd if=boot-sector of=/dev/hd0
    # Refresh info
    mount -e /dev/hd0

fi

# The -s is to avoid the file system being checked, something that can take some time.
# We simply want to expand it if it needs expanding.
if ! chkqnx6fs -xs /dev/hd0t${data_type} >chkqnx6fs.out; then
   cat chkqnx6fs.out
fi
# Only expand system partition if using QNX6 (directly)
if [ "$sys_type" = 178 ]; then
   if ! chkqnx6fs -xs /dev/hd0t${sys_type} >chkqnx6fs.out; then
      cat chkqnx6fs.out
   fi
fi

rm -f chkqnx6fs.out boot-sector disk.layout diskinfo part_info
