#!/bin/bash
# this file build system.img system_vbmeta.img

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e

function create_config_file()
{
    local file=$1
    rm -rf "${file}"
    touch "${file}"

    part_id=$(GPTParse.py -s "${part_name}_a:part_num")
    fs_type=$(GPTParse.py -s "${part_name}_a:fs_type")
    partition_size=$(GPTParse.py -s "${part_name}_a:size")
    outimage=${PRODUCT_IMAGE_DIR}/${part_name}.img
    indir=$(eval echo "$(GPTParse.py -s "${part_name}_a:components")")
    is_hashtree_verity=$(GPTParse.py -s "${part_name}_a:is_hashtree_verity")
    hashtree_data_size=$(GPTParse.py -s "${part_name}_a:hashtree_data_size")
    if [[ "${is_hashtree_verity}" == "True" && "${hashtree_data_size}" != "None" ]]; then
         partition_align_size=$((${partition_size} - ${hashtree_data_size} - 512*1024))
    else
         partition_align_size=$((${partition_size} - 512*1024))
    fi
    if [ "${part_name}" == "system" ]; then
        uuid="da594c53-9beb-f85c-85c5-cedf76546f7a"
    else
        uuid=$(cat /proc/sys/kernel/random/uuid)
    fi

    echo "mount_point=${part_name}" > "${file}"
    echo "fs_type=${fs_type}" >> "${file}"
    echo "partition_size=${partition_align_size}" >> "${file}"
    echo "partition_name=${part_name}" >> "${file}"
    echo "uuid=${uuid}" >> "${file}"
    echo "ext_mkuserimg=${build_image_tools}/mkuserimg_mke2fs" >> "${file}"
    if [ "$qnx" != "y" ]; then
        echo "selinux_fc=${DEPLOY_ROOTFS_DIR}/etc/selinux/targeted/contexts/files/file_contexts" >> "${file}"
    fi
    echo "verity_block_device=/dev/mmcblk0p${part_id}" >> "${file}"
    echo "skip_fsck=true" >> "${file}"
}

# start export core-utils functions for everyone project
. core-utils.sh
# end

if [ -z "${SRC_BUILD_IMAGE_DIR}" ]; then
    echo "avbtool path is not exist"
    exit 1
fi

cd "${SRC_BUILD_IMAGE_DIR}/"


# export tools
build_image_tools="${SRC_BUILD_IMAGE_DIR}/bin"
export PATH=${build_image_tools}:${PATH}
export LD_LIBRARY_PATH=${SRC_BUILD_IMAGE_DIR}/lib64:${LD_LIBRARY_PATH}

part_name="$1"
avb_out_dir=${TARGET_DEPLOY_DIR}/vbmeta/
mkdir -p "${avb_out_dir}"

config_file="${avb_out_dir}/${part_name}_image_info.txt"

create_config_file "$config_file"

# clear /boot, but fpga will find initrd.img in boot
if [ "${HR_BASE_BOARD_TYPE}" != "fpga" ]; then
    rm -rf "${DEPLOY_ROOTFS_DIR:?}/boot/*"
fi

# get $indir $outimage $partition_align_size in function create_config_file
echo "python3 ${SRC_BUILD_IMAGE_DIR}/build_image.py $indir $config_file $outimage $partition_align_size"
python3 "${SRC_BUILD_IMAGE_DIR}"/build_image.py "${indir}" "${config_file}" "${outimage}" "${partition_align_size}"
